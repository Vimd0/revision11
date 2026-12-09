#pragma once

#include "util/IntHashMap.h"

#include <string>
#include <vector>

namespace RevisionEngine::util
{

// A named key binding with its current pressed state.
class KeyBinding
{
public:
    std::string keyDescription;
    int keyCode;
    bool pressed;
    int pressTime;

    KeyBinding(const std::string& description, int code);

    bool isPressed();

    static void onTick(int keyCode);
    static void setKeyBindState(int keyCode, bool pressed);
    static void unPressAllKeys();
    static void resetKeyBindingArrayAndHash();
    static void clearAllBindings();

private:
    void unpressKey();

    static std::vector<KeyBinding*> keybindArray;
    static IntHashMap<KeyBinding*> hash;
};

} // namespace RevisionEngine::util
