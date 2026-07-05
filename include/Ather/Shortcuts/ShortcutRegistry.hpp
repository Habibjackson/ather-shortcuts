#pragma once

#include <Ather/Core/Foundation/Result.h>
#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/ShortcutConflict.hpp>
#include <Ather/Shortcuts/ShortcutDefinition.hpp>

#include <optional>
#include <unordered_map>
#include <vector>

namespace Ather::Shortcuts
{

class ATHER_SHORTCUTS_EXPORT ShortcutRegistry final
{
public:
    [[nodiscard]] Core::Foundation::Result<void> registerShortcut(ShortcutDefinition shortcut);
    [[nodiscard]] Core::Foundation::Result<void> unregisterShortcut(const ShortcutId& shortcutId);

    [[nodiscard]] std::optional<ShortcutDefinition> shortcut(const ShortcutId& shortcutId) const;
    [[nodiscard]] std::vector<ShortcutDefinition> shortcuts() const;
    [[nodiscard]] std::vector<ShortcutDefinition> enabledShortcuts() const;
    [[nodiscard]] std::vector<ShortcutConflict> conflictsFor(const ShortcutDefinition& shortcut) const;
    [[nodiscard]] std::optional<ShortcutDefinition>
    resolve(std::string keySequence, ShortcutContext activeContext) const;
    [[nodiscard]] bool contains(const ShortcutId& shortcutId) const noexcept;
    [[nodiscard]] std::size_t count() const noexcept;
    void clear() noexcept;

private:
    [[nodiscard]] bool contextsConflict(ShortcutContext lhs, ShortcutContext rhs) const noexcept;

    std::unordered_map<ShortcutId, ShortcutDefinition> m_shortcuts;
};

} // namespace Ather::Shortcuts
