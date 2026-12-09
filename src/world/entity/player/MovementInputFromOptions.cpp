#include "world/entity/player/MovementInputFromOptions.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/GameSettings.h"
#include "client/KeyBinding.h"

#include <algorithm>
#include <cmath>

namespace RevisionEngine
{

MovementInputFromOptions::MovementInputFromOptions(RevisionEngine::util::GameSettings* gamesettings) : gameSettings(gamesettings)
{
}

void MovementInputFromOptions::updatePlayerMoveState(EntityPlayer* entityplayer)
{
    moveStrafe = 0.0f;
    moveForward = 0.0f;
    if (gameSettings->keyBindForward->pressed)
    {
        moveForward++;
    }
    if (gameSettings->keyBindBack->pressed)
    {
        moveForward--;
    }
    if (gameSettings->keyBindLeft->pressed)
    {
        moveStrafe++;
    }
    if (gameSettings->keyBindRight->pressed)
    {
        moveStrafe--;
    }
    moveStrafe += touchMoveStrafe;
    moveForward += touchMoveForward;
    moveStrafe += controllerMoveStrafe;
    moveForward += controllerMoveForward;
    const bool touchSwim = touchMoveForward > 0.0f && entityplayer != nullptr && (entityplayer->capabilities == nullptr || !entityplayer->capabilities->isFlying) && (entityplayer->isInWater() || entityplayer->handleLavaMovement());
    jump = gameSettings->keyBindJump->pressed || touchJump || touchSwim;
    sneak = gameSettings->keyBindSneak->pressed || touchSneak;
    if (sneak && !(entityplayer != nullptr && entityplayer->usesConsoleFlight() && entityplayer->capabilities->isFlying))
    {
        // Touch can stack multiple D-pad contributions.
        const float magnitude = std::sqrt(moveStrafe * moveStrafe + moveForward * moveForward);
        if (magnitude > 1.0f)
        {
            moveStrafe /= magnitude;
            moveForward /= magnitude;
        }
        moveStrafe *= (float)0.29999999999999999;
        moveForward *= (float)0.29999999999999999;
    }
}

} // namespace RevisionEngine
