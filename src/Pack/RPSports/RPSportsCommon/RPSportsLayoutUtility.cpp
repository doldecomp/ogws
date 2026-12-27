#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <egg/gfxe/eggScreen.h>

nw4r::math::VEC2 RPSportsLayoutUtility::GetPaneCenter(const nw4r::lyt::Pane* pPane) {
    nw4r::math::MTX34 mtx = pPane->GetGlobalMtx();
    u8 h = pPane->GetBasePositionH();
    u8 v = pPane->GetBasePositionV();
    nw4r::lyt::Size size = pPane->GetSize();
    f32 x = mtx._03;
    f32 y = mtx._13;
    f32 sx = mtx._00;
    f32 sy = mtx._11;
    nw4r::math::VEC2 pos;

    if (h == 0) {
        pos.x = x + -(size.width / 2.0f * sx);
    } else if (h == 1) {
        pos.x = x;
    } else {
        pos.x = x + size.width / 2.0f * sx;
    }

    if (v == 0) {
        pos.y = y + -(size.height / 2.0f * sy);
    } else if (v == 1) {
        pos.y = y;
    } else {
        pos.y = y + size.height / 2.0f * sy;
    }

    return pos;
}

void RPSportsLayoutUtility::NormalizePosition(nw4r::math::VEC2* pOut,
                                              nw4r::math::VEC2 pos) {
    pOut->x = pos.x / static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    pOut->y = pos.y / static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
}

void RPSportsLayoutUtility::ToVec3(nw4r::math::VEC2 pos,
                                   nw4r::math::VEC3* pOut, f32 z) {
    pOut->x = pos.x;
    pOut->y = pos.y;
    pOut->z = z;
}

u32 RPSportsLayoutUtility::GetPlayerMask(s32 player) {
    if (player == 0) {
        return 1;
    }
    if (player == 1) {
        return 2;
    }
    if (player == 2) {
        return 4;
    }
    if (player == 3) {
        return 8;
    }
    return 15;
}
