#pragma once

#include "world/level/chunk/ChunkCoordinates.h"

#include <string>

namespace RevisionEngine
{

class World;

// Interface for anything that can send and receive command output.
class ICommandSender
{
public:
    virtual ~ICommandSender() = default;

    // Name shown in chat feedback ("Player", "Server", ...).
    virtual std::string getCommandSenderName() const = 0;

    // Delivers a chat line to this sender (and only this sender).
    virtual void sendChatToPlayer(const std::string& s) = 0;

    // True when this sender may run commands of this level. The host uses
    // WorldInfo; a LAN client uses the "Allow cheats" toggle from GuiShareToLan.
    virtual bool canCommandSenderUseCommand(int level, const std::string& commandName) = 0;

    // Position used by position-relative commands.
    virtual ChunkCoordinates getPlayerCoordinates() const = 0;

    virtual World* getEntityWorld() const = 0;
};

} // namespace RevisionEngine
