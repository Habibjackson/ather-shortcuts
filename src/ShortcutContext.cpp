#include <Ather/Shortcuts/ShortcutContext.hpp>

namespace Ather::Shortcuts
{

std::string_view toString(ShortcutContext context) noexcept
{
    switch (context) {
    case ShortcutContext::Global:
        return "global";
    case ShortcutContext::Application:
        return "application";
    case ShortcutContext::Window:
        return "window";
    }

    return "global";
}

ShortcutContext shortcutContextFromString(std::string_view value) noexcept
{
    if (value == "application") {
        return ShortcutContext::Application;
    }
    if (value == "window") {
        return ShortcutContext::Window;
    }
    return ShortcutContext::Global;
}

} // namespace Ather::Shortcuts
