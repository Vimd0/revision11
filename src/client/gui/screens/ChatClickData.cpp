#include "client/gui/screens/ChatClickData.h"

#include "client/gui/screens/ChatLine.h"
#include "client/Minecraft.h"
#include "client/gui/FontRenderer.h"
#include "util/MathHelper.h"

#include <regex>

namespace RevisionEngine
{

static const std::regex& urlPattern()
{
    static const std::regex pattern("^(?:(https?)://)?([A-Za-z0-9_\\-.]{2,}\\.[a-z]{2,4})(/\\S*)?$");
    return pattern;
}

ChatClickData::ChatClickData(FontRenderer* fontrenderer, ChatLine* chatline, int par3, int par4) : fontR(fontrenderer), line(chatline), field_78312_d(par3), field_78313_e(par4)
{
    if (line != nullptr)
    {
        field_78310_f = fontR->trimStringToWidth(line->message, field_78312_d);
        clickedUrl = findClickedUrl();
    }
}

std::string ChatClickData::getURI() const
{
    const std::string url = getClickedUrl();
    if (url.empty())
    {
        return std::string();
    }

    std::smatch match;
    if (std::regex_match(url, match, urlPattern()))
    {
        std::string result = match[0].str();
        if (!match[1].matched || match[1].str().empty())
        {
            result = "http://" + result;
        }
        return result;
    }

    return std::string();
}

std::string ChatClickData::findClickedUrl() const
{
    // Java: lastIndexOf(" ", length) + 1 — start of the word at the cursor.
    int var1 = static_cast<int>(field_78310_f.rfind(' ')) + 1;
    if (var1 < 0)
    {
        var1 = 0;
    }

    int var2 = static_cast<int>(line->message.find(' ', static_cast<std::size_t>(var1)));
    if (var2 < 0)
    {
        var2 = static_cast<int>(line->message.length());
    }

    // StringUtils.stripControlCodes
    std::string word = line->message.substr(static_cast<std::size_t>(var1), static_cast<std::size_t>(var2 - var1));
    return FontRenderer::stripControlCodes(word);
}

} // namespace RevisionEngine
