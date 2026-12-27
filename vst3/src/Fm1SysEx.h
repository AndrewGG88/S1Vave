/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_audio_devices/juce_audio_devices.h>
#include <functional>

class S2VaveAudioProcessor;

class Fm1SysEx final : private juce::Thread, private juce::MidiInputCallback
{
public:
    enum class Job { None, GrabLive, SendLive, GrabAll, SendAll, GrabSeq, SendSeq };

    explicit Fm1SysEx(S2VaveAudioProcessor& p);
    ~Fm1SysEx() override;

    void startJob(Job job);
    void setStatusCallback(std::function<void(const juce::String&)> cb) { onStatus = std::move(cb); }
    bool isBusy() const { return isThreadRunning(); }

private:
    void run() override;
    void handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& msg) override;

    bool openPorts(juce::String& err);
    void closePorts();
    bool sendFrame(uint8_t cmd, const uint8_t* body, size_t len);
    bool waitReply(uint8_t expectCmd, std::vector<uint8_t>& outBody, int timeoutMs = 1500);
    void report(const juce::String& text);

    static std::vector<uint8_t> pack7(const uint8_t* in, size_t n);
    static std::vector<uint8_t> unpack7(const uint8_t* in, size_t n);

    S2VaveAudioProcessor& proc;
    std::function<void(const juce::String&)> onStatus;
    std::atomic<Job> pendingJob{Job::None};

    std::unique_ptr<juce::MidiInput> midiIn;
    std::unique_ptr<juce::MidiOutput> midiOut;

    juce::CriticalSection rxLock;
    juce::WaitableEvent rxEvent;
    std::vector<std::vector<uint8_t>> rxQueue;
};
