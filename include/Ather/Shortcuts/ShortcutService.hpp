#pragma once

#include <Ather/Core/Foundation/Result.h>
#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/IShortcutBackend.hpp>
#include <Ather/Shortcuts/ShortcutRegistry.hpp>
#include <Ather/Shortcuts/ShortcutTrigger.hpp>

#include <functional>
#include <memory>
#include <vector>

namespace Ather::Shortcuts
{

using ShortcutTriggerHandler = std::function<void(const ShortcutTrigger&)>;

class ATHER_SHORTCUTS_EXPORT ShortcutService final
{
public:
    explicit ShortcutService(std::shared_ptr<IShortcutBackend> backend = nullptr);

    [[nodiscard]] Core::Foundation::Result<void> start();
    void stop() noexcept;
    [[nodiscard]] bool running() const noexcept;

    [[nodiscard]] Core::Foundation::Result<void> registerShortcut(ShortcutDefinition shortcut);
    [[nodiscard]] Core::Foundation::Result<void> unregisterShortcut(const ShortcutId& shortcutId);
    [[nodiscard]] Core::Foundation::Result<ShortcutTrigger>
    dispatch(std::string keySequence,
             ShortcutContext activeContext = ShortcutContext::Global,
             std::string source = {});

    void registerDefaultShortcuts();
    void setTriggerHandler(ShortcutTriggerHandler handler);

    [[nodiscard]] const ShortcutRegistry& registry() const noexcept;
    [[nodiscard]] std::vector<ShortcutDefinition> shortcuts() const;
    [[nodiscard]] std::vector<ShortcutDefinition> enabledShortcuts() const;
    [[nodiscard]] std::vector<ShortcutConflict> conflictsFor(const ShortcutDefinition& shortcut) const;

    [[nodiscard]] static std::vector<ShortcutDefinition> defaultShortcuts();

private:
    ShortcutRegistry m_registry;
    std::shared_ptr<IShortcutBackend> m_backend;
    ShortcutTriggerHandler m_triggerHandler;
    bool m_running { false };
};

} // namespace Ather::Shortcuts
