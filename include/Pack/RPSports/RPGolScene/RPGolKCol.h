#ifndef RP_GOL_KCOL_H
#define RP_GOL_KCOL_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPGolKCol {
public:
    typedef nw4r::math::VEC3 VEC3;
    typedef nw4r::math::VEC2 VEC2;
    struct Prism {
        f32 length;
        u16 vertex;
        u16 normal;
        u16 edgeA;
        u16 edgeB;
        u16 edgeC;
        u16 attribute;
    };
    struct Projection {
        f32 length;
        VEC2 a, b, c;
    };
    ~RPGolKCol();

    bool GetGround(const VEC2&, VEC3*, VEC3*, u16*, u32*);
    u16 GetAttribute() const;
    const VEC3* GetNormal() const;
    VEC3 Project(const VEC2&, const VEC3&, const VEC3&) const DECOMP_DONT_INLINE;
    VEC3 GetPoint() const DECOMP_DONT_INLINE;
    bool CheckEdges(f32) const;
    void CalcVertices() const;
    static VEC3 Vertex(const VEC3&, const VEC3&, const VEC3&, const VEC3&, f32) DECOMP_DONT_INLINE;
    bool Next();
    void SearchColumn(const VEC2&) DECOMP_DONT_INLINE;
    void BeginColumn(const VEC2&, f32) DECOMP_DONT_INLINE;
    bool GetDeepest(f32*, VEC3*, u16*);
    void Collect(u16*) DECOMP_DONT_INLINE;
    bool NextHit(f32*, VEC3*, u16*, u16*) DECOMP_DONT_INLINE;
    void ResetHits(const VEC3&, f32);
    void BeginSphere(const VEC3&, f32, int);
    void BeginCell(const VEC3&, f32);
    void ClearCup();
    void SetCup(const VEC3&, f32, f32);
    u16 NextAttribute();
    u16* FindCell(const VEC3&) const DECOMP_DONT_INLINE;

private:
    void* mpData;
    VEC3* mpVertices;
    VEC3* mpNormals;
    Prism* mpPrisms;
    u8* mpBlocks;
    f32 mThickness;
    VEC3 mMin;
    u32 mMaskX, mMaskY, mMaskZ;
    u32 mShift, mShiftY, mShiftZ;
    f32 mCellRadius;
    VEC3 mCenter;
    VEC2 mPoint;
    f32 mRadius;
    u16* mpCurrent;
    u32 unk5C;
    Projection* mpProjection;
    Prism* mpCup;
    VEC3 mCupPosition;
    f32 mCupRadius;
    f32 mCupDepth;
    u16 mHits[256];
    u16* mpEnd;
    u16* mpStart;
    int mMode;
    VEC3 mSearchCenter;
    VEC2 mSearchPoint;
    f32 mSearchRadius;
    int mFilter;
};
#endif
