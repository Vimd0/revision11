#include "world/entity/player/MovementInput.h"

namespace RevisionEngine
{

MovementInput::MovementInput() : moveStrafe(0.0f), moveForward(0.0f), field_1177_c(false), jump(false), sneak(false), touchMoveStrafe(0.0f), touchMoveForward(0.0f), controllerMoveStrafe(0.0f), controllerMoveForward(0.0f), touchForwardLatched(false), touchJump(false), touchSneak(false), touchFlyUp(false), touchFlyDown(false)
{
}

void MovementInput::updatePlayerMoveState(EntityPlayer*)
{
}

} // namespace RevisionEngine
