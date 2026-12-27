#include <Pack/RPSports/RPBowScene/RPBowLane.h>

struct BowKColHit {
    Vec position;
    Vec normal;
    f32 depth;
    u16 type;
    u8 unk_0x1E[6];
};

struct BowLaneContact {
    Vec normal;
    f32 depth;
    int type;
    Vec position;
};

extern "C" int fn_803358B4(BvhEntryHeader*, BowKColHit*, int);
extern "C" int fn_8033554C(BvhEntryHeader*, BowKColHit*, int);
extern "C" void fn_80335CE4(BvhEntryHeader*, void*);

void fn_803295D0(LaneBvhData* data, void* first, void* second) {
    data->pObj1 = new BvhEntryHeader();
    fn_80335CE4(data->pObj1, first);
    data->pObj2 = new BvhEntryHeader();
    fn_80335CE4(data->pObj2, second);
}

static inline void CopyContact(BowLaneContact* out, const BowKColHit& hit) {
    out->normal.x = hit.normal.x;
    out->normal.y = hit.normal.y;
    out->normal.z = hit.normal.z;
    out->depth = hit.depth;
    out->position.x = hit.position.x;
    out->position.y = hit.position.y;
    out->position.z = hit.position.z;
}

int QuerySecondary(LaneBvhData* data, BowLaneContact* out, int capacity) {
    BowKColHit hits[64];
    int count = fn_8033554C(data->pObj2, hits, 64);
    if (count > capacity) {
        count = capacity;
    }
    for (int i = 0; i < count; ++i) {
        out->type = hits[i].type;
        CopyContact(out, hits[i]);
        ++out;
    }
    return count;
}

int QueryLane(LaneBvhData* data, BowLaneContact* out, int capacity,
              const Vec* center, f32 radius, bool allowType3, bool alternate) {
    BowKColHit hits[64];
    int count;
    if (alternate) {
        count = fn_803358B4(data->pObj1, hits, 64);
    } else {
        count = fn_8033554C(data->pObj1, hits, 64);
    }
    if (count > capacity) {
        count = capacity;
    }

    int skipped = 0;
    for (int i = 0; i < count; ++i) {
        out->type = hits[i].type;
        if (out->type == 3 && (center->y + radius < data->field_0x14 || !allowType3)) {
            ++skipped;
            continue;
        }
        if (out->type == 6) {
            ++skipped;
            continue;
        }
        CopyContact(out, hits[i]);
        ++out;
    }
    return count - skipped;
}

extern "C" void fn_80329350() {}
