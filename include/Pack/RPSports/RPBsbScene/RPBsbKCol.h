#ifndef RP_SPORTS_BSB_KCOL_H
#define RP_SPORTS_BSB_KCOL_H
#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>

class RPUtlKCol;

class RPBsbKCol {
public:
    struct Result {
        EGG::Vector3f offset;
        u32 attribute;
        u32 ignoredAttribute;
    };

    RPBsbKCol();
    virtual ~RPBsbKCol();
    virtual bool CheckSphere(Result& result, const EGG::Vector3f& position,
                             f32 radius);
    virtual void Create();
    void Load(const char* pName);

private:
    RPUtlKCol* mpCollision; // at 0x4
};

#endif
