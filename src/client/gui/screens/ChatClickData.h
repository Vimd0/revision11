#pragma once

#include <string>

namespace RevisionEngine
{

class ChatLine;
class FontRenderer;

// Finds the URL under the mouse in a chat line and opens it.
class ChatClickData
{
public:
    ChatClickData(FontRenderer* fontrenderer, ChatLine* chatline, int mouseX, int mouseY);

    const std::string& getClickedUrl() const { return clickedUrl; }
    std::string getURI() const;

private:
    std::string findClickedUrl() const;

    FontRenderer* fontR;
    ChatLine* line;
    int field_78312_d; // clicked x within the line (scaled pixels)
    int field_78313_e; // clicked y within the line (scaled pixels)
    std::string field_78310_f;
    std::string clickedUrl;
};

} // namespace RevisionEngine
