#pragma once

#include "world/entity/player/MovementInput.h"

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

// Movement input read from the key bindings.
class MovementInputFromOptions : public MovementInput
{
public:
    explicit MovementInputFromOptions(RevisionEngine::util::GameSettings* gamesettings);

    void updatePlayerMoveState(EntityPlayer* entityplayer) override;

private:
    RevisionEngine::util::GameSettings* gameSettings;
};

} // namespace RevisionEngine
