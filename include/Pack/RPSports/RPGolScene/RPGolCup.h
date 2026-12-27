#ifndef RP_GOL_CUP_H
#define RP_GOL_CUP_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>

class RPGolCup : public RPGolModel {
public:
    virtual ~RPGolCup();
    void Init();
    void Draw();
    void SetPosition(const Vec& position);
    void UpdatePosition();
    static f32 GetDisplayRadius();
    static f32 GetRadius();

private:
    RPGolModel mSide;
    bool mPlaced;
};

#endif
