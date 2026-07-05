#include <Ather/Shortcuts/ShortcutRegistry.hpp>

#include <Ather/Core/Foundation/Error.h>
#include <Ather/Core/Foundation/ErrorCode.h>

#include <algorithm>

namespace Ather::Shortcuts
{
namespace
{

Core::Foundation::Error shortcutError(std::string code, std::string message)
{
    return Core::Foundation::Error(Core::Foundation::ErrorCode(std::move(code)),
                                   std::move(message));
}

} // namespace

Core::Foundation::Result<void>
ShortcutRegistry::registerShortcut(ShortcutDefinition shortcut)
{
    if (!shortcut.valid()) {
        return Core::Foundation::Result<void>::failure(shortcutError(
            "ather.shortcuts.invalid-shortcut",
            "Shortcut registration requires id, name, key sequence, and owner."));
    }

    if (contains(shortcut.shortcutId())) {
        return Core::Foundation::Result<void>::failure(shortcutError(
            "ather.shortcuts.duplicate-id",
            "Shortcut id is already registered."));
    }

    const auto conflicts = conflictsFor(shortcut);
    if (!conflicts.empty()) {
        return Core::Foundation::Result<void>::failure(shortcutError(
            "ather.shortcuts.conflict",
            conflicts.front().reason()));
    }

    m_shortcuts.emplace(shortcut.shortcutId(), std::move(shortcut));
    return Core::Foundation::Result<void>::success();
}

Core::Foundation::Result<void>
ShortcutRegistry::unregisterShortcut(const ShortcutId& shortcutId)
{
    const auto removed = m_shortcuts.erase(shortcutId);
    if (removed == 0U) {
        return Core::Foundation::Result<void>::failure(shortcutError(
            "ather.shortcuts.unknown-id",
            "Shortcut id is not registered."));
    }
    return Core::Foundation::Result<void>::success();
}

std::optional<ShortcutDefinition>
ShortcutRegistry::shortcut(const ShortcutId& shortcutId) const
{
    const auto found = m_shortcuts.find(shortcutId);
    if (found == m_shortcuts.end()) {
        return std::nullopt;
    }
    return found->second;
}

std::vector<ShortcutDefinition> ShortcutRegistry::shortcuts() const
{
    std::vector<ShortcutDefinition> result;
    result.reserve(m_shortcuts.size());
    for (const auto& [id, shortcut] : m_shortcuts) {
        result.push_back(shortcut);
    }
    std::sort(result.begin(), result.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.shortcutId() < rhs.shortcutId();
    });
    return result;
}

std::vector<ShortcutDefinition> ShortcutRegistry::enabledShortcuts() const
{
    std::vector<ShortcutDefinition> result;
    for (const auto& shortcut : shortcuts()) {
        if (shortcut.enabled()) {
            result.push_back(shortcut);
        }
    }
    return result;
}

std::vector<ShortcutConflict>
ShortcutRegistry::conflictsFor(const ShortcutDefinition& shortcut) const
{
    std::vector<ShortcutConflict> conflicts;
    if (!shortcut.enabled()) {
        return conflicts;
    }

    for (const auto& [id, existing] : m_shortcuts) {
        if (!existing.enabled()) {
            continue;
        }
        if (existing.shortcutId() == shortcut.shortcutId()) {
            conflicts.emplace_back(shortcut.shortcutId(),
                                   existing.shortcutId(),
                                   shortcut.keySequence(),
                                   shortcut.context(),
                                   "Shortcut id is already registered.");
            continue;
        }
        if (existing.keySequence() != shortcut.keySequence()) {
            continue;
        }
        if (!contextsConflict(existing.context(), shortcut.context())) {
            continue;
        }

        const std::string reason = existing.priority() == shortcut.priority()
            ? "Shortcut priority conflicts with an existing registration."
            : "Shortcut key sequence conflicts with an existing registration.";
        conflicts.emplace_back(shortcut.shortcutId(),
                               existing.shortcutId(),
                               shortcut.keySequence(),
                               shortcut.context(),
                               reason);
    }

    return conflicts;
}

std::optional<ShortcutDefinition>
ShortcutRegistry::resolve(std::string keySequence, ShortcutContext activeContext) const
{
    std::vector<ShortcutDefinition> candidates;
    for (const auto& [id, shortcut] : m_shortcuts) {
        if (!shortcut.enabled() || shortcut.keySequence() != keySequence) {
            continue;
        }
        if (shortcut.context() != activeContext && shortcut.context() != ShortcutContext::Global) {
            continue;
        }
        candidates.push_back(shortcut);
    }

    if (candidates.empty()) {
        return std::nullopt;
    }

    std::sort(candidates.begin(), candidates.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.priority() != rhs.priority()) {
            return lhs.priority() > rhs.priority();
        }
        return lhs.shortcutId() < rhs.shortcutId();
    });
    return candidates.front();
}

bool ShortcutRegistry::contains(const ShortcutId& shortcutId) const noexcept
{
    return m_shortcuts.find(shortcutId) != m_shortcuts.end();
}

std::size_t ShortcutRegistry::count() const noexcept
{
    return m_shortcuts.size();
}

void ShortcutRegistry::clear() noexcept
{
    m_shortcuts.clear();
}

bool ShortcutRegistry::contextsConflict(ShortcutContext lhs, ShortcutContext rhs) const noexcept
{
    return lhs == rhs || lhs == ShortcutContext::Global || rhs == ShortcutContext::Global;
}

} // namespace Ather::Shortcuts
