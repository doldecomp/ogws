#include <Pack/RPSports/RPGolScene/RPGolKCol.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPSports/RPGolScene/RPGolCup.h>

extern RPGolKCol* lbl_804BF908;
extern const f32 lbl_804C44B0;

extern "C" void fn_802A39E0(f32*, const f32*);
struct CupAxis { f32 data[3]; };

static const char* sPath = "G3D/glf_cup.brres";
static const char* sCupName = "glf_cup";
static const char* sSideName = "glf_cup_side";

void RPGolCup::Init() {
    RPGrpHandle handle = RPGolResourceManager::createModel(
        sPath, RPGolResourceManager::EArchive_GameCommon);
    Create(handle, sCupName, 0, 0, 1, 0, 0, 1);
    mSide.Create(handle, sSideName, 0, 0, 1, 0, 0, 1);
}

void RPGolCup::Draw() {
    ApplyTransform();
    CalcAndEntry();
    mSide.ApplyTransform();
    mSide.CalcAndEntry();
}

void RPGolCup::SetPosition(const Vec& position) {
    f32* dst = mpPosition;
    dst[0] = position.x;
    dst[1] = position.y;
    dst[2] = position.z;
    UpdatePosition();
}

static inline void CopyVector(f32* dst, const f32* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void RPGolCup::UpdatePosition() {
    mPlaced = false;
    RPGolKCol* col = lbl_804BF908;
    CupAxis axes[3];
    nw4r::math::VEC2 xz;
    fn_802A39E0(&xz.x, mpPosition);
    col->BeginColumn(xz, lbl_804C44B0);
    while (col->Next()) {
        col->CalcVertices();
        if (col->GetAttribute() != 6) {
            continue;
        }
        if (!col->CheckEdges(1.5f + RPGolBall::GetRadius())) {
            continue;
        }
        nw4r::math::VEC3 hit = col->GetPoint();
        mpPosition[1] = hit.y;
        const CupAxis* rotation = reinterpret_cast<const CupAxis*>(mSide.mpRotation);
        axes[0] = rotation[0];
        axes[1] = rotation[1];
        axes[2] = rotation[2];
        const nw4r::math::VEC3* normal = col->GetNormal();
        axes[1].data[0] = normal->x;
        axes[1].data[1] = normal->y;
        axes[1].data[2] = normal->z;
        reinterpret_cast<RPGolUtlMtx*>(axes)->Orthonormalize();
        axes[1].data[0] = 0.0f;
        axes[1].data[1] = 1.0f;
        axes[1].data[2] = 0.0f;
        f32 (*dst)[3] = mSide.mpRotation;
        CopyVector(dst[0], axes[0].data);
        CopyVector(dst[1], axes[1].data);
        CopyVector(dst[2], axes[2].data);
        mPlaced = true;
        col->SetCup(*reinterpret_cast<const nw4r::math::VEC3*>(mpPosition), 1.5f, 3.0f);
    }
    if (!mPlaced) {
        col->ClearCup();
    }
    const f32* position = mpPosition;
    f32* side = mSide.mpPosition;
    CopyVector(side, position);
}

f32 RPGolCup::GetDisplayRadius() {
    return 1.5f;
}

f32 RPGolCup::GetRadius() {
    return 1.5f;
}
