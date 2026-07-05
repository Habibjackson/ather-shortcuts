#pragma once

#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/ShortcutContext.hpp>
#include <Ather/Shortcuts/ShortcutId.hpp>

#include <string>
#include <utility>

namespace Ather::Shortcuts
{

class ATHER_SHORTCUTS_EXPORT ShortcutDefinition final
{
public:
    ShortcutDefinition() = default;

    ShortcutDefinition(ShortcutId shortcutId,
                       std::string name,
                       std::string description,
                       std::string keySequence,
                       ShortcutContext context,
                       std::string owner,
                       bool enabled = true,
                       int priority = 0);

    [[nodiscard]] const ShortcutId& shortcutId() const noexcept;
    [[nodiscard]] const std::string& name() const noexcept;
    [[nodiscard]] const std::string& description() const noexcept;
    [[nodiscard]] const std::string& keySequence() const noexcept;
    [[nodiscard]] ShortcutContext context() const noexcept;
    [[nodiscard]] const std::string& owner() const noexcept;
    [[nodiscard]] bool enabled() const noexcept;
    [[nodiscard]] int priority() const noexcept;
    [[nodiscard]] bool valid() const noexcept;

    [[nodiscard]] ShortcutDefinition withEnabled(bool enabled) const;

    friend bool operator==(const ShortcutDefinition&, const ShortcutDefinition&) = default;

private:
    ShortcutId m_shortcutId;
    std::string m_name;
    std::string m_description;
    std::string m_keySequence;
    ShortcutContext m_context { ShortcutContext::Global };
    std::string m_owner;
    bool m_enabled { true };
    int m_priority { 0 };
};

} // namespace Ather::Shortcuts
