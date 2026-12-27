#ifndef RP_GOL_TREE_WATER_H
#define RP_GOL_TREE_WATER_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>

class RPGolTreeWater : public RPGolModel {
public:
    RPGolTreeWater();
    virtual ~RPGolTreeWater();
    void Init(void* a, void* b, int type);
    void Draw();
};

#endif
