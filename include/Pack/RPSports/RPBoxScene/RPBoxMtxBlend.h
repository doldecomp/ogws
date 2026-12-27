#ifndef RP_BOX_MTX_BLEND_H
#define RP_BOX_MTX_BLEND_H
#include <Pack/types_pack.h>

class RPBoxMtxBlend {
protected:
    int mMode;
    f32 mWeight;

public:
    enum Mode { Clamp, Loop };
    explicit RPBoxMtxBlend(int mode);
    virtual ~RPBoxMtxBlend() {}
    virtual void fn_802F5748();
    virtual void Reset();
    virtual void Advance(f32 rate);
};

#endif
