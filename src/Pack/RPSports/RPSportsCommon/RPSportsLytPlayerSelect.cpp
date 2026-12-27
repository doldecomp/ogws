#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerSelect.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
using nw4r::lyt::Pane;
static inline Pane* FindScene(RPSysLayout* layout) {
    return layout->findPane("N_scene_00");
}

RPSportsLytPlayerSelect::RPSportsLytPlayerSelect() {
    for (int i = 0; i < 15; ++i)
        states[i] = 6;
    layout = NULL;
    for (int i = 0; i < 46; ++i)
        anm[i] = NULL;
}

void RPSportsLytPlayerSelect::LoadResource(EGG::Archive* archive) {
    RPSysLytResAccessor* acc = RPSysLytResAccessor::create(NULL);
    void* data =
        RPSysResourceManager::GetFileFromArchive(archive, "playerSelect.arc");
    acc->mountArchive(data);
    layout = RPSysLayout::create(NULL, acc, "playerSelect_00.brlyt");
    const char* names[] = {"playerSelect_00_inFrame_00.brlan",
                           "playerSelect_00_outFrame_00.brlan",
                           "playerSelect_00_activeArrow_00.brlan",
                           "playerSelect_00_activeArrow_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_activePlayer_00.brlan",
                           "playerSelect_00_pushArrow_00.brlan",
                           "playerSelect_00_pushArrow_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_pushPlayer_00.brlan",
                           "playerSelect_00_moveArrow_00.brlan",
                           "playerSelect_00_moveArrow_00.brlan",
                           "playerSelect_00_inoutArrow_00.brlan",
                           "playerSelect_00_inoutArrow_00.brlan",
                           "playerSelect_00_slidePlayer_00.brlan",
                           "playerSelect_00_activeButton_00.brlan",
                           "playerSelect_00_activeButton_00.brlan",
                           "playerSelect_00_activeButton_00.brlan",
                           "playerSelect_00_pushButton_00.brlan",
                           "playerSelect_00_pushButton_00.brlan",
                           "playerSelect_00_pushButton_00.brlan",
                           "playerSelect_00_activeButton_01.brlan",
                           "playerSelect_00_activeButton_01.brlan",
                           "playerSelect_00_activeButton_01.brlan",
                           "playerSelect_00_pushButton_01.brlan",
                           "playerSelect_00_pushButton_01.brlan",
                           "playerSelect_00_pushButton_01.brlan",
                           "playerSelect_00_inoutText_00.brlan",
                           "playerSelect_00_moveText_00.brlan",
                           "playerSelect_00_loopMark_00.brlan"};
    for (int i = 0; i < 46; ++i)
        anm[i] = layout->createAnmObj(NULL, acc, names[i]);
}

void RPSportsLytPlayerSelect::Reset() {
    layout->unbindAllAnmObj();
    {
        Pane* p = FindScene(layout);
        RPSysLayout::unbindAnmObjToPane(anm[0], p, true);
        RPSysLayout::unbindAnmObjToPane(anm[1], p, true);
        RPSysLayout::bindAnmObjToPane(anm[0], p, true);
        anm[0]->play();
    }
    Pane* p = layout->findPane("N_faceAll_00");
    RPSysLayout::bindAnmObjToPane(anm[30], p, true);
    p = layout->findPane("N_faceAll_01");
    RPSysLayout::bindAnmObjToPane(anm[30], p, true);
    anm[30]->play();
    anm[30]->stop();
    for (int i = 0; i < 15; ++i) {
        states[i] = -1;
        SetButtonState(i, 0, false);
    }
    p = layout->findPane("N_arrowR_00");
    RPSysLayout::forceBindAnmObjToPane(anm[26], p, false);
    p = layout->findPane("N_arrowL_00");
    RPSysLayout::forceBindAnmObjToPane(anm[27], p, false);
    anm[26]->play();
    anm[27]->play();
    anm[26]->setPlayMode(RPSysFrameCtrl::cPlayMode_Loop);
    anm[27]->setPlayMode(RPSysFrameCtrl::cPlayMode_Loop);
    SetArrowVisible(0, false, true);
    SetArrowVisible(1, false, true);
    SetDrawMode(0);
}

void RPSportsLytPlayerSelect::Calculate() {
    layout->calc();
}

void RPSportsLytPlayerSelect::Draw() {
    SetDrawMode(2);
    layout->draw();
}

void RPSportsLytPlayerSelect::DrawArrows() {
    SetDrawMode(1);
    layout->draw();
    SetDrawMode(0);
}

void RPSportsLytPlayerSelect::SetPlayer(RPSysMessage* msg, int player,
                                        bool single) {
    RPSysLytTextBox* text = layout->findTextBox("T_playerSelect");
    if (single)
        text->setMessage(msg, 600, 1, 0);
    else {
        wchar_t number[8];
        RPSysStringUtility::GetStringHalfSizeNumber(player + 1, number, 8,
                                                    false);
        text->setMessage(msg, 600, 0, 1, number);
    }
    Pane* p = layout->findPane("W_baseLine_01");
    RPSysLayout::bindAnmObjToPane(anm[45], p, true);
    anm[45]->play();
    ApplyPlayerColor(player);
}

void RPSportsLytPlayerSelect::SetMessages(RPSysMessage* msg) {
    layout->findTextBox("T_button_00")->setMessage(msg, 610, 0, 0);
    layout->findTextBox("T_button_01")->setMessage(msg, 611, 0, 0);
    layout->findTextBox("T_button_02")->setMessage(msg, 612, 0, 0);
    layout->findTextBox("T_message_00")->setMessage(msg, 613, 0, 0);
}

void RPSportsLytPlayerSelect::Hide() {
    Pane* p = layout->findPane("N_scene_00");
    RPSysLayout::unbindAnmObjToPane(anm[0], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[1], p, true);
    RPSysLayout::bindAnmObjToPane(anm[1], p, false);
    anm[1]->play();
}

bool RPSportsLytPlayerSelect::IsAnimating() const {
    if (anm[0]->isPlaying() || anm[1]->isPlaying())
        return true;
    return false;
}

bool RPSportsLytPlayerSelect::IsInside(int i, const EGG::Vector2f& point) {
    const char* names[] = {"B_button_00", "B_button_01", "B_button_02",
                           "B_arrowR_00", "B_arrowL_00", "B_face_00",
                           "B_face_01",   "B_face_02",   "B_face_03",
                           "B_face_04",   "B_face_05",   "B_face_06",
                           "B_face_07",   "B_face_08",   "B_face_09"};
    Pane* p = layout->findPane(names[i]);
    return layout->isInsideBounding(RPSysLayout::castToBounding(p), point);
}

void RPSportsLytPlayerSelect::SetButtonState(int i, int state, bool force) {
    if (i >= 3)
        SetItemState(i, state);
    else
        SetActionState(i, state, force);
}

nw4r::lyt::Pane* RPSportsLytPlayerSelect::GetButtonPane(int i) {
    const char* names[] = {"B_button_00", "B_button_01", "B_button_02",
                           "B_arrowR_00", "B_arrowL_00", "B_face_00",
                           "B_face_01",   "B_face_02",   "B_face_03",
                           "B_face_04",   "B_face_05",   "B_face_06",
                           "B_face_07",   "B_face_08",   "B_face_09"};
    return layout->findPane(names[i]);
}

bool RPSportsLytPlayerSelect::IsPushIdle() const {
    for (int i = 14; i < 26; ++i)
        if (anm[i]->isPlaying())
            return false;
    for (int i = 34; i < 37; ++i)
        if (anm[i]->isPlaying())
            return false;
    for (int i = 40; i < 43; ++i)
        if (anm[i]->isPlaying())
            return false;
    return true;
}

bool RPSportsLytPlayerSelect::IsHoverIdle() const {
    for (int i = 2; i < 14; ++i)
        if (anm[i]->isPlaying())
            return false;
    for (int i = 31; i < 34; ++i)
        if (anm[i]->isPlaying())
            return false;
    for (int i = 37; i < 40; ++i)
        if (anm[i]->isPlaying())
            return false;
    return true;
}

void RPSportsLytPlayerSelect::ResetSlide(bool forward) {
    if (forward) {
        anm[30]->play();
        anm[30]->stop();
    } else {
        anm[30]->playFromEnd();
        anm[30]->stop();
    }
}

void RPSportsLytPlayerSelect::Slide(bool forward) {
    if (forward) {
        anm[30]->play();
        anm[30]->setRate(1.0f);
    } else {
        anm[30]->playFromEnd();
        anm[30]->setRate(-1.0f);
    }
}

bool RPSportsLytPlayerSelect::IsSliding() const {
    return anm[30]->isPlaying();
}

void RPSportsLytPlayerSelect::SetArrowVisible(int i, bool show,
                                              bool immediate) {
    // Visibility is indexed left to right, opposite to the animation table.
    int idx = 29 - i;
    if (immediate ||
        (show && anm[idx]->getFrame() > anm[idx]->getFrameMax() - 2.0f) ||
        (!show && anm[idx]->getFrame() < 1.0f)) {
        const char* names[] = {"P_arrowL_00", "P_arrowR_00"};
        Pane* p = layout->findPane(names[i]);
        RPSysLayout::unbindAnmObjToPane(anm[3 - i], p, true);
        RPSysLayout::unbindAnmObjToPane(anm[15 - i], p, true);
        RPSysLayout::unbindAnmObjToPane(anm[idx], p, true);
        RPSysLayout::forceBindAnmObjToPane(anm[idx], p, true);
        if (immediate) {
            if (show) {
                anm[idx]->play();
                anm[idx]->setRate(-1.0f);
                anm[27 - i]->play(-1);
            } else {
                anm[idx]->playFromEnd();
                anm[idx]->setRate(1.0f);
            }
        } else {
            if (show) {
                anm[idx]->playFromEnd();
                anm[idx]->setRate(-1.0f);
                anm[27 - i]->play(-1);
            } else {
                anm[idx]->play();
                anm[idx]->setRate(1.0f);
            }
        }
        states[4 - i] = 0;
    }
}

void RPSportsLytPlayerSelect::ShowMessage(bool reverse) {
    Pane* p = layout->findPane("N_message_00");
    RPSysLayout::unbindAnmObjToPane(anm[43], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[44], p, true);
    RPSysLayout::bindAnmObjToPane(anm[43], p, true);
    if (reverse) {
        anm[43]->playFromEnd();
        anm[43]->setRate(-1.0f);
    } else {
        anm[43]->play();
        anm[43]->setRate(1.0f);
    }
    anm[44]->stop();
}

void RPSportsLytPlayerSelect::MoveMessage() {
    Pane* p = layout->findPane("N_message_00");
    RPSysLayout::unbindAnmObjToPane(anm[43], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[44], p, true);
    RPSysLayout::bindAnmObjToPane(anm[44], p, true);
    anm[44]->play();
}

bool RPSportsLytPlayerSelect::IsMessageAnimating() const {
    if (anm[43]->isPlaying() || anm[44]->isPlaying())
        return true;
    return false;
}

nw4r::lyt::Pane* RPSportsLytPlayerSelect::GetModelPane(int i) {
    const char* names[] = {
        "N_3Dmodel_00", "N_3Dmodel_01", "N_3Dmodel_02", "N_3Dmodel_03",
        "N_3Dmodel_04", "N_3Dmodel_05", "N_3Dmodel_06", "N_3Dmodel_07",
        "N_3Dmodel_08", "N_3Dmodel_09", "N_3Dmodel_10", "N_3Dmodel_11",
        "N_3Dmodel_12", "N_3Dmodel_13", "N_3Dmodel_14", "N_3Dmodel_15",
        "N_3Dmodel_16", "N_3Dmodel_17", "N_3Dmodel_18", "N_3Dmodel_19"};
    return layout->findPane(names[i]);
}

nw4r::lyt::Pane* RPSportsLytPlayerSelect::GetFacePane(int i) {
    const char* names[] = {"N_face_00", "N_face_01", "N_face_02", "N_face_03",
                           "N_face_04", "N_face_05", "N_face_06", "N_face_07",
                           "N_face_08", "N_face_09", "N_face_10", "N_face_11",
                           "N_face_12", "N_face_13", "N_face_14", "N_face_15",
                           "N_face_16", "N_face_17", "N_face_18", "N_face_19"};
    return layout->findPane(names[i]);
}

EGG::Vector2f RPSportsLytPlayerSelect::GetFacePos(int i) {
    const char* names[] = {"N_face_00", "N_face_01", "N_face_02", "N_face_03",
                           "N_face_04", "N_face_05", "N_face_06", "N_face_07",
                           "N_face_08", "N_face_09"};
    Pane* p = layout->findPane(names[i - 5]);
    nw4r::math::MTX34 m = p->GetGlobalMtx();
    return EGG::Vector2f(m._03, m._13);
}

void RPSportsLytPlayerSelect::SetItemState(int i, int state) {
    if (state == states[i])
        return;
    const char* names[] = {"P_arrowR_00", "P_arrowL_00", "N_face_00",
                           "N_face_01",   "N_face_02",   "N_face_03",
                           "N_face_04",   "N_face_05",   "N_face_06",
                           "N_face_07",   "N_face_08",   "N_face_09"};
    int item = i - 3;
    int indices[] = {item + 2, item + 2, item + 14};
    Pane* p = layout->findPane(names[item]);
    RPSysLayout::unbindAnmObjToPane(anm[indices[0]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[1]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[2]], p, true);
    int idx = indices[state];
    RPSysLayout::forceBindAnmObjToPane(anm[idx], p, true);
    if (state < 2) {
        if (states[i] == 2)
            anm[idx]->play();
        else
            anm[idx]->play(-1);
        if (state == 0) {
            anm[idx]->setRate(-1.0f);
            if (i == 3)
                anm[26]->play(-1);
            else if (i == 4)
                anm[27]->play(-1);
        } else if (state == 1) {
            anm[idx]->setRate(1.0f);
            if (i == 3)
                anm[26]->stop();
            else if (i == 4)
                anm[27]->stop();
        }
    } else
        anm[idx]->play();
    states[i] = state;
}

void RPSportsLytPlayerSelect::SetActionState(int i, int state, bool force) {
    if (!force) {
        if (state == states[i])
            return;
        if (state + 3 == states[i])
            return;
    }
    bool reset = false;
    bool end = false;
    // A forced change jumps to the endpoint instead of replaying the transition.
    if (force && state == 2) {
        reset = true;
        state = 3;
    } else if (force && state == 0) {
        reset = true;
        state = 0;
    } else if (state == 0 && states[i] == 2) {
        reset = true;
        state = 3;
    } else if (state == 1 && states[i] == 2) {
        end = true;
        state = 4;
    } else if (state == 1 && states[i] == 5) {
        state += 3;
        end = true;
    } else if (states[i] >= 3)
        state += 3;
    states[i] = state;
    const char* names[] = {"P_button_00", "P_button_01", "P_button_02"};
    // The two sets of three animations are the normal and selected button styles.
    int indices[] = {i + 31, i + 31, i + 34, i + 37, i + 37, i + 40};
    Pane* p = layout->findPane(names[i]);
    RPSysLayout::unbindAnmObjToPane(anm[indices[0]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[1]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[2]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[3]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[4]], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[indices[5]], p, true);
    int idx = indices[state];
    RPSysLayout::forceBindAnmObjToPane(anm[idx], p, true);
    if (state != 2 && state != 5) {
        anm[idx]->play(-1);
        if (state == 0 || state == 3)
            anm[idx]->setRate(-1.0f);
        else if (state == 1 || state == 4)
            anm[idx]->setRate(1.0f);
    } else
        anm[idx]->play();
    if (reset) {
        anm[idx]->play();
        anm[idx]->setRate(-1.0f);
    } else if (end) {
        anm[idx]->playFromEnd();
        anm[idx]->setRate(1.0f);
    }
}

void RPSportsLytPlayerSelect::SetDrawMode(int mode) {
    const char* names[] = {"G_arrow_00", "G_back_00"};
    // Mode 0 draws both groups, 1 draws the arrows, 2 draws the background.
    bool visible = true;
    if (mode == 1)
        visible = false;
    for (int i = 0; i < 2; i++) {
        if (mode != 0)
            visible ^= 1;
        nw4r::lyt::Group* group = layout->findGroup(names[i]);
        if (group) {
            NW4R_UT_LINKLIST_FOREACH (it, group->GetPaneList(), {
                it->mTarget->SetVisible(visible);
            });
        }
    }
}

inline void RPSportsLytPlayerSelect::ApplyPlayerColor(int player) {
    const char* names[] = {"W_baseLine_01", "W_baseLine_02", "W_baseLine_03"};
    for (int i = 0; i < 3; ++i)
        layout->findWindow(names[i])->applyPlayerColor(player, false);
}

// Keep the shared pane names in their original string pool order.
static const char* const sArrowR = "N_arrowR_00";
static const char* const sArrowL = "N_arrowL_00";
static const char* const sFaceA = "N_faceAll_00";
static const char* const sFaceB = "N_faceAll_01";
static const char* const sScene = "N_scene_00";
