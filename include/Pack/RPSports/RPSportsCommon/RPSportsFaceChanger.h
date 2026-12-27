#ifndef RP_SPORTS_FACE_CHANGER_H
#define RP_SPORTS_FACE_CHANGER_H
#include <Pack/types_pack.h>
#include <RVLFaceLib.h>

class RPGrpModel;

class RPSportsFaceChanger {
public:
    RPSportsFaceChanger();
    void SetModel(RPGrpModel* model);
    void SetExpression(RFLExpression expression);
    void Calc();
    void SetBlinkRate(f32 rate);

private:
    enum Phase { Wait, Blink };
    RPGrpModel* mpModel;
    RFLExpression mExpression;
    Phase mPhase;
    f32 mTimer;
    f32 mBlinkRate;
};

#endif
