#pragma once

namespace RevisionEngine
{

class GuiParticle;

// particle used by GuiParticle (not an Entity subclass). Holds position,
// velocity, tint, and alpha; GuiParticle drives update/preUpdate.
class Particle
{
public:
    double posX;
    double posY;
    double prevPosX;
    double prevPosY;
    double velocityX;
    double velocityY;
    double accelScale;
    bool isDead;
    int timeTick;
    int timeLimit;
    double tintRed;
    double tintGreen;
    double tintBlue;
    double tintAlpha;
    double prevTintRed;
    double prevTintGreen;
    double prevTintBlue;
    double prevTintAlpha;

    Particle() = default;
    virtual ~Particle() = default;

    virtual void update(GuiParticle* guiparticle);
    virtual void preUpdate();
    virtual void setDead();
};

} // namespace RevisionEngine

