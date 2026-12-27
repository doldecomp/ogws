#include <Pack/RPSports/RPBowScene/RPBowNPCMove.h>

using nw4r::math::VEC3;

extern const f32 lbl_80393168[6];
extern VEC3 lbl_804BD150[6][3];
extern VEC3 lbl_804BD228[6];

static inline void SetPosition(VEC3& pos, f32 x, f32 y, f32 z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

extern "C" void fn_80346C18() {
    SetPosition(lbl_804BD150[0][0], -11.8f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[0][1], -15.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[0][2], -19.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD150[1][0], 22.0f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[1][1], 19.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[1][2], 16.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD150[2][0], -38.0f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[2][1], -35.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[2][2], -31.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD150[3][0], 29.0f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[3][1], 32.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[3][2], 36.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD150[4][0], -45.3f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[4][1], -48.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[4][2], -52.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD150[5][0], 55.7f, 0.0f, 53.0f);
    SetPosition(lbl_804BD150[5][1], 52.0f, -1.0f, 63.0f);
    SetPosition(lbl_804BD150[5][2], 49.0f, -1.0f, 72.0f);

    SetPosition(lbl_804BD228[0], -21.0f, 0.0f, 40.0f);
    SetPosition(lbl_804BD228[1], 12.0f, 0.0f, 40.0f);
    SetPosition(lbl_804BD228[2], -29.0f, 0.0f, 40.0f);

    SetPosition(lbl_804BD228[3], 38.0f, 0.0f, 40.0f);
    SetPosition(lbl_804BD228[4], -55.0f, 0.0f, 40.0f);
    SetPosition(lbl_804BD228[5], 47.0f, 0.0f, 40.0f);
}

VEC3 RPBowNPCMove::calculateLaneSeatCenter() const {
    const VEC3* seats = lbl_804BD150[laneIdx];
    return (seats[0] + seats[1] + seats[2]) / 3.0f;
}

void RPBowNPCMove::initNpcMovementState(int lane, int npc) {
    laneIdx = lane;
    npcIdx = npc;
}

void RPBowNPCMove::setNpcReturnStartPos(const VEC3* pCurrentPos) {
    returnStartPos = *pCurrentPos;
    returnStartPos.x -= lbl_80393168[laneIdx];
}

void RPBowNPCMove::fn_80346568() {}
