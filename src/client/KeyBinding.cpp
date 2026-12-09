#include "client/KeyBinding.h"

namespace RevisionEngine::util
{

std::vector<KeyBinding*> KeyBinding::keybindArray;
IntHashMap<KeyBinding*> KeyBinding::hash;

KeyBinding::KeyBinding(const std::string& description, int code) : keyDescription(description), keyCode(code), pressed(false), pressTime(0)
{
    keybindArray.push_back(this);
    hash.addKey(code, this);
}

bool KeyBinding::isPressed()
{
    if (pressTime == 0)
    {
        return false;
    }
    pressTime--;
    return true;
}

void KeyBinding::unpressKey()
{
    pressTime = 0;
    pressed = false;
}

void KeyBinding::onTick(int keyCode)
{
    KeyBinding* binding = hash.lookup(keyCode);
    if (binding != nullptr)
    {
        binding->pressTime++;
    }
}

void KeyBinding::setKeyBindState(int keyCode, bool pressed)
{
    KeyBinding* binding = hash.lookup(keyCode);
    if (binding != nullptr)
    {
        binding->pressed = pressed;
    }
}

void KeyBinding::unPressAllKeys()
{
    for (KeyBinding* binding : keybindArray)
    {
        binding->unpressKey();
    }
}

void KeyBinding::resetKeyBindingArrayAndHash()
{
    hash.clearMap();
    for (KeyBinding* binding : keybindArray)
    {
        hash.addKey(binding->keyCode, binding);
    }
}

void KeyBinding::clearAllBindings()
{
    hash.clearMap();
    keybindArray.clear();
}

} // namespace RevisionEngine::util
