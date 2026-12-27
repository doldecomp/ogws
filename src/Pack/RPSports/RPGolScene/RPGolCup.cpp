#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPSports/RPGolScene/RPGolCup.h>

class RPGolKCol;
extern RPGolKCol* lbl_804BF908;
extern const f32 lbl_804C44B0;

extern "C" void fn_802908E8(RPGolModel*, RPGrpHandle, const char*, int, int,
                            int, int, int, int);
extern "C" void fn_802904BC(RPGolModel*);
extern "C" void fn_802902CC(RPGolModel*);
extern "C" void fn_802A39E0(f32*, const f32*);
extern "C" void fn_802A5324(RPGolKCol*, const f32*, f32);
extern "C" bool fn_802A431C(RPGolKCol*);
extern "C" void fn_802A4194(RPGolKCol*);
extern "C" u16 fn_802A3F78(RPGolKCol*);
extern "C" f32 fn_8029792C();
extern "C" bool fn_802A4068(RPGolKCol*, f32);
extern "C" void fn_802A402C(Vec*, RPGolKCol*);
extern "C" const Vec* fn_802A3F94(RPGolKCol*);
struct CupAxis { f32 data[3]; };
extern "C" void fn_802A5E38(RPGolKCol*, const f32*, f32, f32);
extern "C" void fn_802A5E2C(RPGolKCol*);

static const char* sPath = "G3D/glf_cup.brres";
static const char* sCupName = "glf_cup";
static const char* sSideName = "glf_cup_side";

void RPGolCup::Init() {
    RPGrpHandle handle = RPGolResourceManager::createModel(
        sPath, RPGolResourceManager::EArchive_GameCommon);
    fn_802908E8(this, handle, sCupName, 0, 0, 1, 0, 0, 1);
    fn_802908E8(&mSide, handle, sSideName, 0, 0, 1, 0, 0, 1);
}

void RPGolCup::Draw() {
    fn_802904BC(this);
    fn_802902CC(this);
    fn_802904BC(&mSide);
    fn_802902CC(&mSide);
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
    Vec hit;
    f32 xz[2];
    fn_802A39E0(xz, mpPosition);
    fn_802A5324(col, xz, lbl_804C44B0);
    while (fn_802A431C(col)) {
        fn_802A4194(col);
        if (fn_802A3F78(col) != 6) {
            continue;
        }
        if (!fn_802A4068(col, 1.5f + fn_8029792C())) {
            continue;
        }
        fn_802A402C(&hit, col);
        mpPosition[1] = hit.y;
        const CupAxis* rotation = reinterpret_cast<const CupAxis*>(mSide.mpRotation);
        axes[0] = rotation[0];
        axes[1] = rotation[1];
        axes[2] = rotation[2];
        const Vec* normal = fn_802A3F94(col);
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
        fn_802A5E38(col, mpPosition, 1.5f, 3.0f);
    }
    if (!mPlaced) {
        fn_802A5E2C(col);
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
