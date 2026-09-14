#pragma once

#include "platform/GLTypes.h"
#include "util/MouseFilter.h"
#include "util/Random.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class Entity;
class EntityPlayer;
class ItemRenderer;

class EntityRenderer
{
public:
    EntityRenderer(client::Minecraft* minecraft);

    static bool anaglyphEnable;
    static int anaglyphField;

    void updateRenderer();
    void getMouseOver(float f);
    void disableLightmap(double d);
    void enableLightmap(double d);
    void updateCameraAndRender(float f);
    void renderWorld(float f, long long l);
    void setupOverlayRendering();

    ItemRenderer* itemRenderer;
    int emptyTexture;
    int debugViewDirection;
    float torchFlickerX;
    float torchFlickerDX;
    float torchFlickerY;
    float torchFlickerDY;
    int unusedVolatile0;
    int unusedVolatile1;
    platform::GLFloatBuffer fogColorBuffer;
    float fogColorRed;
    float fogColorGreen;
    float fogColorBlue;

protected:
    void renderRainSnow(float f);

private:
    void updateFovModifierHand();
    float getFOVModifier(float f, bool flag);
    void hurtCameraEffect(float f);
    void setupViewBobbing(float f);
    void orientCamera(float f);
    void setupCameraTransform(float f, int i);
    void renderHand(float f, int i);
    void updateTorchFlicker();
    void updateLightmap();
    void addRainParticles();
    void updateFogColor(float f);
    void setupFog(int i, float f);
    const platform::GLFloatBuffer& setFogColorBuffer(float f, float f1, float f2, float f3);

    client::Minecraft* mc;
    float farPlaneDistance;
    int rendererUpdateCount;
    Entity* pointedEntity;
    util::MouseFilter mouseFilterXAxis;
    util::MouseFilter mouseFilterYAxis;
    util::MouseFilter mouseFilterDummy1;
    util::MouseFilter mouseFilterDummy2;
    util::MouseFilter mouseFilterDummy3;
    util::MouseFilter mouseFilterDummy4;
    float thirdPersonDistance;
    float thirdPersonDistanceTemp;
    float debugCamYaw;
    float prevDebugCamYaw;
    float debugCamPitch;
    float prevDebugCamPitch;
    float smoothCamYaw;
    float smoothCamPitch;
    float smoothCamFilterX;
    float smoothCamFilterY;
    float smoothCamPartialTicks;
    float debugCamFOV;
    float prevDebugCamFOV;
    float camRoll;
    float prevCamRoll;
    int lightmapColors[256];
    float fovModifierHand;
    float fovModifierHandPrev;
    float fovMultiplierTemp;
    bool cloudFog;
    double cameraZoom;
    double cameraYaw;
    double cameraPitch;
    long long prevFrameTime;
    long long renderEndNanoTime;
    bool lightmapUpdateNeeded;
    util::Random random;
    int rainSoundCounter;
    // C++ stand-in for Java's `rainXCoords/rainYCoords = null` lazy init:
    // false until renderRainSnow fills the coordinate tables once.
    bool rainCoordsInitialized;
    float rainXCoords[1024];
    float rainYCoords[1024];
    float fogColor2;
    float fogColor1;
};

} // namespace RevisionEngine

