#ifndef RP_BOX_BOXER_MATRIX_H
#define RP_BOX_BOXER_MATRIX_H
#include <nw4r/math.h>

class RPBoxBoxer;

class RPBoxBoxerMatrix {
    nw4r::math::MTX34 mMatrix;

public:
    RPBoxBoxerMatrix();
    virtual ~RPBoxBoxerMatrix() {}
    void Reset();
    void Update(RPBoxBoxer* boxer);
};

#endif
