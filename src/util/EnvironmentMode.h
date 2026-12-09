#pragma once

#include "client/Minecraft.h"
#include "client/GameSettings.h"

namespace RevisionEngine::util::EnvironmentMode
{

inline int current()
{
    const client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->gameSettings == nullptr)
    {
        return 0;
    }
    return mc->gameSettings->renderPipeline;
}

inline bool isJava()
{
    return current() == 0;
}

inline bool isBeta()
{
    return current() == 1;
}

inline bool isPocket()
{
    return current() == 2;
}

inline bool usesLegacyLighting()
{
    return current() != 0;
}

inline bool isBeta(const GameSettings* settings)
{
    return settings != nullptr && settings->renderPipeline == 1;
}

inline bool isPocket(const GameSettings* settings)
{
    return settings != nullptr && settings->renderPipeline == 2;
}

inline bool usesLegacyLighting(const GameSettings* settings)
{
    return settings != nullptr && settings->renderPipeline != 0;
}

inline int terrainStyle()
{
    const client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->gameSettings == nullptr)
    {
        return 0;
    }
    return mc->gameSettings->terrainStyle;
}

inline bool isBetaTerrain()
{
    return terrainStyle() == 1;
}

inline bool monsterAttackAnimationEnabled()
{
    const client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->gameSettings == nullptr)
    {
        return false;
    }
    return mc->gameSettings->monsterAttackAnimation;
}

} // namespace RevisionEngine::util::EnvironmentMode
