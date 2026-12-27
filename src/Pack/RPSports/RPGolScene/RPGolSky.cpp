#include <Pack/RPSports/RPGolScene/RPGolModel.h>

extern "C" int fn_8029D438();
extern "C" void fn_80290588(RPGolModel*, RPGrpHandle, int, const char*, int);
extern const u8 lbl_804C3F7A;

static const char* sResource = "G3D/glf_sky.brres";
static const char* sModel = "glf_sky";
static const char* sAlternateModel = "glf_sky2";

extern "C" void fn_802B56B8(RPGolModel* sky, void* a, void* b) {
    const char* model = fn_8029D438() ? sAlternateModel : sModel;
    RPGrpHandle handle = RPGolResourceManager::createModel(
        sResource, RPGolResourceManager::EArchive_GameCommon);
    fn_80290778(sky, a, b, handle, model, 0, 0, 1, 0, 0);
    fn_80290588(sky, handle, 0, model, 1);
    // RPGrpModel::unk4 has no public setter.
    reinterpret_cast<u8*>(sky->mpModel)[4] = lbl_804C3F7A;
}
