#include <RVLFaceLib/RVLFaceLibInternal.h>

#include <revolution/WPAD.h>

#define MAGIC_CONTROLLER_DATA FOURCC('R', 'N', 'C', 'D')
#define DB_REMOTE_MEM_ADDR 0
#define READ_RETRY_MAX 3

static void readcallback_(s32 chan, s32 result);

static void clearDatabase_(RFLiCtrlBuf* buf) {
    int i;

    buf->identifier = MAGIC_CONTROLLER_DATA;
    buf->secretFlag = 0;
    buf->deleted = 0;
    buf->checksum = 0;

    for (i = 0; i < RFL_CONTROLLERDB_SIZE; i++) {
        memset(&buf->data[i], 0, sizeof(RFLiCharData));
    }
}

void RFLiInitCtrlBuf(MEMiHeapHead* heap) {
    RFLiCtrlBufManager* mgr;
    void* buffer;
    int i;

    mgr = RFLiGetCtrlBufManager();

    for (i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        mgr->buffer[i] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
        clearDatabase_(mgr->buffer[i]);
        mgr->loaded[i] = FALSE;
    }

    mgr->replaceBuf[0] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
    clearDatabase_(mgr->replaceBuf[0]);

    mgr->replaceBuf[1] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
    clearDatabase_(mgr->replaceBuf[1]);

    mgr->readBuffer = NULL;
    mgr->writeBuffer = NULL;
    mgr->writeChan = -1;
    mgr->read = TRUE;
    mgr->verifyBuffer = NULL;

    buffer = MEMAllocFromExpHeapEx(
        heap, RFLGetMiddleDBBufferSize(RFL_CONTROLLERDB_SIZE), 32);

    RFLInitMiddleDB(&mgr->hiddenMDB, RFLMiddleDBType_HiddenRandom, buffer,
                    RFL_CONTROLLERDB_SIZE);
}

BOOL RFLiCheckCtrlBufferCore(const RFLiCtrlBuf* buf, u8 index,
                             RFLiHiddenType type) {
    u16 mask;

    mask = 1 << index;

    if (type == RFLiHiddenType_No) {
        if (buf->secretFlag & mask) {
            return FALSE;
        }
    } else if (type == RFLiHiddenType_Yes) {
        if (!(buf->secretFlag & mask)) {
            return FALSE;
        }
    }

    return RFLiIsValidID(&buf->data[index].createID);
}

static void validBufferFound_(RFLiCtrlBuf* buf, s32 chan) {
    RFLiCtrlBufManager* mgr;
    RFLiCharInfo info;
    int i;

    mgr = RFLiGetCtrlBufManager();
    memcpy(mgr->buffer[chan], buf, sizeof(RFLiCtrlBuf));

    for (i = 0; i < RFL_CONTROLLERDB_SIZE; i++) {
        if (RFLiIsValidID(&mgr->buffer[chan]->data[i].createID)) {
            RFLiConvertRaw2Info(&mgr->buffer[chan]->data[i], &info);

#if defined(VERSION_RSPE01_00)
            if (!RFLiCheckValidInfo(&info)) {
#elif defined(VERSION_RSPE01_01)
            if (!RFLiCheckValidInfo(&info) || !RFLiIsValidOnNAND(&info)) {
#endif
                memset(&mgr->buffer[chan]->data[i], 0, sizeof(RFLiCharData));
            }
        }
    }

    mgr->loaded[chan] = TRUE;

    RFLiFree(mgr->tempBuffer);
    mgr->tempBuffer = NULL;

    if (RFLiGetIsolation()) {
        RFLiEndWorking(RFLErrcode_Success);
    } else {
        RFLiWriteCtrlToHiddenDB(mgr->buffer[chan],
                                RFLiGetCtrlBufManager()->readIsChMode);
    }
}

static BOOL checkCRC_(const RFLiCtrlBuf* buf) {
    if (buf->identifier == MAGIC_CONTROLLER_DATA) {
        return RFLiCalculateCRC(buf, sizeof(RFLiCtrlBuf)) == 0;
    }

    return FALSE;
}

static BOOL errorAndReRead_(s32 chan) {
    RFLiCtrlBufManager* mgr;
    BOOL retried;
    s32 reason;

    mgr = RFLiGetCtrlBufManager();
    retried = FALSE;

    if (++mgr->retry < READ_RETRY_MAX) {
        reason =
            WPADReadFaceData(chan, mgr->tempBuffer,
                             sizeof(RFLiCtrlBuf) * RFLi_CTRL_REPLACE_BUF_NUM,
                             DB_REMOTE_MEM_ADDR, readcallback_);
        if (reason != WPAD_ERR_OK) {
            RFLiEndWorkingReason(RFLErrcode_Controllerfail, reason);
        }

        retried = TRUE;
    }

    return retried;
}

static void clearDeleted_(RFLiCtrlBuf* buf) {
    int i;
    u16 mask;

    for (i = 0; i < RFL_CONTROLLERDB_SIZE; i++) {
        mask = 1 << i;
        if (buf->deleted & mask) {
            memset(&buf->data[i], 0, sizeof(RFLiCharData));
        }
    }
}

static void readcallback_(s32 chan, s32 result) {
    RFLiCtrlBufManager* mgr;
    RFLiCtrlBuf* buf;
    RFLiCtrlBuf* validBuf;

    mgr = RFLiGetCtrlBufManager();

    switch (result) {
    case WPAD_ERR_OK:
        validBuf = NULL;
        buf = mgr->tempBuffer;

        // First block
        if (checkCRC_(buf)) {
            clearDeleted_(buf);
            memcpy(mgr->replaceBuf[0], buf, sizeof(RFLiCtrlBuf));

            if (validBuf == NULL) {
                validBuf = buf;
            }
        }

        buf++;

        // Second block
        if (checkCRC_(buf)) {
            clearDeleted_(buf);
            memcpy(mgr->replaceBuf[1], buf, sizeof(RFLiCtrlBuf));

            if (validBuf == NULL) {
                validBuf = buf;
            }
        }

        if (validBuf != NULL) {
            validBufferFound_(validBuf, chan);
        } else if (!errorAndReRead_(chan)) {
            RFLiFree(mgr->tempBuffer);
            mgr->tempBuffer = NULL;

            RFLiEndWorking(RFLErrcode_Loadfail);
            mgr->loaded[chan] = FALSE;
        }
        break;
    case WPAD_ERR_TRANSFER:
        if (!errorAndReRead_(chan)) {
            RFLiFree(mgr->tempBuffer);
            mgr->tempBuffer = NULL;

            RFLiEndWorkingReason(RFLErrcode_Controllerfail, WPAD_ERR_TRANSFER);
            mgr->loaded[chan] = FALSE;
        }
        break;
    default:
        RFLiFree(mgr->tempBuffer);
        mgr->tempBuffer = NULL;
        RFLiEndWorkingReason(RFLErrcode_Controllerfail, WPAD_ERR_NO_CONTROLLER);
        break;
    }
}

static void readbuffer_(s32 chan, RFLiCtrlBuf* dst, BOOL ch) {
    RFLiCtrlBufManager* mgr;
    RFLiCtrlBuf* buf;
    s32 reason;
    s32 type;

    mgr = RFLiGetCtrlBufManager();

    reason = WPADProbe(chan, &type);
    if (reason != WPAD_ERR_OK) {
        RFLiEndWorkingReason(RFLErrcode_Controllerfail, reason);
        return;
    }

    buf = RFLiAlloc32(sizeof(RFLiCtrlBuf) * RFLi_CTRL_REPLACE_BUF_NUM);
    mgr->tempBuffer = buf;
    mgr->readBuffer = dst;
    mgr->readIsChMode = ch;
    mgr->retry = FALSE;

    reason = WPADReadFaceData(chan, buf,
                              sizeof(RFLiCtrlBuf) * RFLi_CTRL_REPLACE_BUF_NUM,
                              DB_REMOTE_MEM_ADDR, readcallback_);
    if (reason != WPAD_ERR_OK) {
        RFLiFree(mgr->tempBuffer);
        mgr->tempBuffer = NULL;
        RFLiEndWorkingReason(RFLErrcode_Controllerfail, reason);
    }
}

RFLErrcode RFLiLoadControllerAsync(s32 chan, BOOL ch) {
    RFLiCtrlBufManager* mgr;

    if (chan < WPAD_CHAN0 || chan >= WPAD_MAX_CONTROLLERS) {
        return RFLErrcode_WrongParam;
    }

    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    if (RFLiIsWorking()) {
        return RFLErrcode_NotAvailable;
    }

    mgr = RFLiGetCtrlBufManager();
    if (mgr == NULL) {
        return RFLErrcode_NotAvailable;
    }

    RFLiStartWorking();
    memset(mgr->buffer[chan], 0, sizeof(RFLiCtrlBuf));
    memset(mgr->replaceBuf[0], 0, sizeof(RFLiCtrlBuf));
    memset(mgr->replaceBuf[1], 0, sizeof(RFLiCtrlBuf));
    readbuffer_(chan, mgr->buffer[chan], ch);
    return RFLGetAsyncStatus();
}

RFLErrcode RFLLoadControllerAsync(s32 chan) {
    return RFLiLoadControllerAsync(chan, FALSE);
}

BOOL RFLiGetControllerData(RFLiCharInfo* info, s32 chan, u16 index,
                           BOOL allowHidden) {
    RFLiCtrlBufManager* mgr;
    RFLiCtrlBuf* buf;
    u16 mask;

    if (chan < WPAD_CHAN0 || chan >= WPAD_MAX_CONTROLLERS) {
        return FALSE;
    }

    if (index >= RFL_CONTROLLERDB_SIZE) {
        return FALSE;
    }

    mgr = RFLiGetCtrlBufManager();
    if (mgr == NULL) {
        return FALSE;
    }

    if (!mgr->loaded[chan]) {
        return FALSE;
    }

    buf = mgr->buffer[chan];
    mask = 1 << index;

    if (!RFLiIsValidID(&buf->data[index].createID)) {
        return FALSE;
    }

    if (!allowHidden && (buf->secretFlag & mask)) {
        return FALSE;
    }

    RFLiConvertRaw2Info(&buf->data[index], info);
    return TRUE;
}

BOOL RFLIsAvailableControllerData(s32 chan, u8 index) {
    RFLiCtrlBufManager* mgr;
    RFLiCtrlBuf* buf;
    u16 mask;

    if (chan < WPAD_CHAN0 || chan >= WPAD_MAX_CONTROLLERS) {
        // @bug Will be interpreted as TRUE
        return RFLErrcode_WrongParam;
    }

    if (index >= RFL_CONTROLLERDB_SIZE) {
        // @bug Will be interpreted as TRUE
        return RFLErrcode_WrongParam;
    }

    if (!RFLAvailable()) {
        return FALSE;
    }

    mgr = RFLiGetCtrlBufManager();
    if (mgr == NULL) {
        return FALSE;
    }

    if (!mgr->loaded[chan]) {
        return FALSE;
    }

    buf = mgr->buffer[chan];
    mask = 1 << index;

    if (buf->secretFlag & mask) {
        return FALSE;
    }

    return RFLiIsValidID(&buf->data[index].createID);
}
