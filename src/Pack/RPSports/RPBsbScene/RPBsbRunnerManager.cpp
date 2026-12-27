#include <Pack/RPSports/RPBsbScene/RPBsbRunnerManager.h>

#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>

struct RunnerState {
    u8 pad[0x28];
};

class RPBsbFielder : public RunnerState {
public:
    virtual ~RPBsbFielder();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void Reset();

    u8 pad2C[0x7C - 0x2C];
    EGG::Matrix34f mTransform;
    u8 padAC[0x10C - 0xAC];
    int mNumber;
    u8 pad110[0x170 - 0x110];
    EGG::Vector3f mOffset;
    u8 pad17C[0x3FF - 0x17C];
    bool mFlag;
    u8 pad400[0xC];
    int mBase;
};

extern "C" {
void fn_802573EC(nw4r::math::VEC3*, RPBsbField*, int);
void fn_801BEB18(EGG::Matrix34f*);
void fn_8024F074(RPBsbSequenceVs*);
void fn_8024F00C(RPBsbSequenceVs*);
bool fn_802628DC(RPBsbFielder*);
bool fn_80262930(RPBsbFielder*);
void fn_802629F0(RPBsbFielder*);
void fn_80262D54(RPBsbFielder*, f32);
void fn_802630E8(RPBsbFielder*, int);
void fn_80263158(RPBsbFielder*);
}

f32 lbl_804BE798 = 50.0f;

// The original translation unit registers an empty startup callback.
extern "C" void fn_8028A084() {}

#pragma push
#pragma force_active on
DECL_SECTION(".ctors")
void (*gRunnerManagerInit)() = fn_8028A084;
#pragma pop

RPBsbRunnerManager::RPBsbRunnerManager()
    : mState(0), mTeam(0), mTimer(0.0f), mAdvancing(false), mpField(NULL),
      mpSequence(NULL) {
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        mpRunners[i] = NULL;
    }
}

RPBsbRunnerManager::~RPBsbRunnerManager() {}

void RPBsbRunnerManager::SetField(RPBsbField* field) {
    mpField = field;
}

void RPBsbRunnerManager::SetRunner(int, int index, RPBsbFielder* runner) {
    mpRunners[index] = runner;
}

void RPBsbRunnerManager::Reset() {
    mState = 0;
}

void RPBsbRunnerManager::ResetRunners() {
    EGG::Vector3f zero(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        RPBsbFielder* runner = mpRunners[i];
        runner->Reset();
        runner->mOffset = zero;
    }
    mAdvancing = false;
}

void RPBsbRunnerManager::Update(f32 delta) {
    bool moving = false;
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        RPBsbFielder* runner = mpRunners[i];
        fn_80262D54(runner, delta);
        if (fn_802628DC(runner)) {
            moving = true;
        }
    }
    switch (mState) {
    case 0:
        if (moving) {
            fn_8024F074(mpSequence);
            ++mState;
        }
        break;
    case 1:
        if (!moving) {
            ++mState;
            mTimer = 0.0f;
        }
        break;
    case 2:
        if (mTimer > lbl_804BE798) {
            fn_8024F00C(mpSequence);
            mAdvancing = false;
            mState = 0;
        }
        break;
    }
    mTimer += delta;
}

void RPBsbRunnerManager::Draw() {
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        RPBsbFielder* runner = mpRunners[i];
        if (runner && fn_80262930(runner)) {
            fn_802629F0(runner);
        }
    }
}

void RPBsbRunnerManager::UpdateTransform() {
    nw4r::math::VEC3 pos;
    fn_802573EC(&pos, mpField, mTeam);
    EGG::Matrix34f mtx;
    fn_801BEB18(&mtx);
    mtx._03 = pos.x;
    mtx._13 = pos.y;
    mtx._23 = pos.z;
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        RPBsbFielder* runner = mpRunners[i];
        runner->mTransform = mtx;
        fn_80263158(runner);
    }
}

void RPBsbRunnerManager::Advance(int batter, int bases, bool forced) {
    mAdvancing = true;
    RPBsbFielder* runner;
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        runner = mpRunners[i];
        if (batter == runner->mNumber) {
            break;
        }
    }
    fn_802630E8(runner, bases);

    if (forced) {
        for (int base = 1; base <= 3; ++base) {
            bool found = false;
            for (int i = 0; i < NUM_RUNNERS; ++i) {
                RPBsbFielder* other = mpRunners[i];
                if (base == other->mBase) {
                    fn_802630E8(other, bases);
                    found = true;
                    break;
                }
            }
            if (!found) {
                break;
            }
        }
    } else {
        for (int i = 0; i < NUM_RUNNERS; ++i) {
            RPBsbFielder* other = mpRunners[i];
            if (fn_80262930(other)) {
                fn_802630E8(other, bases);
            }
        }
    }
}

bool RPBsbRunnerManager::HasFlaggedRunner() const {
    RPBsbFielder* runner;
    for (int i = 0; i < NUM_RUNNERS; ++i) {
        runner = mpRunners[i];
        if (fn_802628DC(runner) && runner->mFlag) {
            return true;
        }
    }
    return false;
}
