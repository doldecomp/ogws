#include <Pack/RPSports/RPTnsScene/RPTnsModelMgr.h>

#include <Pack/RPSports/RPTnsScene/RPTnsGameConfig.h>

class RPTnsModelProp0 : public RPTnsModelBase {
public:
    RPTnsModelProp0();
    u8 pad[0x3C - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp1 : public RPTnsModelBase {
public:
    RPTnsModelProp1();
    u8 pad[0x10 - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp2 : public RPTnsModelBase {
public:
    RPTnsModelProp2();
    u8 pad[0x1C - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp3 : public RPTnsModelBase {
public:
    RPTnsModelProp3();
    u8 pad[0x14 - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp4 : public RPTnsModelBase {
public:
    RPTnsModelProp4(s32 id);
    u8 pad[0x14 - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp7 : public RPTnsModelBase {
public:
    RPTnsModelProp7();
    u8 pad[0x1C - sizeof(RPTnsModelBase)];
};

class RPTnsModelProp8 : public RPTnsModelBase {
public:
    RPTnsModelProp8();
    u8 pad[0x2C - sizeof(RPTnsModelBase)];
};

RPTnsModelMgr::RPTnsModelMgr() {
    s32 i = MODEL_MAX;
    do {
        mpModels[i] = NULL;
    } while (--i >= 0);

    mpProp3 = NULL;
    mpProp4 = NULL;
    mpProp5 = NULL;
    mpProp6 = NULL;
    mpProp0 = NULL;
    mpProp2 = NULL;
    mpProp7 = NULL;
    mpProp1 = NULL;
    mpProp8 = NULL;

    mpActiveList = new RPTnsLinkedList<RPTnsModelBase*>(MODEL_MAX);

    mpModels[3] = mpProp3 = new RPTnsModelProp3();

    switch (RPTnsGameConfig::instance()->getGameMode()) {
    case RPTnsGameConfig::EGameMode_Match:
        mpModels[1] = mpProp1 = new RPTnsModelProp1();
        mpModels[8] = mpProp8 = new RPTnsModelProp8();
        mpModels[4] = mpProp4 = new RPTnsModelProp4(0);
        if (RPTnsGameConfig::instance()->getCourtType() ==
            RPTnsGameConfig::ECourtType_Blue) {
            mpModels[5] = mpProp5 = new RPTnsModelProp4(1);
            mpModels[6] = mpProp6 = new RPTnsModelProp4(2);
        }
        break;
    case RPTnsGameConfig::EGameMode_Training_ReturningBalls:
        mpModels[4] = mpProp4 = new RPTnsModelProp4(0);
        mpModels[5] = mpProp5 = new RPTnsModelProp4(1);
        mpModels[6] = mpProp6 = new RPTnsModelProp4(2);
        break;
    case RPTnsGameConfig::EGameMode_Training_TimingYourSwing:
        mpModels[0] = mpProp0 = new RPTnsModelProp0();
        mpModels[4] = mpProp4 = new RPTnsModelProp4(0);
        mpModels[5] = mpProp5 = new RPTnsModelProp4(1);
        mpModels[6] = mpProp6 = new RPTnsModelProp4(2);
        break;
    case RPTnsGameConfig::EGameMode_Training_TargetPractice:
        mpModels[2] = mpProp2 = new RPTnsModelProp2();
        mpModels[7] = mpProp7 = new RPTnsModelProp7();
        break;
    }
}

void RPTnsModelMgr::Create() {
    for (s32 i = MODEL_MAX - 1; i >= 0; i--) {
        if (mpModels[i] != NULL) {
            mpModels[i]->OnCreate();
        }
    }
}

void RPTnsModelMgr::Reset() {
    for (s32 i = MODEL_MAX - 1; i >= 0; i--) {
        if (mpModels[i] != NULL) {
            mpModels[i]->setActive(FALSE);
            mpModels[i]->Reset();
        }
    }
}

void RPTnsModelMgr::clearActiveList() {
    mpActiveList->clear();
}

void RPTnsModelMgr::activate(s32 id) {
    if (mpModels[id]->isActive()) {
        return;
    }
    if (mpActiveList->pushFront(mpModels[id])) {
        RPTnsModelBase* pObj = mpModels[id];
        pObj->setActive(TRUE);
        pObj->OnActivate();
    }
}

void RPTnsModelMgr::deactivate(s32 id) {
    if (mpActiveList->remove(mpModels[id])) {
        RPTnsModelBase* pObj = mpModels[id];
        pObj->setActive(FALSE);
        pObj->OnDeactivate();
    }
}

BOOL RPTnsModelMgr::isActive(s32 id) {
    if (mpModels[id] != NULL) {
        return mpModels[id]->isActive();
    }
    return FALSE;
}

void RPTnsModelMgr::PreCalculate() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x14();
    }
}

void RPTnsModelMgr::SubCalculate() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x18();
    }
}

void RPTnsModelMgr::PostCalculate() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x1C();
    }
}

void RPTnsModelMgr::CalcView() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x20();
    }
}

void RPTnsModelMgr::UpdateModels() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x24();
    }
}

void RPTnsModelMgr::VF_0x2C() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x2C();
    }
}

void RPTnsModelMgr::VF_0x30() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x30();
    }
}

void RPTnsModelMgr::VF_0x28() {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x28();
    }
}

void RPTnsModelMgr::VF_0x34(s32 a, s32 b) {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x34(a, b);
    }
}

void RPTnsModelMgr::VF_0x38(s32 a, s32 b, s32 c, s32 d, f32 e) {
    RPTnsModelBase* pObj;
    mpActiveList->resetIter();
    while ((pObj = mpActiveList->next()) != NULL) {
        pObj->VF_0x38(a, b, c, d, e);
    }
}
