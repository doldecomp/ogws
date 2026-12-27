#include <Pack/RPSports/RPBsbScene/RPBsbAccAnalyzer.h>

static int sHistorySize = 40;
static int sSkip = 10;
static f32 sScale = 0.3f;

extern "C" void fn_801BF1CC(EGG::Vector3f*, const EGG::Vector3f*,
                            const EGG::Vector3f*);

RPBsbAccAnalyzer::~RPBsbAccAnalyzer() {}

void RPBsbAccAnalyzer::Reset() {
    mIndex = 0;
    mStart = 0;
    mEnd = 0;
    mTest = NULL;
    for (int i = 0; i < 500; ++i) {
        EGG::Vector3f& sample = mpSamples[i];
        sample.x = sample.y = sample.z = 0.0f;
    }
    mVerticalIndex = 0;
    for (int i = 0; i < sHistorySize; ++i) {
        mpVertical[i] = 0.0f;
    }
}

void RPBsbAccAnalyzer::BeginMagnitude(f32 threshold) {
    mMagnitude = threshold;
    mStart = mIndex;
    mTest = &RPBsbAccAnalyzer::BelowMagnitude;
}

f32 RPBsbAccAnalyzer::AverageY() const {
    int count = sHistorySize - sSkip;
    f32 sum = 0.0f;
    int start = mVerticalIndex;
    for (int i = 0; i < count; ++i) {
        int index = start + i;
        index %= sHistorySize;
        sum += mpVertical[index];
    }
    return sum / count;
}

void RPBsbAccAnalyzer::BeginZ(const EGG::Vector3f& threshold) {
    mStart = mIndex;
    mThreshold.x = threshold.x;
    mThreshold.y = threshold.y;
    mThreshold.z = threshold.z;
    mTest = &RPBsbAccAnalyzer::BelowZ;
    mSum.x = mSum.y = mSum.z = 0.0f;
}

f32 RPBsbAccAnalyzer::PeakDelta() const {
    int end = mTest ? mIndex : mEnd;
    int start = mStart;
    int count = 500 + end - start;
    if (start < end) {
        count = end - start;
    }
    f32 peak = 0.0f;
    for (int i = 0; i < count - 1; ++i) {
        const EGG::Vector3f& prev = mpSamples[start++];
        start %= 500;
        EGG::Vector3f delta;
        fn_801BF1CC(&delta, &mpSamples[start], &prev);
        delta.z = 0.0f;
        f32 magnitude = PSVECMag(delta);
        if (magnitude > peak) {
            peak = magnitude;
        }
    }
    peak *= sScale;
    return peak;
}

void RPBsbAccAnalyzer::Update(EGG::CoreController* controller, int count) {
    if (count == 0) {
        count = 1;
    }
    int i = 0;
    for (; i < count; ++i) {
        if (i != 0) {
            *controller->getCoreStatus() =
                *controller->getCoreStatus(count - 1 - i);
        }
        const Vec& acc = controller->getCoreStatus()->acc;
        EGG::Vector3f sample(acc.x, acc.y, acc.z);
        bool ended = false;
        if (mTest && (this->*mTest)(sample)) {
            mTest = NULL;
            ended = true;
        }

        if (i == 0) {
            EGG::Vector3f& dst = mpSamples[mIndex];
            dst.x = sample.x;
            dst.y = sample.y;
            dst.z = sample.z;
            if (ended) {
                mEnd = mIndex;
            }
            mIndex = (mIndex + 1) % 500;
        }
        mpVertical[mVerticalIndex] = sample.y;
        ++mVerticalIndex;
        mVerticalIndex %= sHistorySize;
        if (mTest) {
            mSum.x += sample.x;
            mSum.y += sample.y;
            mSum.z += sample.z;
        }
    }
}

bool RPBsbAccAnalyzer::BelowZ(const EGG::Vector3f& sample) const {
    return sample.z < mThreshold.z;
}

bool RPBsbAccAnalyzer::BelowMagnitude(const EGG::Vector3f& sample) const {
    return PSVECMag(sample) < mMagnitude;
}
