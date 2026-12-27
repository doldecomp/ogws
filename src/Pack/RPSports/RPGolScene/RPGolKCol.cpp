#include <Pack/RPSports/RPGolScene/RPGolKCol.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>

using nw4r::math::VEC2;
using nw4r::math::VEC3;

extern const f32 lbl_804C44B0;
extern "C" {
void fn_802A4760(RPGolKCol*, u8*, u32, u32, u32, u32);
bool fn_802A5E74(RPGolKCol*, const VEC3*, bool, int, f32*, VEC3*, u16*, u16*, f32);
typedef void (RPGolKCol::*CollectFn)(u16*);
void fn_802A6D3C(RPGolKCol*, const VEC3*, CollectFn, f32);
}

RPGolKCol::~RPGolKCol() {}

bool RPGolKCol::GetGround(const VEC2& pos, VEC3* point, VEC3* normal,
                          u16* attribute, u32* mask) {
    BeginColumn(pos, lbl_804C44B0);
    f32 height = mMin.y;
    bool found = false;
    if (mask) *mask = 0;
    while (Next()) {
        VEC3 candidate = GetPoint();
        f32 y = candidate.y;
        bool higher;
        if (y > height) {
            height = y;
            higher = true;
        } else {
            higher = false;
        }
        if (higher) {
            found = true;
            if (point) {
                VEC3 hit = GetPoint();
                point->x = hit.x;
                point->y = hit.y;
                point->z = hit.z;
            }
            if (normal) {
                const VEC3* n = GetNormal();
                normal->x = n->x;
                normal->y = n->y;
                normal->z = n->z;
            }
            if (attribute) *attribute = GetAttribute();
        }
        if (mask) *mask |= 1 << GetAttribute();
    }
    return found;
}

u16 RPGolKCol::GetAttribute() const { return mpPrisms[*mpCurrent].attribute; }

const VEC3* RPGolKCol::GetNormal() const {
    return &mpNormals[mpPrisms[*mpCurrent].normal];
}

VEC3 RPGolKCol::Project(const VEC2& pos, const VEC3& origin,
                        const VEC3& normal) const {
    if (0.0f == normal.y) return VEC3(pos.x, origin.y, pos.y);
    f32 height = -(normal.x * (pos.x - origin.x) +
                   normal.z * (pos.y - origin.z)) / normal.y;
    return VEC3(pos.x, origin.y + height, pos.y);
}

VEC3 RPGolKCol::GetPoint() const {
    const Prism& prism = mpPrisms[*mpCurrent];
    return Project(mPoint, mpVertices[prism.vertex], mpNormals[prism.normal]);
}

bool RPGolKCol::CheckEdges(f32 radius) const {
    u16 index = *mpCurrent;
    const Prism& prism = mpPrisms[index];
    const Projection& proj = mpProjection[index];
    VEC2 a(proj.a.x, proj.a.y), b(proj.b.x, proj.b.y), c(proj.c.x, proj.c.y);
    VEC2 delta;
    RPGolMath::Difference(delta, mpVertices[prism.vertex], mPoint);
    if (delta.x * a.x + delta.y * a.y >= -radius) return false;
    if (delta.x * b.x + delta.y * b.y >= -radius) return false;
    if (delta.x * c.x + delta.y * c.y - proj.length >= -radius) return false;
    return true;
}

void RPGolKCol::CalcVertices() const {
    const Prism& prism = mpPrisms[*mpCurrent];
    const VEC3& normal = mpNormals[prism.normal];
    const VEC3& a = mpNormals[prism.edgeA];
    const VEC3& b = mpNormals[prism.edgeB];
    const VEC3& c = mpNormals[prism.edgeC];
    const VEC3& pos = mpVertices[prism.vertex];
    Vertex(pos, normal, c, a, prism.length);
    Vertex(pos, normal, c, b, prism.length);
}

VEC3 RPGolKCol::Vertex(const VEC3& pos, const VEC3& normal, const VEC3& c,
                      const VEC3& edge, f32 length) {
    VEC3 v;
    PSVECCrossProduct(reinterpret_cast<const Vec*>(&normal), reinterpret_cast<const Vec*>(&edge), reinterpret_cast<Vec*>(&v));
    v *= length / nw4r::math::VEC3Dot(&v, &c);
    v += pos;
    VEC3 result = v;
    return result;
}

bool RPGolKCol::Next() { return *++mpCurrent != 0; }

void RPGolKCol::SearchColumn(const VEC2& pos) {
    u32 x = static_cast<int>(pos.x - mMin.x);
    if (x & mMaskX) return;
    u32 z = static_cast<int>(pos.y - mMin.z);
    if (z & mMaskZ) return;
    u8* blocks = mpBlocks;
    u32 shift = mShift;
    u32 cellX = x >> shift;
    u32 cellZ = z >> shift;
    u32 end = ~mMaskY >> shift;
    for (u32 y = 0; y <= end; ++y) {
        u32 index = cellX | (cellZ << mShiftZ) | (y << mShiftY);
        fn_802A4760(this, blocks, index * 4, shift, x, z);
    }
}

void RPGolKCol::BeginColumn(const VEC2& pos, f32 radius) {
    mMode = 1;
    mpEnd = mHits;
    mSearchPoint = pos;
    mSearchRadius = radius;
    SearchColumn(pos);
    *mpEnd = 0;
    mPoint = pos;
    mRadius = radius;
    mpCurrent = mpStart;
}

bool RPGolKCol::GetDeepest(f32* outDepth, VEC3* outNormal, u16* outAttr) {
    f32 maxDepth = 0.0f;
    VEC3 normal;
    VEC3 best;
    u16 attribute;
    f32 depth;
    u16 attr;
    while (NextHit(&depth, &normal, &attr, NULL)) {
        if (depth > maxDepth) {
            maxDepth = depth;
            best = normal;
            attribute = attr;
        }
    }
    if (maxDepth > 0.0f) {
        if (outDepth) *outDepth = maxDepth;
        if (outNormal) *outNormal = best;
        if (outAttr) *outAttr = attribute;
        return true;
    }
    return false;
}

void RPGolKCol::Collect(u16* list) {
    mpCurrent = list;
    while (fn_802A5E74(this, &mSearchCenter, true, mFilter, NULL, NULL,
                       NULL, NULL, mSearchRadius)) {
        *mpEnd++ = *mpCurrent;
        if (mpEnd >= mHits + 256) {
            --mpEnd;
            break;
        }
    }
}

bool RPGolKCol::NextHit(f32* depth, VEC3* normal, u16* attr, u16* index) {
    return fn_802A5E74(this, &mCenter, false, -1, depth, normal, attr, index, mRadius);
}

void RPGolKCol::ResetHits(const VEC3& pos, f32 radius) {
    mCenter = pos;
    mRadius = radius;
    mpCurrent = mpStart;
}

void RPGolKCol::BeginSphere(const VEC3& pos, f32 radius, int filter) {
    mMode = 0;
    mpEnd = mHits;
    mSearchCenter = pos;
    mSearchRadius = radius;
    mFilter = filter;
    if (radius > mCellRadius) {
        fn_802A6D3C(this, &pos, &RPGolKCol::Collect, radius);
    } else {
        Collect(FindCell(pos));
    }
    *mpEnd = 0;
}

void RPGolKCol::BeginCell(const VEC3& pos, f32 radius) {
    mpCurrent = FindCell(pos);
    mCenter = pos;
    mRadius = radius;
}

void RPGolKCol::ClearCup() { mpCup = NULL; }

void RPGolKCol::SetCup(const VEC3& pos, f32 radius, f32 depth) {
    mpCup = &mpPrisms[*mpCurrent];
    mCupPosition = pos;
    mCupRadius = radius;
    mCupDepth = depth;
}

u16 RPGolKCol::NextAttribute() {
    if (!mpCurrent) return 0;
    while (*++mpCurrent) {
        return mpPrisms[*mpCurrent].attribute;
    }
    mpCurrent = NULL;
    return 0;
}

u16* RPGolKCol::FindCell(const VEC3& pos) const {
    u32 x = static_cast<int>(pos.x - mMin.x);
    if (x & mMaskX) return NULL;
    u32 y = static_cast<int>(pos.y - mMin.y);
    if (y & mMaskY) return NULL;
    u32 z = static_cast<int>(pos.z - mMin.z);
    if (z & mMaskZ) return NULL;
    u32 shift = mShift;
    u32 index = ((z >> shift) << mShiftZ) | ((y >> shift) << mShiftY) | (x >> shift);
    u8* block = mpBlocks;
    u32 offset;
    while (!((offset = reinterpret_cast<u32*>(block)[index]) & 0x80000000)) {
        block += offset;
        --shift;
        index = (((z >> shift) & 1) << 2) | (((y >> shift) & 1) << 1) |
                ((x >> shift) & 1);
    }
    return reinterpret_cast<u16*>(block + (offset & 0x7FFFFFFF));
}
