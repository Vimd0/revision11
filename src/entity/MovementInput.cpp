#include "entity/MovementInput.h"

namespace RevisionEngine
{

MovementInput::MovementInput() : moveStrafe(0.0f), moveForward(0.0f), field_1177_c(false), jump(false), sneak(false)
{
}

void MovementInput::updatePlayerMoveState(EntityPlayer* /*entityplayer*/)
{
}

} // namespace RevisionEngine
