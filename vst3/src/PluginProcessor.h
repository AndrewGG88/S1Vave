/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include "Fm1SysEx.h"
#include "s2_engine.h"

class S2VaveAudioProcessor final : public juce::AudioProcessor
{
public:
    S2VaveAudioProcessor();
    ~S2VaveAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.5; }

    int getNumPrograms() override { return S2_NPROG; }
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    struct S2EngineHandle {
        s2_ctx_t* ctx = nullptr;
        explicit S2EngineHandle(float sr) : ctx(s2_create(sr)) {}
        ~S2EngineHandle() { s2_destroy(ctx); }
        S2EngineHandle(const S2EngineHandle&) = delete;
        S2EngineHandle& operator=(const S2EngineHandle&) = delete;
    };

    /* Constructed FIRST, destroyed LAST (after Fm1SysEx thread stops and apvts finishes). */
    S2EngineHandle eng;
    std::vector<juce::String> paramIds;
    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;
    Fm1SysEx fm1;

    /* Thread-safe engine helpers */
    void lockEngine() { engineLock.enter(); }
    void unlockEngine() { engineLock.exit(); }

    void syncParamsFromEngine();
    void loadProgram(int slot);
    void saveProgram(int slot);
    void initLivePatch();
    void randomizeLivePatch();
    void mutateLivePatch();
    void renameLivePatch(const juce::String& name);
    juce::String getLiveName();
    bool getSeqRunning();
    void setSeqRunning(bool run);
    void reloadCurrentProgram();
    void packIoRec(uint8_t out[S2_IO_REC], int slot);
    void applyIoRec(const uint8_t in[S2_IO_REC], bool asLive);
    bool copyPatternBytes(uint8_t* dst, int cap);
    bool applyPatternBytes(const uint8_t* src, int len);

    /* Draw & Chop */
    void getDrawTable(int16_t out[16]);
    void setDrawTable(const int16_t in[16]);
    void getChopMasks(uint16_t out[4]);
    void setChopMask(int target, uint16_t mask);

    /* Sequencer */
    void setSeqRec(bool on) { seqRecArmed.store(on); }
    bool getSeqRec() const { return seqRecArmed.load(); }
    void setSeqActiveTrack(int trk) { seqActiveTrk.store(trk ? 1 : 0); }
    int getSeqActiveTrack() const { return seqActiveTrk.load(); }
    void getSeqPlayhead(int& posA, int& posB, bool& running);
    s2_trk_info_t getSeqTrack(int trk);
    void setSeqTrack(int trk, int len, int div, int swing, int transp, int mute);
    s2_step_info_t getSeqStep(int trk, int step);
    void setSeqStep(int trk, int step, const s2_step_info_t& st);
    void clearSeq(int mode);
    int getSeqSlot();
    void selectSeqSlot(int slot);

    /* Curves & Eco */
    int getFilterCurve(float* pts, int maxN);
    int getEnvCurve(float* pts, int maxN);
    int getLfoCurve(float* pts, int maxN);
    bool getEcoMode();
    void setEcoMode(bool eco);

    /* File I/O */
    bool saveFxpToFile(const juce::File& file);
    bool saveFxbToFile(const juce::File& file);
    juce::String loadFxpOrFxbFile(const juce::File& file);
    bool saveSeqToFile(const juce::File& file);
    bool loadSeqFromFile(const juce::File& file);
    bool exportMidiToFile(const juce::File& file);

    /* UI notifications */
    std::atomic<bool> uiNeedsRefresh{false};
    std::atomic<bool> paramsNeedSync{false};
    bool consumeParamsNeedSync() { return paramsNeedSync.exchange(false); }
    juce::String getStatusText();
    void setStatusText(const juce::String& text);

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout(s2_ctx_t* ctx, std::vector<juce::String>& outIds);
    static constexpr int kMaxUnison = 4;
    void ensureUnisonCount(int wantCount);
    void syncUnisonCopy(int copyIdx);
    void syncAllUnisonCopies();
    void applyUnisonTuningAndDesync(float detuneCents, bool freePhase);
    void renderStacked(float* outL, float* outR, int frames, float spread01);

    juce::File getBankFile() const;
    void saveBankQuietly();
    void loadBankQuietly();
    static void writeBE32(uint8_t* p, uint32_t v);
    static uint32_t readBE32(const uint8_t* p);

    juce::CriticalSection engineLock;
    std::array<s2_ctx_t*, kMaxUnison - 1> uniCtx{nullptr, nullptr, nullptr};
    int activeUnisonCount = 1;
    float curSampleRate = 48000.0f;
    float lastUniDetune = -1.0f;
    int lastUniFree = -1;
    std::atomic<float>* pUniVoices = nullptr;
    std::atomic<float>* pUniDetune = nullptr;
    std::atomic<float>* pUniSpread = nullptr;
    std::atomic<float>* pUniFree = nullptr;
    std::vector<float> uniBufL, uniBufR;

    std::vector<std::atomic<float>*> rawParams;
    std::vector<float> lastParamVals;
    std::atomic<bool> suppressApvtsSync{false};
    std::atomic<bool> seqRecArmed{false};
    std::atomic<int> seqActiveTrk{0};

    juce::CriticalSection statusLock;
    juce::String statusText{"READY"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(S2VaveAudioProcessor)
};
