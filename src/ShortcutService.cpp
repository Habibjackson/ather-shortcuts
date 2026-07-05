#include <Ather/Shortcuts/ShortcutService.hpp>

#include <Ather/Core/Foundation/Error.h>
#include <Ather/Core/Foundation/ErrorCode.h>

#include <iostream>

namespace Ather::Shortcuts
{
namespace
{

constexpr auto systemOwner = "ather.system";

Core::Foundation::Error shortcutError(std::string code, std::string message)
{
    return Core::Foundation::Error(Core::Foundation::ErrorCode(std::move(code)),
                                   std::move(message));
}

ShortcutDefinition makeDefault(std::string id,
                               std::string name,
                               std::string description,
                               std::string keySequence,
                               int priority = 1000)
{
    return ShortcutDefinition(ShortcutId(std::move(id)),
                              std::move(name),
                              std::move(description),
                              std::move(keySequence),
                              ShortcutContext::Global,
                              systemOwner,
                              true,
                              priority);
}

} // namespace

ShortcutService::ShortcutService(std::shared_ptr<IShortcutBackend> backend)
    : m_backend(std::move(backend))
{
}

Core::Foundation::Result<void> ShortcutService::start()
{
    if (m_running) {
        return Core::Foundation::Result<void>::success();
    }

    registerDefaultShortcuts();

    if (m_backend) {
        m_backend->setShortcutHandler([this](std::string keySequence, ShortcutContext context) {
            static_cast<void>(dispatch(std::move(keySequence), context, "backend"));
        });

        auto started = m_backend->start();
        if (!started) {
            return started;
        }

        for (const auto& shortcut : m_registry.enabledShortcuts()) {
            auto registered = m_backend->registerShortcut(shortcut);
            if (!registered) {
                return registered;
            }
        }
    }

    m_running = true;
    std::cout << "[Ather Shortcuts] Shortcut service started" << '\n';
    return Core::Foundation::Result<void>::success();
}

void ShortcutService::stop() noexcept
{
    if (m_backend) {
        m_backend->stop();
    }
    m_running = false;
}

bool ShortcutService::running() const noexcept
{
    return m_running;
}

Core::Foundation::Result<void>
ShortcutService::registerShortcut(ShortcutDefinition shortcut)
{
    auto registered = m_registry.registerShortcut(shortcut);
    if (!registered) {
        return registered;
    }

    if (m_backend && m_running && shortcut.enabled()) {
        auto backendRegistration = m_backend->registerShortcut(shortcut);
        if (!backendRegistration) {
            static_cast<void>(m_registry.unregisterShortcut(shortcut.shortcutId()));
            return backendRegistration;
        }
    }

    return Core::Foundation::Result<void>::success();
}

Core::Foundation::Result<void>
ShortcutService::unregisterShortcut(const ShortcutId& shortcutId)
{
    auto removed = m_registry.unregisterShortcut(shortcutId);
    if (!removed) {
        return removed;
    }
    if (m_backend && m_running) {
        return m_backend->unregisterShortcut(shortcutId);
    }
    return Core::Foundation::Result<void>::success();
}

Core::Foundation::Result<ShortcutTrigger>
ShortcutService::dispatch(std::string keySequence,
                          ShortcutContext activeContext,
                          std::string source)
{
    auto shortcut = m_registry.resolve(keySequence, activeContext);
    if (!shortcut.has_value()) {
        return Core::Foundation::Result<ShortcutTrigger>::failure(shortcutError(
            "ather.shortcuts.unhandled-key",
            "No enabled shortcut handles the key sequence."));
    }

    ShortcutTrigger trigger(*shortcut, std::move(source), activeContext);
    if (m_triggerHandler) {
        m_triggerHandler(trigger);
    }

    std::cout << "[Ather Shortcuts] Shortcut triggered: "
              << trigger.shortcut().shortcutId().value() << '\n';
    return Core::Foundation::Result<ShortcutTrigger>::success(std::move(trigger));
}

void ShortcutService::registerDefaultShortcuts()
{
    for (const auto& shortcut : defaultShortcuts()) {
        if (!m_registry.contains(shortcut.shortcutId())) {
            static_cast<void>(m_registry.registerShortcut(shortcut));
        }
    }
}

void ShortcutService::setTriggerHandler(ShortcutTriggerHandler handler)
{
    m_triggerHandler = std::move(handler);
}

const ShortcutRegistry& ShortcutService::registry() const noexcept
{
    return m_registry;
}

std::vector<ShortcutDefinition> ShortcutService::shortcuts() const
{
    return m_registry.shortcuts();
}

std::vector<ShortcutDefinition> ShortcutService::enabledShortcuts() const
{
    return m_registry.enabledShortcuts();
}

std::vector<ShortcutConflict>
ShortcutService::conflictsFor(const ShortcutDefinition& shortcut) const
{
    return m_registry.conflictsFor(shortcut);
}

std::vector<ShortcutDefinition> ShortcutService::defaultShortcuts()
{
    return {
        makeDefault("ather.shortcut.launcher.open",
                    "Open Launcher",
                    "Open the application launcher.",
                    "Super"),
        makeDefault("ather.shortcut.task-switcher.next",
                    "Next Window",
                    "Cycle to the next running window.",
                    "Alt+Tab"),
        makeDefault("ather.shortcut.task-switcher.previous",
                    "Previous Window",
                    "Cycle to the previous running window.",
                    "Alt+Shift+Tab"),
        makeDefault("ather.shortcut.terminal.launch",
                    "Launch Terminal",
                    "Launch the default terminal application.",
                    "Ctrl+Alt+T"),
        makeDefault("ather.shortcut.settings.open",
                    "Open Settings",
                    "Open the Ather Settings application.",
                    "Super+S"),
        makeDefault("ather.shortcut.notifications.open",
                    "Open Notification Center",
                    "Open the notification center.",
                    "Super+N"),
        makeDefault("ather.shortcut.quick-settings.open",
                    "Open Quick Settings",
                    "Open the quick settings panel.",
                    "Super+Q"),
        makeDefault("ather.shortcut.overlay.close",
                    "Close Active Overlay",
                    "Close the active Shell overlay.",
                    "Esc"),
    };
}

} // namespace Ather::Shortcuts
