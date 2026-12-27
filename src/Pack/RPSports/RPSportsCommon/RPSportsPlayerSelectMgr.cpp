#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytMenuFrame.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerSelect.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerSelectMgr.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>
extern "C" {
void fn_801E02B0(RPSportsPlayerSelectMgr*, int);
void fn_801E12E8(RPSportsPlayerSelectMgr*, bool*, bool*);

void fn_801DFBF0(RPSportsPlayerSelectMgr*, int, int);
}
inline int RPSportsPlayerSelectMgr::RemoteGroup() const {
    return EGG::CoreControllerMgr::instance()
               ->getNthController(channel)
               ->getChannelID() +
           2;
}
inline int RPSportsPlayerSelectMgr::Group() const {
    switch (source) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return RemoteGroup();
    default:
        return 1;
    }
}
RPSportsPlayerSelectMgr::RPSportsPlayerSelectMgr(RPSportsLytMenuFrame* f,
                                                 RPUtlLytFrameCursor* c,
                                                 RPUtlLytFrameCursor* c2,
                                                 RPSportsKokeshiMgr* a) {
    message = NULL;
    state = -1;
    avatars = a;
    frame = f;
    cursor = c;
    second = c2;
    groups = new Page[6];
    layout = new RPSportsLytPlayerSelect();
    InitRemote(false, 0);
}
void RPSportsPlayerSelectMgr::LoadResource(EGG::Archive* archive,
                                           RPSysMessage* msg) {
    message = msg;
    layout->LoadResource(archive);
}
void RPSportsPlayerSelectMgr::Begin(int p) {
    player = p;
    channel = RPSysPlayerMgr::GetInstance()->getChannel(p);
    int i = 0;
    groups[i].ready = true;
    groups[i].unk04 = 0;
    groups[i].count = avatars->GetCount(0);
    groups[i].page = 0;
    groups[i].pages = (groups[i].count - 1) / 10 + 1;
    groups[i].visible = groups[i].count < 10 ? groups[i].count : 10;
    i = 1;
    groups[i].ready = true;
    groups[i].unk04 = 0;
    groups[i].count = avatars->GetCount(1);
    groups[i].page = 0;
    groups[i].pages = 1;
    groups[i].visible = avatars->GetCount(1);
    ChooseGroup();
    state = 0;
    question = 0;
    hover = 15;
    frame->HoverBack(0, -1);
    cursor->Reset();
    second->Reset();
    layout->Reset();
    layout->SetPlayer(message, player,
                      RPSysPlayerMgr::GetInstance()->getPlayerNum() == 1);
    layout->SetButtonState(source, 2, true);
    if (groups[Group()].pages > 1)
        layout->SetArrowVisible(1, true, false);
    layout->SetMessages(message);
    fn_801E02B0(this, 0);
    avatars->SetVisible(true);
    avatars->Highlight(player);
}
void RPSportsPlayerSelectMgr::Draw() {
    if (state >= 0 && state != 16 && state != 19)
        layout->Draw();
}
void RPSportsPlayerSelectMgr::DrawCursors() {
    if (state >= 0 && state != 16 && state != 19) {
        layout->DrawArrows();
        second->Draw();
        cursor->Draw();
    }
}
RPSportsPlayerSelectMgr::Selection RPSportsPlayerSelectMgr::GetSelection() {
    Selection result;
    result.group = Group();
    result.index = Index(result.group);
    return result;
}
void RPSportsPlayerSelectMgr::UpdateEntry(bool ready) {
    bool show = true, blocked = false;
    fn_801E12E8(this, &show, &blocked);
    bool delay = false;
    if (RPSysProjectLocal::GetInstance()->getPackType() == 0 &&
        RPSysGameOption::GetInstance()->getNextSceneID() == 11)
        delay = true;
    else
        frame->ShowPlayer(player);
    if (!layout->IsAnimating() && ready) {
        if (show && !blocked)
            cursor->SetVisible(true);
        if (delay)
            frame->ShowPlayer(player);
        state = 1;
    }
}
inline bool RPSportsPlayerSelectMgr::AtStart() const {
    return source == 0 ? groups[source].page == 0 : true;
}
inline bool RPSportsPlayerSelectMgr::AtEnd() const {
    return source == 0 ? groups[source].page >= groups[source].pages - 1 : true;
}
inline bool RPSportsPlayerSelectMgr::Taken() const {
    if (button >= 5 && button < 15) {
        int group = Group();
        int idx = Index(group);
        return avatars->IsSelected(group, idx, (u16)player);
    }
    return false;
}
void RPSportsPlayerSelectMgr::SlidePage() {
    if (!layout->IsPushIdle())
        return;
    bool first = AtStart(), last = AtEnd();
    if (button == 3) {
        layout->Slide(true);
        fn_801E02B0(this, 1);
        if (groups[Group()].pages > 1) {
            if (first)
                layout->SetArrowVisible(0, true, false);
            if (AtEnd())
                layout->SetArrowVisible(1, false, false);
        }
    } else {
        layout->Slide(false);
        fn_801E02B0(this, -1);
        if (groups[Group()].pages > 1) {
            if (last)
                layout->SetArrowVisible(1, true, false);
            if (AtStart())
                layout->SetArrowVisible(0, false, false);
        }
    }
    state = 4;
}
void RPSportsPlayerSelectMgr::FinishSlide() {
    if (layout->IsSliding())
        return;
    layout->ResetSlide(true);
    fn_801E02B0(this, 0);
    EGG::Vector2f pos = RPSysCursorDrawMgr::GetInstance()->getPlayerCursorPos(
        (RPSysCursorDrawMgr::EPlayer)player);
    for (int i = 0; i < 15; ++i)
        layout->SetButtonState(i, 0, false);
    button = ArrowTarget();
    previous = button;
    cursor->SetVisible(true);
    for (int i = 0; i < 15; ++i)
        if (IsEnabled(i) && layout->IsInside(i, pos)) {
            button = i;
            cursor->SetVisible(false);
        }
    if (!Taken())
        layout->SetButtonState(button, 1, false);
    if (button != 3 && button != 4)
        previous = button;
    state = 1;
}
void RPSportsPlayerSelectMgr::UpdateSource() {
    if (avatars->GetAlpha() != 0)
        return;
    for (int i = 0; i < 6; ++i)
        avatars->HideGroup(i);
    for (int i = 0; i < 15; ++i)
        layout->SetButtonState(i, 0, false);
    if (button == 0) {
        if (groups[button].count > 0)
            state = 12;
        else
            Ask(3);
    } else if (button == 1)
        state = 12;
    else {
        int group = RemoteGroup();
        if (groups[group].ready) {
            if (groups[group].count > 0)
                state = 12;
            else
                Ask(2);
        } else {
            layout->ShowMessage(true);
            state = 8;
        }
    }
}
void RPSportsPlayerSelectMgr::ShowSource() {
    fn_801E02B0(this, 0);
    avatars->SetVisible(true);
    if (!AtStart())
        layout->SetArrowVisible(0, true, false);
    if (!AtEnd())
        layout->SetArrowVisible(1, true, false);
    if (groups[Group()].count > 0) {
        button = FirstButton();
        previous = button;
    } else {
        button = source;
        previous = button;
        layout->SetButtonState(button, 1, false);
        for (int i = 5; i < 15; ++i)
            layout->SetButtonState(i, 0, false);
    }
    state = 13;
}
void RPSportsPlayerSelectMgr::FinishSource() {
    if (avatars->GetAlpha() != 255)
        return;
    Group();
    EGG::Vector2f pos = RPSysCursorDrawMgr::GetInstance()->getPlayerCursorPos(
        (RPSysCursorDrawMgr::EPlayer)player);
    cursor->SetVisible(true);
    for (int i = 0; i < 15; ++i)
        if (IsEnabled(i) && layout->IsInside(i, pos)) {
            button = i;
            cursor->SetVisible(false);
        }
    if (!Taken())
        layout->SetButtonState(button, 1, false);
    if (button != 3 && button != 4)
        previous = button;
    state = 1;
}
void RPSportsPlayerSelectMgr::Ask(int q) {
    typedef RPSysSystemWinMgr Win;
    Win* win = Win::GetInstance();
    if (q == 1) {
        if (RPSysProjectLocal::GetInstance()->getPackType() == 0) {
            win->setSystemWindow(Win::cWindowType_Message, 0x104, NULL);
            win->setDefaultCursor(Win::cButton_Left);
        } else {
            win->setSystemWindow(Win::cWindowType_Message, 0x105, NULL);
            win->setDefaultCursor(Win::cButton_Left);
        }
    } else if (q == 2)
        win->setSystemWindow(Win::cWindowType_Message, 0xfb, NULL);
    else if (q == 3) {
        win->setSystemWindow(Win::cWindowType_Message, 0xfa, NULL);
        win->setDefaultCursor(Win::cButton_Left);
    } else if (q == 4)
        win->setSystemWindow(Win::cWindowType_Message, 0xa1, NULL);
    win->setPlayerSeparate((RPSysCursorDrawMgr::EPlayer)player);
    question = q;
    state = 20;
}
void RPSportsPlayerSelectMgr::Answer(bool yes) {
    if (question == 1) {
        if (yes) {
            layout->SetButtonState(button, 2, false);
            cursor->SetVisible(false);
            fn_801DFBF0(this, player, button);
            state = 14;
        } else
            state = 1;
    } else if (question == 2)
        state = 12;
    else if (question == 3) {
        if (yes)
            state = 12;
        else {
            RPSysSceneMgr::GetInstance()->returnToMenu(false);
            state = 21;
        }
    } else if (question == 4)
        state = 12;
}
void RPSportsPlayerSelectMgr::InitRemote(bool active, int chan) {
    if (active) {
        int i = chan + 2;
        if (!groups[i].ready) {
            groups[i].ready = true;
            groups[i].unk04 = 0;
            groups[i].count = avatars->GetCount(i);
            groups[i].page = 0;
            groups[i].pages = 1;
            groups[i].visible = avatars->GetCount(i);
        }
    } else
        for (int i = 2; i < 6; ++i) {
            groups[i].ready = false;
            groups[i].unk04 = 0;
            groups[i].count = 0;
            groups[i].page = 0;
            groups[i].pages = 1;
            groups[i].visible = 0;
        }
}
void RPSportsPlayerSelectMgr::ChooseGroup() {
    int used = 0;
    for (int i = 0; i < player; ++i) {
        RPSportsKokeshiMgr::Selection s = *avatars->GetSelection(i);
        if (s.group == 0 || s.source == 0)
            ++used;
    }
    if (groups[0].count > used)
        source = 0;
    else
        source = 1;
    button = FirstButton();
    previous = button;
}
bool RPSportsPlayerSelectMgr::IsEnabled(int b) const {
    if (b == 0)
        return true;
    if (b == 1)
        return true;
    if (b == 2)
        return true;
    if (b < 3)
        return true;
    if (b == 3)
        return !(source == 0 ? groups[source].page >= groups[source].pages - 1
                             : true);
    if (b == 4)
        return !(source == 0 ? groups[source].page == 0 : true);
    if (source == 0)
        return groups[0].visible + 5 - b > 0;
    if (source == 1)
        return (b >= 6 && b < 9) || (b >= 11 && b < 14);
    return b - 5 < groups[RemoteGroup()].visible;
}
int RPSportsPlayerSelectMgr::Index(int group) const {
    if (group == 1) {
        if (button > 5 && button < 9)
            return button - 6;
        if (button > 10 && button < 14)
            return button - 8;
        return -1;
    }
    return button + groups[group].page * 10 - 5;
}
int RPSportsPlayerSelectMgr::FirstButton() {
    int group = Group();
    for (int i = 0; i < 4; ++i) {
        int idx = i + groups[group].page * 10;
        if (i < groups[group].visible &&
            !avatars->IsSelected(group, idx, (u16)player)) {
            if (group == 1)
                return i < 3 ? i + 6 : 11;
            return i + 5;
        }
    }
    int fallback = 5;
    if (group == 1)
        fallback = 6;
    return fallback;
}
int RPSportsPlayerSelectMgr::ArrowTarget() {
    if (button == 4) {
        if (previous >= 10 && previous < 14)
            return 14;
        return 9;
    }
    if (button == 3) {
        if (previous >= 10 && previous <= 14)
            return groups[Group()].visible <= 5 ? 5 : 10;
        return 5;
    }
    return 5;
}
