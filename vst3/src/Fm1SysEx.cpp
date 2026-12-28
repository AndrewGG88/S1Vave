/* SPDX-License-Identifier: GPL-3.0-only */
#include "Fm1SysEx.h"
#include "PluginProcessor.h"
#include "s2_engine.h"

Fm1SysEx::Fm1SysEx(S2VaveAudioProcessor& p)
    : juce::Thread("S1Vave-FM1-SysEx"), proc(p)
{
}

Fm1SysEx::~Fm1SysEx()
{
    stopThread(2000);
    closePorts();
}

void Fm1SysEx::startJob(Job job)
{
    if (isThreadRunning())
    {
        report("FM-1: BUSY");
        return;
    }
    pendingJob.store(job);
    startThread();
}

void Fm1SysEx::report(const juce::String& text)
{
    if (onStatus)
    {
        juce::MessageManager::callAsync([cb = onStatus, text] { cb(text); });
    }
}

std::vector<uint8_t> Fm1SysEx::pack7(const uint8_t* in, size_t n)
{
    std::vector<uint8_t> out;
    out.reserve((n * 8 + 6) / 7);
    uint32_t acc = 0, nb = 0;
    for (size_t i = 0; i < n; ++i)
    {
        acc |= static_cast<uint32_t>(in[i]) << nb;
        nb += 8;
        while (nb >= 7)
        {
            out.push_back(static_cast<uint8_t>(acc & 0x7Fu));
            acc >>= 7;
            nb -= 7;
        }
    }
    if (nb > 0)
        out.push_back(static_cast<uint8_t>(acc & 0x7Fu));
    return out;
}

std::vector<uint8_t> Fm1SysEx::unpack7(const uint8_t* in, size_t n)
{
    std::vector<uint8_t> out;
    out.reserve((n * 7) / 8);
    uint32_t acc = 0, nb = 0;
    for (size_t i = 0; i < n; ++i)
    {
        acc |= static_cast<uint32_t>(in[i] & 0x7Fu) << nb;
        nb += 7;
        if (nb >= 8)
        {
            out.push_back(static_cast<uint8_t>(acc & 0xFFu));
            acc >>= 8;
            nb -= 8;
        }
    }
    return out;
}

bool Fm1SysEx::openPorts(juce::String& err)
{
    closePorts();
    auto ins = juce::MidiInput::getAvailableDevices();
    auto outs = juce::MidiOutput::getAvailableDevices();
    juce::MidiDeviceInfo inDev, outDev;
    for (auto& d : ins)
        if (d.name.containsIgnoreCase("Felucca") || d.name.containsIgnoreCase("FM-1"))
            { inDev = d; break; }
    for (auto& d : outs)
        if (d.name.containsIgnoreCase("Felucca") || d.name.containsIgnoreCase("FM-1"))
            { outDev = d; break; }

    if (inDev.identifier.isEmpty() || outDev.identifier.isEmpty())
    {
        err = "FM-1 NOT FOUND";
        return false;
    }
    midiIn = juce::MidiInput::openDevice(inDev.identifier, this);
    midiOut = juce::MidiOutput::openDevice(outDev.identifier);
    if (!midiIn || !midiOut)
    {
        closePorts();
        err = "FM-1 PORT OPEN FAILED";
        return false;
    }
    {
        const juce::ScopedLock sl(rxLock);
        rxQueue.clear();
    }
    midiIn->start();
    return true;
}

void Fm1SysEx::closePorts()
{
    if (midiIn) midiIn->stop();
    midiIn.reset();
    midiOut.reset();
}

void Fm1SysEx::handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& msg)
{
    if (!msg.isSysEx()) return;
    auto dec = unpack7(msg.getSysExData(), static_cast<size_t>(msg.getSysExDataSize()));
    if (dec.size() < 7 || dec[0] != 0 || dec[1] != 0x59) return;
    uint32_t bodyLen = static_cast<uint32_t>(dec[3]) |
                       (static_cast<uint32_t>(dec[4]) << 8) |
                       (static_cast<uint32_t>(dec[5]) << 16);
    if (bodyLen + 7 != dec.size()) return;
    uint32_t sum = 0;
    for (size_t i = 6; i + 1 < dec.size(); ++i) sum += dec[i];
    if (static_cast<uint8_t>(~sum) != dec.back()) return;

    const juce::ScopedLock sl(rxLock);
    rxQueue.push_back(std::move(dec));
    rxEvent.signal();
}

bool Fm1SysEx::sendFrame(uint8_t cmd, const uint8_t* body, size_t len)
{
    if (!midiOut) return false;
    std::vector<uint8_t> raw;
    raw.reserve(7 + len);
    raw.push_back(0);
    raw.push_back(0x59);
    raw.push_back(cmd);
    raw.push_back(static_cast<uint8_t>(len & 0xFF));
    raw.push_back(static_cast<uint8_t>((len >> 8) & 0xFF));
    raw.push_back(static_cast<uint8_t>((len >> 16) & 0xFF));
    uint32_t sum = 0;
    for (size_t i = 0; i < len; ++i) { raw.push_back(body[i]); sum += body[i]; }
    raw.push_back(static_cast<uint8_t>(~sum));

    auto packed = pack7(raw.data(), raw.size());
    midiOut->sendMessageNow(juce::MidiMessage::createSysExMessage(packed.data(), static_cast<int>(packed.size())));
    return true;
}

bool Fm1SysEx::waitReply(uint8_t expectCmd, std::vector<uint8_t>& outBody, int timeoutMs)
{
    auto end = juce::Time::getMillisecondCounter() + static_cast<uint32_t>(timeoutMs);
    while (!threadShouldExit())
    {
        {
            const juce::ScopedLock sl(rxLock);
            for (auto it = rxQueue.begin(); it != rxQueue.end(); ++it)
            {
                if ((*it)[2] == expectCmd)
                {
                    outBody.assign(it->begin() + 6, it->end() - 1);
                    rxQueue.erase(it);
                    return true;
                }
            }
        }
        int rem = static_cast<int>(end - juce::Time::getMillisecondCounter());
        if (rem <= 0) return false;
        rxEvent.wait(juce::jmin(rem, 50));
    }
    return false;
}

void Fm1SysEx::run()
{
    auto job = pendingJob.exchange(Job::None);
    juce::String err;
    if (!openPorts(err)) { report(err); return; }

    std::vector<uint8_t> reply;
    if (job == Job::GrabLive)
    {
        report("REQUESTING FM-1...");
        uint8_t req = S2_LIVE_SLOT;
        sendFrame(0x20, &req, 1);
        if (waitReply(0x21, reply) && reply.size() >= S2_IO_REC)
        {
            proc.applyIoRec(reply.data(), true);
            report("GRABBED FROM FM-1");
        }
        else report("FM-1: NO ANSWER?");
    }
    else if (job == Job::SendLive)
    {
        report("SENDING TO FM-1...");
        uint8_t pkt[S2_IO_REC];
        proc.packIoRec(pkt, S2_LIVE_SLOT);
        sendFrame(0x21, pkt, S2_IO_REC);
        if (waitReply(0x22, reply)) report("SENT TO FM-1");
        else report("FM-1: NO ACK");
    }
    else if (job == Job::GrabAll)
    {
        int ok = 0;
        for (int s = 0; s < S2_NPROG && !threadShouldExit(); ++s)
        {
            report("GRAB FM-1 " + juce::String(s + 1) + "/" + juce::String(S2_NPROG) + "...");
            uint8_t req = static_cast<uint8_t>(s);
            sendFrame(0x20, &req, 1);
            if (waitReply(0x21, reply, 1200) && reply.size() >= S2_IO_REC)
            {
                proc.applyIoRec(reply.data(), false);
                ++ok;
            }
            else break;
        }
        if (ok == S2_NPROG) { proc.reloadCurrentProgram(); report("GRABBED " + juce::String(S2_NPROG) + " FROM FM-1"); }
        else report("GRAB STOPPED AT " + juce::String(ok) + "/" + juce::String(S2_NPROG));
    }
    else if (job == Job::SendAll)
    {
        int ok = 0;
        uint8_t pkt[S2_IO_REC];
        for (int s = 0; s < S2_NPROG && !threadShouldExit(); ++s)
        {
            report("SEND FM-1 " + juce::String(s + 1) + "/" + juce::String(S2_NPROG) + "...");
            proc.packIoRec(pkt, s);
            sendFrame(0x21, pkt, S2_IO_REC);
            if (waitReply(0x22, reply, 1500)) ++ok;
            else break;
        }
        report(ok == S2_NPROG ? "SENT " + juce::String(S2_NPROG) + " TO FM-1" : "SEND STOPPED AT " + juce::String(ok) + "/" + juce::String(S2_NPROG));
    }
    else if (job == Job::GrabSeq)
    {
        constexpr size_t CHUNK = 96;
        size_t sz = static_cast<size_t>(s2_seq_sizeof());
        size_t nChunks = (sz + CHUNK - 1) / CHUNK;
        std::vector<uint8_t> buf(sz, 0);
        bool good = true;
        for (size_t c = 0; c < nChunks && !threadShouldExit(); ++c)
        {
            report("GRAB SEQ " + juce::String(c + 1) + "/" + juce::String(nChunks) + "...");
            uint8_t req[2] = { 0x7F, static_cast<uint8_t>(c) };
            sendFrame(0x24, req, 2);
            if (waitReply(0x25, reply, 1200) && reply.size() >= 4)
            {
                size_t off = c * CHUNK;
                size_t n = juce::jmin(reply.size() - 3, sz - off);
                std::memcpy(buf.data() + off, reply.data() + 3, n);
            }
            else { good = false; break; }
        }
        if (good && proc.applyPatternBytes(buf.data(), static_cast<int>(sz)))
            report("SEQ GRABBED FM-1!");
        else
            report("SEQ GRAB FAILED");
    }
    else if (job == Job::SendSeq)
    {
        constexpr size_t CHUNK = 96;
        size_t sz = static_cast<size_t>(s2_seq_sizeof());
        std::vector<uint8_t> buf(sz, 0);
        proc.copyPatternBytes(buf.data(), static_cast<int>(sz));
        size_t nChunks = (sz + CHUNK - 1) / CHUNK;
        bool good = true;
        for (size_t c = 0; c < nChunks && !threadShouldExit(); ++c)
        {
            report("SEND SEQ " + juce::String(c + 1) + "/" + juce::String(nChunks) + "...");
            size_t off = c * CHUNK;
            size_t n = juce::jmin(CHUNK, sz - off);
            std::vector<uint8_t> pkt(3 + n);
            pkt[0] = 0x7F;
            pkt[1] = static_cast<uint8_t>(c);
            pkt[2] = static_cast<uint8_t>(nChunks);
            std::memcpy(pkt.data() + 3, buf.data() + off, n);
            sendFrame(0x25, pkt.data(), pkt.size());
            if (!waitReply(0x26, reply, 1500)) { good = false; break; }
        }
        report(good ? "SEQ SENT TO FM-1!" : "SEQ SEND FAILED");
    }

    closePorts();
}
