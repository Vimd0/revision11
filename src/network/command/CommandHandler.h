#pragma once

#include "network/command/ICommandManager.h"

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class ICommand;

// Registry that parses, dispatches and tab-completes commands.
class CommandHandler : public ICommandManager
{
public:
    int executeCommand(ICommandSender* isender, const std::string& line) override;
    std::vector<std::string> getPossibleCommands(ICommandSender* isender, const std::string& text) override;
    std::vector<ICommand*> getPossibleCommands(ICommandSender* isender) override;
    const std::map<std::string, ICommand*>& getCommands() const override;
    ICommand* registerCommand(ICommand* command);
    static std::vector<std::string> splitLine(const std::string& line);
    static std::vector<std::string> dropFirstString(const std::vector<std::string>& strings);
    static std::string joinNiceString(const std::vector<std::string>& parts);

protected:
    std::map<std::string, ICommand*> commandMap;

private:
    int getUsernameIndex(ICommand* command, const std::vector<std::string>& args);
};

} // namespace RevisionEngine
