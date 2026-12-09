#include "client/KeyNames.h"

#include <array>
#include <cstddef>

namespace RevisionEngine::util
{

namespace
{

std::array<const char*, 224> buildKeyNames()
{
    std::array<const char*, 224> names{};
    names[1] = "ESCAPE";
    names[2] = "1";
    names[3] = "2";
    names[4] = "3";
    names[5] = "4";
    names[6] = "5";
    names[7] = "6";
    names[8] = "7";
    names[9] = "8";
    names[10] = "9";
    names[11] = "0";
    names[12] = "MINUS";
    names[13] = "EQUALS";
    names[14] = "BACK";
    names[15] = "TAB";
    names[16] = "Q";
    names[17] = "W";
    names[18] = "E";
    names[19] = "R";
    names[20] = "T";
    names[21] = "Y";
    names[22] = "U";
    names[23] = "I";
    names[24] = "O";
    names[25] = "P";
    names[26] = "LBRACKET";
    names[27] = "RBRACKET";
    names[28] = "RETURN";
    names[29] = "LCONTROL";
    names[30] = "A";
    names[31] = "S";
    names[32] = "D";
    names[33] = "F";
    names[34] = "G";
    names[35] = "H";
    names[36] = "J";
    names[37] = "K";
    names[38] = "L";
    names[39] = "SEMICOLON";
    names[40] = "APOSTROPHE";
    names[41] = "GRAVE";
    names[42] = "LSHIFT";
    names[43] = "BACKSLASH";
    names[44] = "Z";
    names[45] = "X";
    names[46] = "C";
    names[47] = "V";
    names[48] = "B";
    names[49] = "N";
    names[50] = "M";
    names[51] = "COMMA";
    names[52] = "PERIOD";
    names[53] = "SLASH";
    names[54] = "RSHIFT";
    names[55] = "MULTIPLY";
    names[56] = "LMENU";
    names[57] = "SPACE";
    names[58] = "CAPITAL";
    names[59] = "F1";
    names[60] = "F2";
    names[61] = "F3";
    names[62] = "F4";
    names[63] = "F5";
    names[64] = "F6";
    names[65] = "F7";
    names[66] = "F8";
    names[67] = "F9";
    names[68] = "F10";
    names[69] = "NUMLOCK";
    names[70] = "SCROLL";
    names[71] = "NUMPAD7";
    names[72] = "NUMPAD8";
    names[73] = "NUMPAD9";
    names[74] = "SUBTRACT";
    names[75] = "NUMPAD4";
    names[76] = "NUMPAD5";
    names[77] = "NUMPAD6";
    names[78] = "ADD";
    names[79] = "NUMPAD1";
    names[80] = "NUMPAD2";
    names[81] = "NUMPAD3";
    names[82] = "NUMPAD0";
    names[83] = "DECIMAL";
    names[87] = "F11";
    names[88] = "F12";
    names[100] = "F13";
    names[101] = "F14";
    names[102] = "F15";
    names[103] = "F16";
    names[104] = "F17";
    names[105] = "F18";
    names[112] = "KANA";
    names[113] = "F19";
    names[121] = "CONVERT";
    names[123] = "NOCONVERT";
    names[125] = "YEN";
    names[141] = "NUMPADEQUALS";
    names[144] = "CIRCUMFLEX";
    names[145] = "AT";
    names[146] = "COLON";
    names[147] = "UNDERLINE";
    names[148] = "KANJI";
    names[149] = "STOP";
    names[150] = "AX";
    names[151] = "UNLABELED";
    names[156] = "NUMPADENTER";
    names[157] = "RCONTROL";
    names[179] = "NUMPADCOMMA";
    names[181] = "DIVIDE";
    names[183] = "SYSRQ";
    names[184] = "RMENU";
    names[197] = "PAUSE";
    names[199] = "HOME";
    names[200] = "UP";
    names[201] = "PRIOR";
    names[203] = "LEFT";
    names[205] = "RIGHT";
    names[207] = "END";
    names[208] = "DOWN";
    names[209] = "NEXT";
    names[210] = "INSERT";
    names[211] = "DELETE";
    names[219] = "LWIN";
    names[220] = "RWIN";
    names[221] = "APPS";
    names[222] = "POWER";
    names[223] = "SLEEP";
    return names;
}

} // namespace

const char* keyName(int lwjglKeyCode)
{
    static const std::array<const char*, 224> LWJGL_NAMES = buildKeyNames();
    if (lwjglKeyCode >= 0 && lwjglKeyCode < static_cast<int>(LWJGL_NAMES.size()))
    {
        const char* name = LWJGL_NAMES[static_cast<std::size_t>(lwjglKeyCode)];
        return name != nullptr ? name : "";
    }
    return "";
}

} // namespace RevisionEngine::util
