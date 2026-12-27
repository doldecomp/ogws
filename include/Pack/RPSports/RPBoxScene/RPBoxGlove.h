#ifndef RP_BOX_GLOVE_H
#define RP_BOX_GLOVE_H
#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <revolution/GX.h>

struct BoxDirectorPlayer;
class RPGrpShadowTexture;
class RPSportsFaceChanger;

class RPBoxGlove : public IRPGrpModelCallback {
public:
    virtual ~RPBoxGlove();
    virtual void EditJointLocalMtx(RPGrpModel*, u16, nw4r::math::MTX34*, nw4r::math::VEC3*);
    virtual void EditJointWorldMtx(RPGrpModel*, u16, nw4r::math::MTX34*);
    virtual void EditWorldMtx(RPGrpModel*);
    virtual void ReferViewMtx(RPGrpModel*);

    void Reset();
    void Record(u16 frame);
    void Playback(f32 frame);
    void DrawShadow();
    void GetBodyMatrix(nw4r::math::MTX34& out) const;
    void GetGloveMatrix(int side, nw4r::math::MTX34& out) const;
    void GetHeadMatrix(nw4r::math::MTX34& out) const;
    void GetHeadAnchor(nw4r::math::MTX34& out) const;

private:
    BoxDirectorPlayer* player;
    RPGrpModel* models[6];
    RPGrpShadowTexture* shadow;
    RPSportsFaceChanger* face;
    bool unk28;
    u8* expressions;
    u8 pad30[8];
    u16 flags;
    u8 pad3A[10];
    int type;
    int unk48;
    GXColor color;
    nw4r::math::MTX34 base;
};
#endif
