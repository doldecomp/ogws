#include <Pack/RPSports/RPBsbScene/RPBsbKCol.h>

using EGG::Vector3f;

class RPUtlKCol {
public:
    struct Hit {
        nw4r::math::VEC3 position;
        nw4r::math::VEC3 normal;
        f32 distance;
        u16 attribute;
    };

    RPUtlKCol() : mpHeader(NULL) {}

private:
    void* mpHeader;
    u8 mHeader[0x3C];
};

class RPUtlResourceManager;

extern "C" RPUtlResourceManager* lbl_804BF698;
extern "C" void* fn_801C15D4(RPUtlResourceManager*, const char*, int);
extern "C" void fn_801BC2B8(RPUtlKCol*, void*);
extern "C" int fn_801BBF8C(RPUtlKCol*, RPUtlKCol::Hit*, int,
                           const Vector3f&, f32);
extern "C" void fn_801BF308(Vector3f*, const Vector3f*, const Vector3f*);

RPBsbKCol::RPBsbKCol() : mpCollision(NULL) {}

RPBsbKCol::~RPBsbKCol() {}

void RPBsbKCol::Create() {
    mpCollision = new RPUtlKCol();
}

void RPBsbKCol::Load(const char* pName) {
    fn_801BC2B8(mpCollision, fn_801C15D4(lbl_804BF698, pName, 2));
}

bool RPBsbKCol::CheckSphere(Result& result, const Vector3f& position,
                             f32 radius) {
    enum { MAX_HITS = 16 };
    static RPUtlKCol::Hit hits[MAX_HITS];
    int count = fn_801BBF8C(mpCollision, hits, MAX_HITS, position, radius);
    if (count > MAX_HITS) {
        count = MAX_HITS;
    } else if (count <= 0) {
        return false;
    }

    Vector3f min(0.0f, 0.0f, 0.0f);
    Vector3f max(0.0f, 0.0f, 0.0f);
    int nearest = 0;
    f32 distance = 10000.0f;
    u16 ignored = result.ignoredAttribute;
    for (int i = 0; i < count; ++i) {
        if (ignored == hits[i].attribute) {
            continue;
        }

        Vector3f offset;
        f32 x = hits[i].normal.x;
        f32 y = hits[i].normal.y;
        offset.x = x * hits[i].distance;
        offset.y = y * hits[i].distance;
        offset.z = hits[i].normal.z * hits[i].distance;
        if (offset.x < min.x) {
            min.x = offset.x;
        }
        if (offset.x > max.x) {
            max.x = offset.x;
        }
        if (offset.y < min.y) {
            min.y = offset.y;
        }
        if (offset.y > max.y) {
            max.y = offset.y;
        }
        if (offset.z < min.z) {
            min.z = offset.z;
        }
        if (offset.z > max.z) {
            max.z = offset.z;
        }
        if (hits[i].distance < distance) {
            distance = hits[i].distance;
            nearest = i;
        }
    }

    Vector3f sum;
    fn_801BF308(&sum, &min, &max);
    result.offset = sum;
    result.attribute = hits[nearest].attribute;
    return true;
}
