#include "entity/MovementInputFromOptions.h"

#include "entity/EntityPlayer.h"
#include "entity/PlayerCapabilities.h"
#include "util/GameSettings.h"
#include "util/KeyBinding.h"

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
    // Pocket feeds the analog D-pad values straight into moveRelative, which
    // normalizes the combined vector. Clamping each axis first would distort
    // the forward/strafe ratio while the forward latch adds its +1.
    moveStrafe += touchMoveStrafe;
    moveForward += touchMoveForward;
    jump = gameSettings->keyBindJump->pressed || touchJump;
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
