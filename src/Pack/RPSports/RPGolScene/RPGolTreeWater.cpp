#include <Pack/RPSports/RPGolScene/RPGolString.h>
#include <Pack/RPSports/RPGolScene/RPGolTreeWater.h>

extern "C" void fn_802902CC(RPGolModel*);

void RPGolTreeWater::Init(void* a, void* b, int type) {
    const char* path =
        RPGolString::GetInstance()->FormatSlot(0, "G3D/glf_tree%d.brres", type);
    RPGrpHandle handle = RPGolResourceManager::createModel(
        path, RPGolResourceManager::EArchive_GameCommon);
    const char* name =
        RPGolString::GetInstance()->FormatSlot(0, "glf_tree%d_env", type);
    fn_80290778(this, a, b, handle, name, 0, 0, 1, 0, 0);
}

void RPGolTreeWater::Draw() {
    fn_802902CC(this);
}
