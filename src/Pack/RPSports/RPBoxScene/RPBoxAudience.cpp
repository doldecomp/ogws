#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <Pack/RPSports/RPBoxScene/RPBoxAudience.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>

void RPBoxAudience::UpdateVisibility() {
    if (!(flags & 1))
        return;
    if (RPGrpRenderer::sRenderPass != RPGrpRenderer::RENDERPASS_DRAWBEFORE)
        return;
    mModels[mLevel]->RPGrpModel::SetShapeVisible(0, RPGrpRenderer::sCurrentViewNo != 1);
}

void RPBoxAudience::VF_0x24() {}
void RPBoxAudience::VF_0x1C() {}

void RPBoxAudience::VF_0x18() {
    if (lbl_804BF958->rules->audienceFlags & 4) {
        mIndex = -1;
        mTimer = 0;
    }
}

void RPBoxAudience::Reset() {
    mLevel = 0;
    int mode = lbl_804BF958->match->mode;
    if (mode == 0 || mode == 7) {
        f32 skill = lbl_804BF958->roster->GetMiis()->GetSkill(0);
        if (skill < 400.0f)
            mLevel = 0;
        else if (skill < 900.0f)
            mLevel = 1;
        else
            mLevel = 2;
    } else if (mode == 1) {
        mLevel = 2;
    }
    mState.last = mState.previous = -1;
    mState.time = mState.lastTime = 0.0f;
    mState.counter = 0;
    mState.state = mState.next = 0;
    mUnk2C8 = 2;
    mUnk2B0 = mUnk2B4 = 0.0f;
    mUnk2B8 = mUnk2BC = mUnk2C0 = 0.0f;
    mUnk2C4 = 0.0f;
    mModels[mLevel]->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0);
}

RPBoxAudience::~RPBoxAudience() {}
RPBoxAudience::RPBoxAudience() {}
RPBoxAudienceState::~RPBoxAudienceState() {}

static const char* sModels[] = {"box_avatarC", "box_avatarB", "box_avatarA"};
static const char* sAnimations[] = {"box_avatarA", "box_avatarB", "box_avatarC"};
static const u16 sPairCounts[] = {16, 64};

void RPBoxAudience::LoadResource() {
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, RPBoxScene::GetStageFile("G3D/box_avatar.brres"));
    for (int i = 0; i < 3; ++i) {
        mModels[i] = RPGrpModel::Construct(handle, sModels[i], 3, 0, 0);
        mModels[i]->SetPriorityOpa(2);
        mModels[i]->ReplaceTexture("box_avatar_dummy", RPGrpTexture(mCapture), true);
        mModels[i]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
        for (int j = 0; j < 3; ++j) {
            mModels[i]->GetModelAnm()->RegistFromResFile(
                RPGrpModelAnm::Anm_Chr, static_cast<u8>(j), handle, sAnimations[j], 0);
        }
    }
    for (int i = 0; i < 2; ++i) {
        Pair* pairs = i == 0 ? mFront : mBack;
        for (int j = 0; j < sPairCounts[i]; ++j) {
            pairs[j].icons[0]->LoadResource(NULL);
            pairs[j].icons[1]->LoadResource(NULL);
        }
    }
}
