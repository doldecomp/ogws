#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLayoutManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

class RPBoxLayout : public RP_DEBUG_STUB_1 {
public:
    virtual void Create() = 0;
    virtual void VF_0x10() = 0;
    virtual void LoadResource(const char*) = 0;
    virtual void Reset() = 0;
    virtual void Calculate() = 0;
    virtual void Draw() = 0;
    virtual void Finish() = 0;
};

#define BOX_LAYOUT_METHODS                                                     \
    virtual void Create();                                                     \
    virtual void VF_0x10();                                                    \
    virtual void LoadResource(const char*);                                    \
    virtual void Reset();                                                      \
    virtual void Calculate();                                                  \
    virtual void Draw();                                                       \
    virtual void Finish()

class RPBoxLytGauge : public RPBoxLayout {
public:
    virtual ~RPBoxLytGauge();
    BOX_LAYOUT_METHODS;
    void SetTime(int frames);
    void SetVisible(bool visible);
    void SetValue(u32 value);
    void Clear();
    u8 unk04[0x34 - 4];
};

class RPBoxLytJudge : public RPBoxLayout {
public:
    virtual ~RPBoxLytJudge();
    BOX_LAYOUT_METHODS;
    void Begin();
    void Show(const RPBoxLayoutArg& arg);
    void Hide();
    void SetPair(int left, int right);
    void SetWinner(int left, int right);
    u8 unk04[0x9C - 4];
    RPBoxLayoutArg mArg;
    u8 unkE4[0x10];
    int mState;
    u32 unkF8;
};

class RPBoxLytFTest : public RPBoxLayout {
public:
    virtual ~RPBoxLytFTest();
    BOX_LAYOUT_METHODS;
    void Show(int index);
    void Hide(int index);
    void SetValue(f32 value);
    void SetResult(u32 result, bool success);
    u8 unk04[0xB8 - 4];
};

class RPBoxLytExplain : public RPBoxLayout {
public:
    virtual ~RPBoxLytExplain();
    BOX_LAYOUT_METHODS;
    void Show(int index, bool visible, s32 value, u32 mode);
    void Hide();
    u8 unk04[0x24 - 4];
    bool mVisible;
    u8 unk25[7];
};
#undef BOX_LAYOUT_METHODS

static const char* sLayouts[] = {"boxMsg_00.brlyt", "boxGauge_00.brlyt",
                                 "boxJudge_00.brlyt", "boxFTest_00.brlyt",
                                 "boxEx_00.brlyt"};

RPBoxLayoutManager* RPBoxLayoutManager::spInstance = NULL;
void RPBoxLayoutManager::CreateInstance() {
    spInstance = new RPBoxLayoutManager();
}

void RPBoxLayoutManager::DestroyInstance() {
    delete spInstance;
    spInstance = NULL;
}

inline RPBoxLayoutManager::RPBoxLayoutManager() {}
RPBoxLayoutManager::~RPBoxLayoutManager() {}

void RPBoxLayoutManager::Create() {
    mpGauge = new RPBoxLytGauge;
    mpJudge = new RPBoxLytJudge;
    mpTest = new RPBoxLytFTest;
    mpExplain = new RPBoxLytExplain;
    mpGauge->Create();
    mpJudge->Create();
    mpTest->Create();
    mpExplain->Create();
}

void RPBoxLayoutManager::LoadResource() {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive();
    void* pData =
        RPSysResourceManager::GetFileFromArchive(pArchive, "boxing.arc");
    mpAccessor = RPSysLytResAccessor::create(NULL);
    mpAccessor->mountArchive(pData);
    void* pMessage =
        RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpMessage = new RPSysMessage(pMessage, NULL);
    mpGauge->LoadResource(sLayouts[1]);
    mpJudge->LoadResource(sLayouts[2]);
    mpTest->LoadResource(sLayouts[3]);
    mpExplain->LoadResource(sLayouts[4]);
    mScale = 1.0f;
}

void RPBoxLayoutManager::Reset() {
    mScale = 1.0f;
    mpGauge->Reset();
    mpJudge->Reset();
    mpTest->Reset();
    mpExplain->Reset();
}

void RPBoxLayoutManager::Calculate() {
    mpJudge->Calculate();
    mpExplain->Calculate();
    mpGauge->Calculate();
    mpTest->Calculate();
}

void RPBoxLayoutManager::Draw() {
    mpGauge->Draw();
    mpJudge->Draw();
    mpTest->Draw();
    mpExplain->Draw();
}

void RPBoxLayoutManager::Finish() {
    mpGauge->Finish();
    mpJudge->Finish();
    mpTest->Finish();
    mpExplain->Finish();
}

void RPBoxLayoutManager::Dispatch(RPBoxLayoutArg arg) {
    mArg = arg;
    switch (arg.unk00) {
    case 1:
        switch (arg.unk04) {
        case 0:
            mpGauge->SetVisible(true);
            break;
        case 1:
            mpGauge->SetValue(arg.unk20);
            break;
        case 2:
            mpGauge->Clear();
            break;
        case 3:
            mpGauge->SetVisible(false);
            break;
        }
        break;
    case 2:
        DispatchJudge(arg);
        break;
    case 3:
        DispatchTest(arg);
        break;
    case 4:
        DispatchExplain(arg);
        break;
    }
}

void RPBoxLayoutManager::SetTime(int frames) {
    mpGauge->SetTime(frames);
}
void RPBoxLayoutManager::SetTestValue(f32 value) {
    mpTest->SetValue(value);
}
bool RPBoxLayoutManager::IsExplaining() const {
    return mpExplain->mVisible;
}
int RPBoxLayoutManager::GetJudgeState() const {
    return mpJudge->mState;
}

void RPBoxLayoutManager::DispatchJudge(const RPBoxLayoutArg& arg) {
    switch (arg.unk04) {
    case 0:
        mpJudge->Begin();
        break;
    case 1: {
        RPBoxLayoutArg copy(arg);
        mpJudge->Show(copy);
        break;
    }
    case 2:
        mpJudge->Hide();
        break;
    case 3:
        mpJudge->SetPair(3, 3);
        break;
    case 4:
        mpJudge->SetPair(4, 4);
        break;
    case 5:
        mpJudge->SetPair(5, 5);
        break;
    case 6:
        mpJudge->SetPair(6, 6);
        break;
    case 7:
        mpJudge->SetPair(7, 7);
        break;
    case 8:
        mpJudge->SetPair(8, 8);
        break;
    case 9:
        mpJudge->SetWinner(1, 2);
        break;
    case 10:
        mpJudge->SetWinner(2, 1);
        break;
    }
}

void RPBoxLayoutManager::DispatchTest(const RPBoxLayoutArg& arg) {
    switch (arg.unk04) {
    case 0:
        mpTest->Show(1);
        break;
    case 1:
        mpTest->Hide(1);
        break;
    case 2:
        mpTest->Show(2);
        break;
    case 3:
        mpTest->Hide(2);
        break;
    case 4:
        mpTest->Show(3);
        break;
    case 5:
        mpTest->Hide(3);
        break;
    case 6:
        SetTestValue(arg.unk24);
        break;
    case 7:
        mpTest->SetResult(arg.unk28, arg.unk2C == 1);
        break;
    }
}

void RPBoxLayoutManager::DispatchExplain(const RPBoxLayoutArg& arg) {
    int index;
    bool show = false;
    switch (arg.unk04) {
    case 0:
    case 6:
        index = 0;
        break;
    case 1:
    case 7:
        index = 1;
        break;
    case 2:
    case 8:
        index = 2;
        break;
    case 3:
    case 9:
        index = 3;
        break;
    case 4:
    case 10:
        index = 4;
        break;
    case 5:
    case 11:
        index = 5;
        break;
    case 12:
    case 18:
        index = 6;
        break;
    case 13:
    case 19:
        index = 7;
        break;
    case 14:
    case 20:
        index = 8;
        break;
    case 15:
    case 21:
        index = 9;
        break;
    case 16:
    case 22:
        index = 10;
        break;
    case 17:
    case 23:
        index = 11;
        break;
    }
    switch (arg.unk04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        show = true;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        show = false;
        break;
    }
    if (show) {
        mpExplain->Show(index, show, arg.unk08, arg.unk44);
    } else {
        mpExplain->Hide();
    }
}
