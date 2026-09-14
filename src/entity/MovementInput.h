#pragma once

namespace RevisionEngine
{

class EntityPlayer;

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
};

} // namespace RevisionEngine
