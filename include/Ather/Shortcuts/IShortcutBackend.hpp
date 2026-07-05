#pragma once

#include <Ather/Core/Foundation/Result.h>
#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/ShortcutDefinition.hpp>

#include <functional>
#include <string>

namespace Ather::Shortcuts
{

using ShortcutBackendHandler = std::function<void(std::string keySequence, ShortcutContext context)>;

class ATHER_SHORTCUTS_EXPORT IShortcutBackend
{
public:
    virtual ~IShortcutBackend() = default;

    [[nodiscard]] virtual Core::Foundation::Result<void> start() = 0;
    virtual void stop() noexcept = 0;
    [[nodiscard]] virtual bool running() const noexcept = 0;
    [[nodiscard]] virtual Core::Foundation::Result<void>
    registerShortcut(const ShortcutDefinition& shortcut) = 0;
    [[nodiscard]] virtual Core::Foundation::Result<void> unregisterShortcut(const ShortcutId& shortcutId) = 0;
    virtual void setShortcutHandler(ShortcutBackendHandler handler) = 0;
};

} // namespace Ather::Shortcuts
