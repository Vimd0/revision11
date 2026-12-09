#pragma once

namespace RevisionEngine
{

class EntityPlayer;

// Movement intent from keyboard or controller.
class MovementInput
{
public:
    MovementInput();

    virtual void updatePlayerMoveState(EntityPlayer* entityplayer);

    float moveStrafe;
    float moveForward;
    bool field_1177_c;
    bool jump;
    bool sneak;

    float touchMoveStrafe;
    float touchMoveForward;
    float controllerMoveStrafe;
    float controllerMoveForward;
    bool touchForwardLatched;
    bool touchJump;
    bool touchSneak;
    bool touchFlyUp;
    bool touchFlyDown;
};

} // namespace RevisionEngine
