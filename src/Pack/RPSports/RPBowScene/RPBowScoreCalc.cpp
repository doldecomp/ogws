#include <Pack/RPSports/RPBowScene/RPBowScoreManager.h>

void RPBowScoreManager::fn_8032B3AC() {
    unkFloat_0x60 = 0.99f;
    unkFloat_0x64 = 10.0f;
    unkFloat_0x68 = 2.0f;
    unkFloat_0x6C = 0.97f;
    unkFloat_0x70 = 0.3f;
}

float RPBowScoreManager::calcNewSkill(u32 playerIdx, float currentSkill) {
    for (int i = 0; i <= field_0x18; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (!playerFrames[playerIdx][i].throws[j]) {
                continue;
            }
            int pins;
            if (j == 0 || playerFrames[playerIdx][i].bonuses[j - 1].getStandingPinCount() == 0) {
                int k;
                int standing = 0;
                int full = playerFrames[playerIdx][i].bonuses[j].pinCount;
                for (k = 0; k < full; ++k) {
                    if (playerFrames[playerIdx][i].bonuses[j].pinBits[k / 30] & (1 << (k % 30))) ++standing;
                }
                pins = full - standing;
            } else {
                pins = playerFrames[playerIdx][i].bonuses[j - 1].getStandingPinCount() -
                       playerFrames[playerIdx][i].bonuses[j].getStandingPinCount();
            }
            currentSkill = currentSkill * unkFloat_0x60 +
                           unkFloat_0x68 * (f32(pins) * f32(pins) / unkFloat_0x64);
        }
    }
    int total = 0;
    for (int i = 0; i <= field_0x18; ++i) {
        total += playerFrames[playerIdx][i].roundScore;
    }
    return currentSkill * unkFloat_0x6C + total * unkFloat_0x70;
}

// Training score offsets are provisional. The streak calculation processes at most 20 attempts.
struct BowlingTrainingScore {
    u8 unk_0x0[0xC];
    struct Attempts {
        int unk_0x0;
        int count;
        u8 cleared[20];
    } attempts;
    u8 unk_0x28[0xB0];
    int points;
    f32 streakScore;
    u8 unk_0xE0[0x300];
    f32 scaledScore;
};

float CalcStreakScore(BowlingTrainingScore* data) {
    int clears = 0;
    int count = data->attempts.count;
    BowlingTrainingScore::Attempts* attempts = &data->attempts;
    int points = 0;
    for (int i = 0; i < count; ++i) {
        if (attempts->cleared[i]) {
            // The original tests each group of five separately.
            int value;
            ++clears;
            if (clears >= 1 && clears <= 5) value = 50;
            if (clears >= 6 && clears <= 10) value = 50;
            if (clears >= 11 && clears <= 15) value = 50;
            if (clears >= 16 && clears <= 20) value = 50;
            points += value;
        }
    }
    int limit = count - 1;
    int best = 0;
    int streak;
    for (int i = 0; i < limit; ++i) {
        if (attempts->cleared[i]) {
            ++i;
            streak = 1;
            while (i < count) {
                if (!attempts->cleared[i]) break;
                ++streak;
                ++i;
            }
            if (best < streak) best = streak;
        }
    }
    data->streakScore = 0.8f * points + best * 10;
    return data->streakScore;
}

float CalcScaledScore(BowlingTrainingScore* data) {
    float score = 1.2f * data->points;
    if (score > 1000.0f) score = 1000.0f;
    data->scaledScore = score;
    return score;
}
