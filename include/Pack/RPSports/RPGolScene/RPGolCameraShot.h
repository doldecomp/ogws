#ifndef RP_GOL_CAMERA_SHOT_H
#define RP_GOL_CAMERA_SHOT_H
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

class RPGolCameraShot : public RPGolCameraBase {
    friend class RPGolCameraManager;

public:
    RPGolCameraShot();
    virtual ~RPGolCameraShot();
    virtual void VF_0x14();
    virtual void VF_0x18(const RPGolCameraBase& other);
    virtual void Update();
    void ToggleZoom();
    bool IsAlternate() const;
    const Vec* GetPosition() const {
        return reinterpret_cast<const Vec*>(mpPosition);
    }

private:
    void UpdateShot(bool initial) DECOMP_DONT_INLINE;
    void UpdateAlternate() DECOMP_DONT_INLINE;
    nw4r::math::VEC2 mDirection;
    f32 mWeight;
    bool mFlag;
    bool mAlternate;
};
#endif
