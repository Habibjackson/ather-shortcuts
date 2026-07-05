#pragma once

#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/ShortcutDefinition.hpp>

#include <string>

namespace Ather::Shortcuts
{

class ATHER_SHORTCUTS_EXPORT ShortcutTrigger final
{
public:
    ShortcutTrigger() = default;

    ShortcutTrigger(ShortcutDefinition shortcut,
                    std::string source,
                    ShortcutContext activeContext);

    [[nodiscard]] const ShortcutDefinition& shortcut() const noexcept;
    [[nodiscard]] const std::string& source() const noexcept;
    [[nodiscard]] ShortcutContext activeContext() const noexcept;

    friend bool operator==(const ShortcutTrigger&, const ShortcutTrigger&) = default;

private:
    ShortcutDefinition m_shortcut;
    std::string m_source;
    ShortcutContext m_activeContext { ShortcutContext::Global };
};

} // namespace Ather::Shortcuts
