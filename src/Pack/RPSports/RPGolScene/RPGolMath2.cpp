#include <Pack/types_pack.h>
#include <nw4r/math.h>

namespace RPGolMath2 {
using namespace nw4r::math;

VEC3 Zero(0, 0, 0);
VEC3 UnitX(1, 0, 0);
VEC3 UnitY(0, 1, 0);
VEC3 UnitZ(0, 0, 1);
VEC3 One(1, 1, 1);
VEC2 Zero2(0, 0);
VEC3 Axes[] = {UnitX, UnitY, UnitZ};
MTX34 Identity(1, 0, 0, 0,
               0, 1, 0, 0,
               0, 0, 1, 0);
}
