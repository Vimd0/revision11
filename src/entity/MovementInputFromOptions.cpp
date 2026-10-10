#include "entity/MovementInputFromOptions.h"

#include "entity/EntityPlayer.h"
#include "entity/PlayerCapabilities.h"
#include "util/GameSettings.h"
#include "util/KeyBinding.h"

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
    jump = gameSettings->keyBindJump->pressed;
    sneak = gameSettings->keyBindSneak->pressed;
    if (sneak && !(entityplayer != nullptr && entityplayer->usesConsoleFlight() && entityplayer->capabilities->isFlying))
    {
        moveStrafe *= (float)0.29999999999999999;
        moveForward *= (float)0.29999999999999999;
    }
}

} // namespace RevisionEngine
