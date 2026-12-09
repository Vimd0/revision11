#pragma once

#include <vector>

namespace RevisionEngine::client
{
    class Minecraft;
}

namespace RevisionEngine
{

class Particle;

// Holds and renders GUI particle effects.
class GuiParticle
{
public:
    GuiParticle(client::Minecraft* minecraft);
    ~GuiParticle();

    void updateParticles();
    void renderParticles(float partialTicks);
    void addEffect(Particle* particle);

private:
    static const int MAX_PARTICLES = 1000;

    client::Minecraft* mc;
    Particle* particles[MAX_PARTICLES];
    int nextSlot;
};

} // namespace RevisionEngine

