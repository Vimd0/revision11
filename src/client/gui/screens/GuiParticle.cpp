#include "client/gui/screens/GuiParticle.h"
#include "client/particle/Particle.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiParticle::GuiParticle(client::Minecraft* minecraft) : mc(minecraft), nextSlot(0)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i] = nullptr;
    }
}

GuiParticle::~GuiParticle()
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        delete particles[i];
        particles[i] = nullptr;
    }
}

void GuiParticle::updateParticles()
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        Particle* p = particles[i];
        if (p == nullptr)
        {
            continue;
        }
        p->preUpdate();
        p->update(this);
        if (p->isDead)
        {
            delete p;
            particles[i] = nullptr;
        }
    }
}

void GuiParticle::renderParticles(float partialTicks)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        Particle* p = particles[i];
        if (p == nullptr || p->isDead)
        {
            continue;
        }
        float alpha = static_cast<float>(
            p->prevTintAlpha + (p->tintAlpha - p->prevTintAlpha) * partialTicks);
        if (alpha <= 0.0f)
        {
            continue;
        }
        }
}

void GuiParticle::addEffect(Particle* particle)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (particles[i] == nullptr)
        {
            particles[i] = particle;
            return;
        }
    }
}

} // namespace RevisionEngine
