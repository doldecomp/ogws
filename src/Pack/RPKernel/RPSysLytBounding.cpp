
#include <Pack/RPKernel.h>

#include <egg/math.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

/**
 * @brief Tests whether the specified point falls within this bounding pane
 *
 * @param drawInfo Pane draw info
 * @param point Point to test
 */
bool RPSysLytBounding::isInsideBounding(const nw4r::lyt::DrawInfo& drawInfo,
                                        const EGG::Vector2f& point) {
    bool ret = false;

    EGG::Vector3f bx(mGlbMtx._00, mGlbMtx._10, mGlbMtx._20);
    EGG::Vector3f by(mGlbMtx._01, mGlbMtx._11, mGlbMtx._21);
    EGG::Vector3f bw(mGlbMtx._03, mGlbMtx._13, mGlbMtx._23);

    f32 sx = bx.length();
    f32 sy = by.length();

    if (sx < EGG::Mathf::epsilon() || sy < EGG::Mathf::epsilon()) {
        ret = false;
    } else {
        nw4r::ut::Rect screenRect;
        nw4r::ut::Rect layoutRect = GetPaneRect(drawInfo);
        bool inside = false;

        screenRect.left = layoutRect.left * sx;
        screenRect.right = layoutRect.right * sx;
        screenRect.top = layoutRect.top * sy;
        screenRect.bottom = layoutRect.bottom * sy;

        EGG::Vector3f delta;
        delta.x = point.x - bw.x;
        delta.y = point.y - bw.y;
        delta.z = 0.0f;

        f32 dx = nw4r::math::VEC3Dot(&delta, &bx);
        f32 dy = nw4r::math::VEC3Dot(&delta, &by);

        EGG::Vector3f screenPos;
        screenPos.x = dx / sx;
        screenPos.y = dy / sy;
        screenPos.z = 0.0f;

        if (screenRect.left <= screenPos.x &&   //
            screenPos.x <= screenRect.right &&  //
            screenRect.bottom <= screenPos.y && //
            screenPos.y <= screenRect.top) {

            inside = true;
        }

        if (inside) {
            ret = true;
        }
    }

    return ret;
}
