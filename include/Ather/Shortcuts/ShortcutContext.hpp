#pragma once

#include <Ather/Shortcuts/Export.hpp>

#include <string_view>

namespace Ather::Shortcuts
{

enum class ShortcutContext
{
    Global,
    Application,
    Window
};

[[nodiscard]] ATHER_SHORTCUTS_EXPORT std::string_view toString(ShortcutContext context) noexcept;
[[nodiscard]] ATHER_SHORTCUTS_EXPORT ShortcutContext shortcutContextFromString(
    std::string_view value) noexcept;

} // namespace Ather::Shortcuts
