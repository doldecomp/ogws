#ifndef RP_SPORTS_PT_MENU_BG_MODEL_H
#define RP_SPORTS_PT_MENU_BG_MODEL_H
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Provisional declaration until RPUtlModelObjBase is available.
class RPUtlModelObjBase : public RP_DEBUG_STUB_1,
                          public IRPSysHostIOSocket,
                          public IRPGrpDrawObject {
protected:
    RPUtlModelObjBase();
    virtual ~RPUtlModelObjBase() {}
    virtual const EGG::Vector3f& GetPosition() const;
    virtual void SetPosition(const EGG::Vector3f&);
    virtual const EGG::Vector3f& GetVector1C() const;
    virtual void SetVector1C(const EGG::Vector3f&);
    virtual const EGG::Vector3f& GetVector28() const;
    virtual void SetVector28(const EGG::Vector3f&);
    virtual const EGG::Vector3f& GetVector34() const;
    virtual void SetVector34(const EGG::Vector3f&);
    virtual const EGG::Vector3f& GetVector40() const;
    virtual void SetVector40(const EGG::Vector3f&);
    virtual const EGG::Vector3f& GetVector4C() const;
    virtual void SetVector4C(const EGG::Vector3f&);
    virtual f32 GetScale() const;
    virtual void SetScale(f32);
    virtual int GetFlags() const;
    virtual void SetFlags(int);
    virtual void vf_54();

    EGG::Vector3f mPosition; // at 0x10
    u8 unk1C[0x5C - 0x1C];
    int mFlags;
};

class RPSportsPTMenuBgModel : public RPUtlModelObjBase {
public:
    static RPSportsPTMenuBgModel* Create(u8 view, u8 scene, bool showTV);
    static void Destroy();
    static RPSportsPTMenuBgModel* GetInstance() { return spInstance; }
    void LoadResource();
    void Reset(int index);
    void Calculate();

private:
    RPSportsPTMenuBgModel(u8 view, u8 scene, bool showTV) DECOMP_DONT_INLINE;
    virtual ~RPSportsPTMenuBgModel();
    void CalculateTV() DECOMP_DONT_INLINE;

    static RPSportsPTMenuBgModel* spInstance;
    u8 mView; // at 0x60
    u8 mScene;
    bool mShowTV;
    int mIndex;
    f32 mInitialFrame;
    f32 mRate;
    RPGrpModel* mpBackground;
    RPGrpModel* mpTV;
    RPGrpCamera* mpCamera;
};

#endif
