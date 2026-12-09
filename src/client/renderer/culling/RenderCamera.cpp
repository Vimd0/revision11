#include "client/renderer/culling/RenderCamera.h"

#include "client/Minecraft.h"
#include "world/entity/Entity.h"
#include "world/entity/item/EntityCamera.h"
#include "platform/GL.h"
#include "client/renderer/Tessellator.h"
#include "util/MovingObjectPosition.h"

#include <cmath>

namespace RevisionEngine
{

namespace
{
constexpr float LegU0 = (3.0f * 16.0f) / 256.0f;
constexpr float LegV0 = (15.0f * 16.0f) / 256.0f;
constexpr float LegU1 = (3.0f * 16.0f + 15.99f) / 256.0f;
constexpr float LegV1 = (15.0f * 16.0f + 15.99f) / 256.0f;
constexpr float HeadU = 1.0f / 64.0f;
constexpr float HeadV = 1.0f / 32.0f;
constexpr float HeadX1 = -4.0f / 16.0f;
constexpr float HeadX2 = 4.0f / 16.0f;
constexpr float HeadY1 = -4.0f / 16.0f;
constexpr float HeadY2 = 4.0f / 16.0f;
constexpr float HeadZ1 = -6.0f / 16.0f;
constexpr float HeadZ2 = 4.0f / 16.0f;
constexpr float HeadLift = 11.0f / 16.0f;

// One quad of a camera model, with its corners, texture coordinates and normal.
struct QuadFace
{
    int corners[4];
    float u1, v1, u2, v2;
    float nx, ny, nz;
};

constexpr float HeadCorners[8][3] =
{
    { HeadX1, HeadY1, HeadZ1 },
    { HeadX2, HeadY1, HeadZ1 },
    { HeadX2, HeadY2, HeadZ1 },
    { HeadX1, HeadY2, HeadZ1 },
    { HeadX1, HeadY1, HeadZ2 },
    { HeadX2, HeadY1, HeadZ2 },
    { HeadX2, HeadY2, HeadZ2 },
    { HeadX1, HeadY2, HeadZ2 },
};

constexpr QuadFace HeadFaces[6] =
{
    { { 5, 1, 2, 6 }, 18.0f, 10.0f, 28.0f, 18.0f,  1.0f,  0.0f,  0.0f },
    { { 0, 4, 7, 3 },  0.0f, 10.0f, 10.0f, 18.0f, -1.0f,  0.0f,  0.0f },
    { { 5, 4, 0, 1 }, 10.0f,  0.0f, 18.0f, 10.0f,  0.0f, -1.0f,  0.0f },
    { { 2, 3, 7, 6 }, 18.0f,  0.0f, 26.0f, 10.0f,  0.0f,  1.0f,  0.0f },
    { { 1, 0, 3, 2 }, 10.0f, 10.0f, 18.0f, 18.0f,  0.0f,  0.0f, -1.0f },
    { { 4, 5, 6, 7 }, 28.0f, 10.0f, 36.0f, 18.0f,  0.0f,  0.0f,  1.0f },
};

void addQuad(Tessellator& tessellator,
    float x0, float y0, float z0, float u0, float v0,
    float x1, float y1, float z1, float u1, float v1,
    float x2, float y2, float z2, float u2, float v2,
    float x3, float y3, float z3, float u3, float v3,
    float nx, float ny, float nz)
{
    tessellator.setNormal(nx, ny, nz);
    tessellator.addVertexWithUV(x0, y0, z0, u0, v0);
    tessellator.addVertexWithUV(x1, y1, z1, u1, v1);
    tessellator.addVertexWithUV(x2, y2, z2, u2, v2);
    tessellator.addVertexWithUV(x3, y3, z3, u3, v3);
}

void drawLegs(Tessellator& tessellator, bool textured)
{
    const float u0 = textured ? LegU0 : 0.0f;
    const float v0 = textured ? LegV0 : 0.0f;
    const float u1 = textured ? LegU1 : 0.0f;
    const float v1 = textured ? LegV1 : 0.0f;

    const float x1 = -0.45f;
    const float x2 = 0.45f;
    const float z1 = -0.45f;
    const float z2 = 0.45f;
    const float y1 = -0.5f;
    const float y2 = 0.5f;

    addQuad(tessellator, x1, y2, z1, u0, v0, x1, y1, z1, u0, v1, x2, y1, z2, u1, v1, x2, y2, z2, u1, v0, 0.0f, 0.0f, -1.0f); // face 1
    addQuad(tessellator, x2, y2, z2, u0, v0, x2, y1, z2, u0, v1, x1, y1, z1, u1, v1, x1, y2, z1, u1, v0, 0.0f, 0.0f, 1.0f); // face 2
    addQuad(tessellator, x1, y2, z2, u0, v0, x1, y1, z2, u0, v1, x2, y1, z1, u1, v1, x2, y2, z1, u1, v0, 1.0f, 0.0f, 0.0f); // face 3
    addQuad(tessellator, x2, y2, z1, u0, v0, x2, y1, z1, u0, v1, x1, y1, z2, u1, v1, x1, y2, z2, u1, v0, -1.0f, 0.0f, 0.0f); // face 4
}

void drawHead(Tessellator& tessellator, bool textured)
{
    for (const QuadFace& face : HeadFaces)
    {
        const float* a = HeadCorners[face.corners[0]];
        const float* b = HeadCorners[face.corners[1]];
        const float* c = HeadCorners[face.corners[2]];
        const float* d = HeadCorners[face.corners[3]];

        float ua = 0.0f, va = 0.0f, ub = 0.0f, vb = 0.0f;
        float uc = 0.0f, vc = 0.0f, ud = 0.0f, vd = 0.0f;
        if (textured)
        {
            ua = face.u2 * HeadU; va = face.v1 * HeadV;
            ub = face.u1 * HeadU; vb = face.v1 * HeadV;
            uc = face.u1 * HeadU; vc = face.v2 * HeadV;
            ud = face.u2 * HeadU; vd = face.v2 * HeadV;
        }

        addQuad(tessellator, a[0], a[1], a[2], ua, va, b[0], b[1], b[2], ub, vb, c[0], c[1], c[2], uc, vc, d[0], d[1], d[2], ud, vd, face.nx, face.ny, face.nz);
    }
}
} // namespace

RenderCamera::RenderCamera()
{
    shadowSize = 0.5f;
}

float RenderCamera::getFlashTime(const EntityCamera& camera, float partialTicks)
{
    if (camera.countdown > 7 || camera.countdown < 0)
    {
        return -1.0f;
    }
    return 0.125f * (static_cast<float>(camera.countdown) - partialTicks);
}

void RenderCamera::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    EntityCamera* camera = dynamic_cast<EntityCamera*>(entity);
    if (camera == nullptr)
    {
        return;
    }

    const float yaw = entity->prevRotationYaw + (entity->rotationYaw - entity->prevRotationYaw) * f1;
    const float pitch = entity->prevRotationPitch + (entity->rotationPitch - entity->prevRotationPitch) * f1;
    const float brightness = entity->getEntityBrightness(f1);

    client::Minecraft* mc = client::Minecraft::theMinecraft;
    Entity* lookedAt = (mc != nullptr && mc->objectMouseOver != nullptr) ? mc->objectMouseOver->entityHit : nullptr;

    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glEnable(32826);

    Tessellator& tessellator = Tessellator::instance;

    // Legs: Crossed quads from the item atlas
    loadTexture("/gui/items.png");
    glColor4f(brightness, brightness, brightness, 1.0f);
    tessellator.startDrawingQuads();
    drawLegs(tessellator, true);
    tessellator.draw();

    // Head: Lifted 11 pixels, half of the pitch, then the yaw
    const auto applyHeadTransform = [yaw, pitch]()
    {
        glTranslatef(0.0f, HeadLift, 0.0f);
        glRotatef(-yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(180.0f + 0.5f * pitch, 1.0f, 0.0f, 0.0f);
    };

    loadTexture("/item/camera.png");
    glPushMatrix();
    applyHeadTransform();
    tessellator.startDrawingQuads();
    drawHead(tessellator, true);
    tessellator.draw();
    glPopMatrix();

    const float flash = getFlashTime(*camera, f1);
    if (flash >= 0.0f)
    {
        glPushMatrix();
        applyHeadTransform();
        glDisable(3553);
        glEnable(3042);
        glBlendFunc(770, 1);
        glColor4f(1.0f, 1.0f, 1.0f, std::sin(3.14159265f * flash));
        tessellator.startDrawingQuads();
        addQuad(tessellator, -0.35f, -0.35f, HeadZ1 - 0.01f, 0.0f, 0.0f, 0.35f, -0.35f, HeadZ1 - 0.01f, 0.0f, 0.0f, 0.35f, 0.35f, HeadZ1 - 0.01f, 0.0f, 0.0f, -0.35f, 0.35f, HeadZ1 - 0.01f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f);
        tessellator.draw();
        glDisable(3042);
        glEnable(3553);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    if (entity == lookedAt)
    {
        glDisable(3553);
        glEnable(3042);
        glBlendFunc(770, 771);
        glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
        glPushMatrix();
        applyHeadTransform();
        tessellator.startDrawingQuads();
        drawHead(tessellator, false);
        tessellator.draw();
        glPopMatrix();
        glDisable(3042);
        glEnable(3553);
    }

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(32826);
    glPopMatrix();
}

} // namespace RevisionEngine
