#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytHandSelect.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPTMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerNumSelectMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerSelectScene/RPSportsPlayerSelectScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsRenderUtility.h>
#include <Pack/RPSystem.h>

class PlayerRemoteEntry {
public:
    int unk00, state, unk08, remoteCount, lastPlayer;
};
class PlayerSelection;
class RPSportsLytMenuFrame {
public:
    explicit RPSportsLytMenuFrame(int);
    virtual void Load(EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    u8 data[0x284];
};
extern "C" {
nw4r::lyt::Pane* fn_801D6710(RPSportsLytMenuFrame*);
void fn_801D6718(RPSportsLytMenuFrame*, RPSysMessage*, int, int,
                 const wchar_t*);
void fn_801DD76C(PlayerRemoteEntry*);
void fn_801DD740(PlayerRemoteEntry*);
void fn_801DD798(PlayerRemoteEntry*, bool);
void fn_801E237C(PlayerSelection*);
void fn_801E2308(PlayerSelection*);
void fn_801E2970(PlayerSelection*, int);
void fn_801D6AE4(RPSportsLytMenuFrame*, int, RPSysMessage*, u32, u32, int, ...);
void fn_801D67BC(RPSportsLytMenuFrame*, int);
}

RPSportsPlayerSelectScene::~RPSportsPlayerSelectScene() {}
void RPSportsPlayerSelectScene::UserDraw() {
    using namespace RPSportsRenderUtility;
    if (GetCurrentViewNo() == 1) {
        if (GetRenderPass() == 5) {
            if (background)
                background->draw();
            fn_801DD76C(remotes);
            fn_801E237C(selection);
            if (state == 9)
                RPSportsLytHandSelect::GetInstance()->Draw();
            RPSportsPlayerNumSelectMgr::GetInstance()->DrawSelect();
            frame->Draw();
            fn_801DD740(remotes);
            if (state == 9)
                RPSportsLytHandSelect::GetInstance()->DrawCursors();
            RPSportsPlayerNumSelectMgr::GetInstance()->DrawCursor();
        }
    } else if (GetCurrentViewNo() == 4 && GetRenderPass() == 5) {
        fn_801E2308(selection);
        RPSportsPlayerNumSelectMgr::GetInstance()->DrawAdvice();
    }
}
void RPSportsPlayerSelectScene::Exit() {
    RPSportsLytHandSelect::GetInstance()->Exit();
    RPSportsLytHandSelect::Destroy();
    RPSportsPlayerNumSelectMgr::Destroy();
    if (RPSportsPTMenuBgModel::GetInstance())
        RPSportsPTMenuBgModel::Destroy();
    RPSysCoreController::disableConnection();
}
void RPSportsPlayerSelectScene::UpdateRemotes() {
    fn_801DD798(remotes, isSceneDisplay());
    if (remotes->state == 11) {
        RPSysPlayerMgr::GetInstance()->setPlayerNum(remotes->lastPlayer + 1);
        RPSysPlayerMgr::GetInstance()->setRemoteNum(remotes->remoteCount);
        player = 0;
        restored = RestorePlayers();
        if (restored)
            state = 10;
        else
            state = 3;
        bool dirty = avatars->IsDirty();
        avatars->ClearDirty();
        if (dirty)
            SaveSelection(state, false);
        if (state == 3)
            PlayRemote(player, true, false);
    } else if (remotes->state == 13)
        state = 14;
}
void RPSportsPlayerSelectScene::BeginPlayer() {
    typedef RPSysCursorDrawMgr Cursor;
    if (state != 3) {
        if (state == 4) {
            Cursor::GetInstance()->fadePlayerCursor((Cursor::EPlayer)player);
            player++;
            PlayRemote(player, false, false);
        } else if (state == 5) {
            Cursor::GetInstance()->fadePlayerCursor((Cursor::EPlayer)player);
            player--;
            PlayRemote(player, false, false);
        }
    }
    Cursor::GetInstance()->createPlayerCursor((Cursor::EPlayer)player);
    avatars->Reset();
    avatars->SetView(0, 1);
    fn_801E2970(selection, player);
    state = 6;
}

void RPSportsPlayerSelectScene::BeginHands() {
    typedef RPSysCursorDrawMgr Cursor;
    typedef RPSportsPlayerData Data;
    if (state != 7 && state == 8) {
        Cursor::GetInstance()->fadePlayerCursor((Cursor::EPlayer)player);
        player--;
        PlayRemote(player, false, false);
    }
    Cursor::GetInstance()->createPlayerCursor((Cursor::EPlayer)player);
    Data* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(player)->getSportsPlayerData();
    RPSportsLytHandSelect* hands = RPSportsLytHandSelect::GetInstance();
    hands->SetLeftHand(0, data->getHandPrimary(Data::ESport_Tns));
    hands->SetLeftHand(1, data->getHandPrimary(Data::ESport_Bsb));
    hands->SetLeftHand(2, data->getHandSecondary(Data::ESport_Bsb));
    hands->SetLeftHand(3, data->getHandPrimary(Data::ESport_Box));
    hands->SetLeftHand(4, data->getHandPrimary(Data::ESport_Gol));
    hands->SetLeftHand(5, data->getHandPrimary(Data::ESport_Bow));
    int current = player;
    hands->SetPlayer(RPSysPlayerMgr::GetInstance()->getChannel(current),
                     current);
    s32 id = RPSysGameOption::GetInstance()->getNextSceneID();
    if (id == 6)
        hands->SetSport(5);
    else if (id == 3)
        hands->SetSport(5);
    else if (id == 4)
        hands->SetSport(5);
    else
        hands->SetSport(5);
    hands->Start();
    avatars->Reset();
    avatars->SetView(1, 1);
    avatars->SetVisible(true);
    int index = avatars->GetSelection(player)->index;
    RPSportsKokeshiMgr::Selection* selected = avatars->GetSelection(player);
    avatars->Bind(fn_801D6710(frame), NULL, selected->group, index);
    fn_801D67BC(frame, player);
    fn_801D6718(frame, message, 455, 0,
                avatars->GetSelection(player)->head->GetName());
    state = 9;
}
void RPSportsPlayerSelectScene::UpdateHands() {
    typedef RPSportsPlayerData Data;
    RPSportsLytHandSelect* hands = RPSportsLytHandSelect::GetInstance();
    hands->Calculate();
    fn_801D67BC(frame, player);
    avatars->Update();
    if (hands->IsDone()) {
        Data* data = RPSysPlayerMgr::GetInstance()
                         ->getPlayer(player)
                         ->getSportsPlayerData();
        data->setHandPrimary((Data::EHand)hands->IsLeftHand(0),
                             Data::ESport_Tns);
        data->setHandPrimary((Data::EHand)hands->IsLeftHand(1),
                             Data::ESport_Bsb);
        data->setHandSecondary((Data::EHand)hands->IsLeftHand(2),
                               Data::ESport_Bsb);
        data->setHandPrimary((Data::EHand)hands->IsLeftHand(3),
                             Data::ESport_Box);
        data->setHandPrimary((Data::EHand)hands->IsLeftHand(4),
                             Data::ESport_Gol);
        data->setHandPrimary((Data::EHand)hands->IsLeftHand(5),
                             Data::ESport_Bow);
        if (player + 1 >= remotes->lastPlayer + 1)
            SaveSelection(11, true);
        else
            SaveSelection(4, true);
    } else if (hands->IsCancelled())
        state = 3;
}
void RPSportsPlayerSelectScene::LeaveScene() {
    avatars->Update();
    if (!isSceneChangeEnable())
        return;
    if (mode == 0) {
        s32 id = RPSysGameOption::GetInstance()->getNextSceneID();
        if (id == 10)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(id, false);
        else if (id == 11)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(id, false);
        else if (id == 26)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(26, false);
        else
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(2, false);
    } else
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(26, false);
}
void RPSportsPlayerSelectScene::UpdateConnection() {
    if (!RPSysSceneMgr::GetInstance()->isShutDownReserved() &&
        frameCount > 30) {
        RPSysSystemWinMgr* window = RPSysSystemWinMgr::GetInstance();
        if (!disconnected) {
            window->setSystemWindow((RPSysSystemWinMgr::E_WINDOW_TYPE)0, 0x10F,
                                    NULL, 0);
            window->setCursors();
            if ((state >= 3 && state <= 10) ||
                (state == 16 && previous >= 3 && previous <= 11))
                PlayRemote(player, true, true);
        } else if (window->getResult() == 6)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(-1, true);
        disconnected = RPSysCoreController::isDisconnectOccurred();
    }
    avatars->Update();
    frameCount++;
}
bool RPSportsPlayerSelectScene::RestorePlayers() {
    int count = RPSysPlayerMgr::GetInstance()->getPlayerNum();
    bool valid = false;
    if (restore[count]) {
        RPSysPlayerMgr::GetInstance()->loadOldData();
        valid = RPSysPlayerMgr::GetInstance()->isValidOldData();
        if (valid)
            for (int i = 0; i < count; i++) {
                if (RPSysPlayerMgr::GetInstance()->isCtrlOldData(i)) {
                    int channel = RPSysPlayerMgr::GetInstance()->getChannel(i);
                    if (static_cast<RPSysCoreController*>(
                            EGG::CoreControllerMgr::instance()
                                ->getNthController(channel))
                            ->isCoreBaseDevice()) {
                        avatars->RequestCreate(
                            EGG::CoreControllerMgr::instance()
                                ->getNthController(channel)
                                ->getChannelID());
                    } else
                        valid = false;
                }
            }
    }
    if (valid)
        restore[count] = false;
    return valid;
}
void RPSportsPlayerSelectScene::SetTitle(int title) {
    if (!mode) {
        s32 id = RPSysGameOption::GetInstance()->getNextSceneID();
        if (id == 6)
            fn_801D6AE4(frame, 402, message, 402, 0, 0);
        else if (id == 3)
            fn_801D6AE4(frame, 403, message, 403, 0, 0);
        else if (id == 4)
            fn_801D6AE4(frame, 404, message, 404, 0, 0);
        else if (id == 14)
            fn_801D6AE4(frame, 405, message, 405, 0, 0);
        else if (id == 7)
            fn_801D6AE4(frame, 406, message, 406, 0, 0);
        else if (id == 10)
            fn_801D6AE4(frame, 407, message, 407, 0, 0);
        else if (id == 11)
            fn_801D6AE4(frame, 408, message, 408, 0, 0);
    } else
        fn_801D6AE4(frame, title, message, title, 0, 0);
}
