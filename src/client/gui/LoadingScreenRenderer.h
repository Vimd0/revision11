#pragma once

#include "client/gui/IProgressUpdate.h"
#include "client/gui/Gui.h"

#include <cstdint>
#include <string>

namespace RevisionEngine::client
{
    class Minecraft;
}

namespace RevisionEngine
{

class FontRenderer;
class Tessellator;

// Draws the loading progress overlay and its status text.
class LoadingScreenRenderer : public IProgressUpdate, public Gui
{
public:
    LoadingScreenRenderer(client::Minecraft* minecraft);
    ~LoadingScreenRenderer() = default;

    void printText(const std::string& s) override;
    void displaySavingString(const std::string& s) override;
    void displayLoadingString(const std::string& s) override;
    void setLoadingProgress(int i) override;

private:
    // Java: func_597_c — sets up GL projection and clears screen
    void setupDisplay(const std::string& s);

    client::Minecraft* mc;
    std::string currentString;
    std::string lowerString;
    std::int64_t lastUpdateTime;
    bool isSaving;
};

} // namespace RevisionEngine

