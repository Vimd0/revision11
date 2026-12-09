#pragma once

namespace RevisionEngine
{

class GuiParticle;

// GUI particle driven by GuiParticle. It holds the position, velocity, tint and fade state.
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

