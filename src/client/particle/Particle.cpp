#include "client/particle/Particle.h"

namespace RevisionEngine
{

void Particle::update(GuiParticle* guiparticle)
{
    posX += velocityX;
    posY += velocityY;
    velocityX *= accelScale;
    velocityY *= accelScale;
    velocityY += 0.10000000000000001;
    if (++timeTick > timeLimit)
    {
        setDead();
    }
    tintAlpha = 2.0 - (static_cast<double>(timeTick) / static_cast<double>(timeLimit)) * 2.0;
    if (tintAlpha > 1.0)
    {
        tintAlpha = 1.0;
    }
    tintAlpha = tintAlpha * tintAlpha;
    tintAlpha *= 0.5;
    (void)guiparticle;
}

void Particle::preUpdate()
{
    prevTintRed = tintRed;
    prevTintGreen = tintGreen;
    prevTintBlue = tintBlue;
    prevTintAlpha = tintAlpha;
    prevPosX = posX;
    prevPosY = posY;
}

void Particle::setDead()
{
    isDead = true;
}

} // namespace RevisionEngine
