#include <Pack/RPSports/RPSportsCommon/RPSportsLytRimoconEntry.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
using nw4r::lyt::Pane;

RPSportsLytRimoconEntry::RPSportsLytRimoconEntry(bool four) {
    fourPlayers = four;
    for (int i = 0; i < 6; i++)
        buttonStates[i] = 3;
    for (int i = 0; i < 4; i++) {
        current[i] = -1;
        requested[i] = 0;
    }
    layout = NULL;
    for (int i = 0; i < 49; i++)
        anm[i] = NULL;
}

void RPSportsLytRimoconEntry::LoadResource(EGG::Archive* archive) {
    RPSysLytResAccessor* acc = RPSysLytResAccessor::create(NULL);
    void* data;
    if (RPSysProjectLocal::GetInstance()->getPackType() ==
        RPSysSceneCreator::cPackType_PartyPack)
        data = RPSysResourceManager::GetFileFromArchive(archive,
                                                        "rimoconEntry_pt.arc");
    else
        data = RPSysResourceManager::GetFileFromArchive(archive,
                                                        "rimoconEntry.arc");
    acc->mountArchive(data);
    layout = RPSysLayout::create(NULL, acc, "rimoconEntry_00.brlyt");
    const char* names[] = {"rimoconEntry_00_inScene_00.brlan",
                           "rimoconEntry_00_outScene_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_activeButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_pushButton_00.brlan",
                           "rimoconEntry_00_offRimocon_00.brlan",
                           "rimoconEntry_00_offRimocon_00.brlan",
                           "rimoconEntry_00_offRimocon_00.brlan",
                           "rimoconEntry_00_offRimocon_00.brlan",
                           "rimoconEntry_00_onRimocon_00.brlan",
                           "rimoconEntry_00_onRimocon_00.brlan",
                           "rimoconEntry_00_onRimocon_00.brlan",
                           "rimoconEntry_00_onRimocon_00.brlan",
                           "rimoconEntry_00_inoutScene2_00.brlan",
                           "rimoconEntry_00_inoutRimoOn_00.brlan",
                           "rimoconEntry_00_loopRimoOff_00.brlan",
                           "rimoconEntry_00_loopRimoOff_00.brlan",
                           "rimoconEntry_00_loopRimoOff_00.brlan",
                           "rimoconEntry_00_loopRimoOff_00.brlan",
                           "rimoconEntry_00_off_onRimo_00.brlan",
                           "rimoconEntry_00_off_onRimo_00.brlan",
                           "rimoconEntry_00_off_onRimo_00.brlan",
                           "rimoconEntry_00_off_onRimo_00.brlan",
                           "rimoconEntry_00_onOffButton_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan",
                           "rimoconEntry_00_off_onLamp_00.brlan"};
    for (int i = 0; i < 49; ++i)
        anm[i] = layout->createAnmObj(NULL, acc, names[i]);
}

void RPSportsLytRimoconEntry::Reset() {
    for (int i = 0; i < 6; i++)
        buttonStates[i] = 3;
    for (int i = 0; i < 4; i++) {
        current[i] = -1;
        requested[i] = 0;
    }
    layout->unbindAllAnmObj();
    layout->findPane("N_play4_00")->SetVisible(fourPlayers);
    layout->findPane("N_rimo4_00")->SetVisible(fourPlayers);
    layout->findPane("N_rimocon4")->SetVisible(fourPlayers);
    layout->findPane("N_play2_00")->SetVisible(!fourPlayers);
    layout->findPane("N_rimo2_00")->SetVisible(!fourPlayers);
    layout->findPane("N_rimocon2")->SetVisible(!fourPlayers);
    Pane* p = layout->findPane("N_rimoEntry_00");
    RPSysLayout::unbindAnmObjToPane(anm[0], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[1], p, true);
    RPSysLayout::bindAnmObjToPane(anm[0], p, true);
    anm[0]->play();
    for (int i = 0; i < 6; i++)
        SetButtonState(i, 0);
    BindPanel();
}

void RPSportsLytRimoconEntry::Calculate() {
    if (!anm[22]->isPlaying()) {
        for (int i = 0; i < 4; i++) {
            if (current[i] == requested[i])
                continue;
            current[i] = requested[i];
            UpdateRemote(i, requested[i]);
            UpdateLamps(i, requested[i]);
        }
    }
    layout->calc();
}

void RPSportsLytRimoconEntry::Draw() {
    layout->draw();
}

void RPSportsLytRimoconEntry::SetMessages(RPSysMessage* msg) {
    layout->findTextBox("T_playMenber_00")->setMessage(msg, 500, 0, 0);
    layout->findTextBox("T_text_04")->setMessage(msg, 510, 0, 0);
    layout->findTextBox("T_text_05")->setMessage(msg, 511, 0, 0);
    layout->findTextBox("T_text_00")->setMessage(msg, 520, 0, 0);
    layout->findTextBox("T_text_01")->setMessage(msg, 521, 0, 0);
    layout->findTextBox("T_text_02")->setMessage(msg, 522, 0, 0);
    layout->findTextBox("T_text_03")->setMessage(msg, 523, 0, 0);
    layout->findTextBox("T_text_06")->setMessage(msg, 530, 0, 0);
    layout->findTextBox("T_text_07")->setMessage(msg, 531, 0, 0);
    layout->findTextBox("T_rimocon_00")->setMessage(msg, 540, 0, 0);
    layout->findTextBox("T_rimocon_01")->setMessage(msg, 541, 0, 0);
}

void RPSportsLytRimoconEntry::SetRemote(int i, int value) {
    requested[i] = value;
}

void RPSportsLytRimoconEntry::Hide() {
    Pane* p = layout->findPane("N_rimoEntry_00");
    RPSysLayout::unbindAnmObjToPane(anm[0], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[1], p, true);
    RPSysLayout::bindAnmObjToPane(anm[1], p, false);
    anm[1]->play();
}

bool RPSportsLytRimoconEntry::IsAnimating() const {
    if (anm[0]->isPlaying() || anm[1]->isPlaying())
        return true;
    return false;
}

void RPSportsLytRimoconEntry::SetButtonState(int i, int state) {
    if (i >= 0 && i < 6 && state != buttonStates[i]) {
        buttonStates[i] = state;
        Pane* p = NULL;
        if (fourPlayers) {
            const char* names[] = {"P_button_00", "P_button_01", "P_button_02",
                                   "P_button_03", "P_button_06", "P_button_07"};
            p = layout->findPane(names[i]);
        } else {
            const char* names[] = {"P_button_04", "P_button_05", NULL,
                                   NULL,          "P_button_06", "P_button_07"};
            if (names[i])
                p = layout->findPane(names[i]);
        }
        if (p) {
            int indices[] = {i + 2, i + 2, i + 8};
            RPSysLayout::unbindAnmObjToPane(anm[indices[0]], p, true);
            RPSysLayout::unbindAnmObjToPane(anm[indices[1]], p, true);
            RPSysLayout::unbindAnmObjToPane(anm[indices[2]], p, true);
            int n = indices[state];
            RPSysLayout::forceBindAnmObjToPane(anm[n], p, true);
            if (state < 2) {
                anm[n]->play(-1);
                if (state == 0)
                    anm[n]->setRate(-1.0f);
                else if (state == 1)
                    anm[n]->setRate(1.0f);
            } else
                anm[n]->play();
        }
    }
}
bool RPSportsLytRimoconEntry::IsInside(int i, const EGG::Vector2f& point) {
    if (i >= 0 && i < 6) {
        Pane* p = NULL;
        if (fourPlayers) {
            const char* names[] = {"B_button_00", "B_button_01", "B_button_02",
                                   "B_button_03", "B_button_06", "B_button_07"};
            if (names[i])
                p = layout->findPane(names[i]);
        } else {
            const char* names[] = {"B_button_04", "B_button_05", NULL,
                                   NULL,          "B_button_06", "B_button_07"};
            if (names[i])
                p = layout->findPane(names[i]);
        }
        if (p) {
            RPSysLytBounding* bound = RPSysLayout::castToBounding(p);
            return layout->isInsideBounding(bound, point);
        }
    }
    return false;
}

nw4r::lyt::Pane* RPSportsLytRimoconEntry::GetButtonPane(int i) {
    Pane* p = NULL;
    if (i >= 0 && i < 6) {
        if (fourPlayers) {
            const char* names[] = {"B_button_00", "B_button_01", "B_button_02",
                                   "B_button_03", "B_button_06", "B_button_07"};
            if (names[i])
                p = layout->findPane(names[i]);
        } else {
            const char* names[] = {"B_button_04", "B_button_05", NULL,
                                   NULL,          "B_button_06", "B_button_07"};
            if (names[i])
                p = layout->findPane(names[i]);
        }
    }
    return p;
}

bool RPSportsLytRimoconEntry::AreButtonsIdle() const {
    for (int i = 8; i < 14; i++)
        if (anm[i]->isPlaying())
            return false;
    return true;
}

void RPSportsLytRimoconEntry::ResetConfirm() {
    buttonStates[4] = 0;
    Pane* p = layout->findPane("P_button_06");
    RPSysLayout::unbindAnmObjToPane(anm[6], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[12], p, true);
    RPSysLayout::unbindAnmObjToPane(anm[32], p, true);
    RPSysLayout::forceBindAnmObjToPane(anm[32], p, true);
    if (anm[32]->getFrame() > 0.0f)
        anm[32]->play(-1);
    else
        anm[32]->play();
}

void RPSportsLytRimoconEntry::ShowPanel(bool show) {
    BindPanel();
    if (show) {
        anm[22]->play();
        anm[22]->setRate(1.0f);
        anm[23]->play();
        anm[23]->setRate(1.0f);
    } else {
        anm[22]->playFromEnd();
        anm[22]->setRate(-1.0f);
        anm[23]->playFromEnd();
        anm[23]->setRate(-1.0f);
    }
}

bool RPSportsLytRimoconEntry::IsPanelAnimating() const {
    for (int i = 22; i < 23; ++i)
        if (anm[i]->isPlaying())
            return true;
    return false;
}

void RPSportsLytRimoconEntry::BindPanel() {
    Pane* p = layout->findPane("N_playerBg_00");
    RPSysLayout::unbindAnmObjToPane(anm[22], p, true);
    RPSysLayout::bindAnmObjToPane(anm[22], p, true);
    p = layout->findPane("N_rimoconBg_00");
    RPSysLayout::unbindAnmObjToPane(anm[22], p, true);
    RPSysLayout::bindAnmObjToPane(anm[22], p, true);
    p = layout->findPane("N_scene2_00");
    RPSysLayout::unbindAnmObjToPane(anm[23], p, true);
    RPSysLayout::bindAnmObjToPane(anm[23], p, true);
    anm[22]->play();
    anm[22]->stop();
    anm[23]->play();
    anm[23]->stop();
}

void RPSportsLytRimoconEntry::UpdateRemote(int i, int state) {
    Pane* p = NULL;
    if (fourPlayers) {
        const char* names[] = {"P_rimo_00", "P_rimo_01", "P_rimo_02",
                               "P_rimo_03"};
        p = layout->findPane(names[i]);
    } else {
        const char* names[] = {"P_rimo_04", "P_rimo_05", NULL, NULL};
        if (names[i])
            p = layout->findPane(names[i]);
    }
    if (p) {
        int indices[] = {i + 14, i + 18};
        RPSysLayout::unbindAnmObjToPane(anm[indices[0]], p, true);
        RPSysLayout::unbindAnmObjToPane(anm[indices[1]], p, true);
        int n = indices[state];
        RPSysLayout::forceBindAnmObjToPane(anm[n], p, true);
        anm[n]->play();
    }
}

void RPSportsLytRimoconEntry::UpdateLamps(int i, int state) {
    int channel =
        EGG::CoreControllerMgr::instance()->getNthController(i)->getChannelID();
    if (channel < 0)
        channel = 0;
    Pane* p = NULL;
    Pane* led[4] = {};
    if (fourPlayers) {
        const char* names[] = {"P_rimocon_00", "P_rimocon_01", "P_rimocon_02",
                               "P_rimocon_03"};
        p = layout->findPane(names[i]);
        const char* lights[4][4] = {
            "P_lamp_00", "P_lamp_01", "P_lamp_02", "P_lamp_03",
            "P_lamp_04", "P_lamp_05", "P_lamp_06", "P_lamp_07",
            "P_lamp_08", "P_lamp_09", "P_lamp_10", "P_lamp_11",
            "P_lamp_12", "P_lamp_13", "P_lamp_14", "P_lamp_15"};
        for (int j = 0; j < 4; j++)
            led[j] = layout->findPane(lights[i][j]);
    } else {
        const char* names[] = {"P_rimocon_04", "P_rimocon_05", NULL, NULL};
        if (names[i])
            p = layout->findPane(names[i]);
        const char* lights[4][4] = {
            "P_lamp_16", "P_lamp_17", "P_lamp_18", "P_lamp_19",
            "P_lamp_20", "P_lamp_21", "P_lamp_22", "P_lamp_23",
            NULL,        NULL,        NULL,        NULL,
            NULL,        NULL,        NULL,        NULL};
        if (lights[i][0])
            for (int j = 0; j < 4; j++)
                led[j] = layout->findPane(lights[i][j]);
    }
    if (p) {
        int indices[] = {i + 24, i + 28};
        RPSysLayout::unbindAnmObjToPane(anm[indices[0]], p, true);
        RPSysLayout::unbindAnmObjToPane(anm[indices[1]], p, true);
        int n = indices[state];
        RPSysLayout::forceBindAnmObjToPane(anm[n], p, true);
        anm[n]->play();
    }
    if (led[0]) {
        int first = 33 + i * 4;
        for (int j = 0; j < 4; j++) {
            RPSysLayout::unbindAnmObjToPane(anm[(int)first + j], led[j], true);
            RPSysLayout::forceBindAnmObjToPane(anm[(int)first + j], led[j],
                                               true);
        }
        if (state == 1)
            anm[first + channel]->play();
        else
            for (int j = 0; j < 4; j++) {
                anm[(int)first + j]->play();
                anm[(int)first + j]->stop();
            }
    }
}
