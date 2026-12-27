#ifndef RP_GOL_GLOBAL_H
#define RP_GOL_GLOBAL_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSingleton.h>

class RPGolGlobalBase : public RP_DEBUG_STUB_1 {};

class RPGolGlobal : public RPGolGlobalBase {
    RP_SINGLETON_DECL(RPGolGlobal);

public:
    void Update();
};

#endif
