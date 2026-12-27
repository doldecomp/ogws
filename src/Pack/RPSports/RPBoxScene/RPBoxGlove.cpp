#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPosture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

using nw4r::math::MTX34;
using nw4r::math::VEC3;
extern "C" {
extern u16 lbl_804A97A8[28];
extern int lbl_804BF970;
extern const int lbl_80390128[];
void fn_802E2A84(int, MTX34*, const MTX34*, bool);
f32 fn_802D97B0(const BoxDirectorPlayer*);
void DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(
    RPGrpShadowTexture*, const MTX34&, const GXColor&);
}

void RPBoxGlove::ReferViewMtx(RPGrpModel*) {}
RPBoxGlove::~RPBoxGlove() {}
void RPBoxGlove::Reset() {}

// Provisional view of the Sports replay fields shared by body and glove records.
struct BoxRecord {
    u16 flags;
    f32 frame;
    u8 pad8[0x38];
    u16 index;
    static BoxRecord* Get(RPGrpModel* model) {
        return reinterpret_cast<BoxRecord*>(model->GetRecord());
    }
    void Record(u16 i) {
        flags |= 1;
        index = i;
    }
    void Playback(f32 time) {
        flags |= 2;
        frame = time;
    }
};

void RPBoxGlove::Playback(f32 frame) {
    BoxRecord::Get(models[1])->Playback(frame);
    switch (type) {
    case 0:
    case 1:
        BoxRecord::Get(models[2])->Playback(frame);
        BoxRecord::Get(models[3])->Playback(frame);
        break;
    case 2:
        break;
    }
    RPSysKokeshiManager::ChangeExpression(models[0], (RFLExpression)expressions[(int)frame]);
}

void RPBoxGlove::Record(u16 frame) {
    BoxRecord::Get(models[1])->Record(frame);
    switch (type) {
    case 0:
    case 1:
        BoxRecord::Get(models[2])->Record(frame);
        BoxRecord::Get(models[3])->Record(frame);
        break;
    case 2:
        break;
    }
    expressions[frame] = RPSysKokeshiManager::GetExpression(models[0]);
}

void RPBoxGlove::DrawShadow() {
    BoxDirectorPlayer* owner = player;
    RPBoxPosture* pose = owner->posture;
    MTX34 transform;
    PSMTXScale(transform, 50.0f, 1.0f, 50.0f);
    PSMTXTransApply(transform, transform, pose->mWorld._03, 0.05f + fn_802D97B0(player),
                    pose->mWorld._23);
    DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(shadow, transform, color);
}

void RPBoxGlove::GetHeadAnchor(MTX34& out) const {
    fn_802E2A84(1, &out, models[1]->GetWorldMtx(lbl_804A97A8[9] + 1), true);
    f32 distance = 2.5f;
    VEC3 up;
    up.x = out._01;
    up.y = out._11;
    up.z = out._21;
    out._03 += up.x * distance;
    out._13 += up.y * distance;
    out._23 += up.z * distance;
}

void RPBoxGlove::GetHeadMatrix(MTX34& out) const {
    PSMTXCopy(*models[1]->GetWorldMtx(lbl_804A97A8[9] + 1), out);
}

void RPBoxGlove::EditJointLocalMtx(RPGrpModel* model, u16 id, MTX34* matrix, VEC3*) {
    if (model != models[1])
        return;
    switch (lbl_804BF970) {
    case 0:
        if (id == lbl_804A97A8[0]) {
            if (flags & 2)
                PSMTXConcat(player->posture->mTarget, *matrix, *matrix);
            PSMTXCopy(*matrix, base);
            base._13 -= player->posture->GetHeight();
        } else if (id == lbl_804A97A8[1] && (flags & 1)) {
            MTX34 local = player->body->local;
            local._02 = RPUtlDohMath::AXIS_ZP.x;
            local._12 = RPUtlDohMath::AXIS_ZP.y;
            local._22 = RPUtlDohMath::AXIS_ZP.z;
            RPUtlDohMath::MTX34Normalize(&local, &local, RPUtlDohMath::AxisOrder_YZ);
            fn_802E2A84(lbl_80390128[1], &local, &local, false);
            PSMTXConcat(local, *matrix, *matrix);
            *matrix = local;
        }
        break;
    }
}

void RPBoxGlove::EditJointWorldMtx(RPGrpModel* model, u16 id, MTX34* matrix) {
    if (model != models[1])
        return;
    switch (lbl_804BF970) {
    case 0:
        if (id == lbl_804A97A8[0]) {
            if (flags & 1)
                PSMTXCopy(player->posture->mWorld, *matrix);
            model->SetCallbackJointIndex(lbl_804A97A8[1]);
        }
        break;
    case 1:
        if (id == lbl_804A97A8[0]) {
            if (flags & 2)
                fn_802E2A84(0, matrix, &player->posture->mWorld, false);
            model->SetCallbackJointIndex(lbl_804A97A8[9]);
        } else if (id == lbl_804A97A8[9]) {
            fn_802E2A84(lbl_80390128[1], matrix, &player->head->matrix, false);
        }
        break;
    }
}

extern "C" {
void fn_802E37D8(RPBoxGlove*, RPGrpModel*);
f32 GetHandWeight__10BoxAction2CFv(const BoxDirectorAction*);
}

void RPBoxGlove::EditWorldMtx(RPGrpModel* model) {
    if (lbl_804BF970 == 0)
        return;
    if (model == models[1]) {
        fn_802E37D8(this, model);
    } else if (model == models[2] || model == models[3]) {
        bool left = model == models[2];
        switch (type) {
        case 0: {
            MTX34* source = model->ReferWorldMtx(lbl_804A97A8[left ? 17 : 19]);
            VEC3 up;
            up.x = source->_01;
            up.y = source->_11;
            up.z = source->_21;
            MTX34* dest = model->ReferWorldMtx(lbl_804A97A8[left ? 18 : 20]);
            VEC3 axis = player->actions[!left]->handAxis;
            axis.x *= -1.0f;
            axis.y *= -1.0f;
            axis.z *= -1.0f;
            dest->_00 = axis.x;
            dest->_10 = axis.y;
            dest->_20 = axis.z;
            dest->_01 = up.x;
            dest->_11 = up.y;
            dest->_21 = up.z;
            RPUtlDohMath::MTX34Normalize(dest, dest, RPUtlDohMath::AxisOrder_XY);
            break;
        }
        case 1: {
            MTX34 rotation;
            f32 weight = GetHandWeight__10BoxAction2CFv(player->actions[!left]);
            PSMTXRotRad(rotation, 'z', 3.1415927f * (0.2128f * weight));
            MTX34* dest = model->ReferWorldMtx(lbl_804A97A8[left ? 22 : 24]);
            PSMTXConcat(*dest, rotation, *dest);
            break;
        }
        }
    }
}

void RPBoxGlove::GetGloveMatrix(int side, MTX34& out) const {
    if (type == 0) {
        fn_802E2A84(side == 0 ? 6 : 7, &out,
            models[side + 2]->GetScnObj()->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL), true);
        const MTX34* src = models[side + 2]->GetWorldMtx(lbl_804A97A8[side == 0 ? 17 : 19]);
        VEC3 position;
        position.x = src->_03;
        position.y = src->_13;
        position.z = src->_23;
        out._03 = position.x;
        out._13 = position.y;
        out._23 = position.z;
    } else if (type == 1) {
        PSMTXCopy(*models[side + 2]->GetWorldMtx(lbl_804A97A8[side == 0 ? 21 : 23]), out);
    }
}

static inline void ReadAxis(VEC3* out, const MTX34* src, int index) {
    if (out) {
        out->x = src->m[0][index];
        out->y = src->m[1][index];
        out->z = src->m[2][index];
    }
}

static inline void WriteAxis(MTX34* out, const VEC3* axis, int index) {
    if (axis) {
        out->m[0][index] = axis->x;
        out->m[1][index] = axis->y;
        out->m[2][index] = axis->z;
    }
}

void RPBoxGlove::GetBodyMatrix(MTX34& out) const {
    PSMTXCopy(*models[1]->GetWorldMtx(lbl_804A97A8[2]), out);
    const MTX34* root = models[1]->GetWorldMtx(lbl_804A97A8[0]);
    VEC3 x, z;
    ReadAxis(&x, root, 0);
    ReadAxis(&z, root, 2);
    z *= -1.0f;
    WriteAxis(&out, &z, 1);
    WriteAxis(&out, &x, 2);
    RPUtlDohMath::MTX34Normalize(&out, &out, RPUtlDohMath::AxisOrder_XY);
}
