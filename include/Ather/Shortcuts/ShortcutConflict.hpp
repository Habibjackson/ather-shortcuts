#pragma once

#include <Ather/Shortcuts/Export.hpp>
#include <Ather/Shortcuts/ShortcutContext.hpp>
#include <Ather/Shortcuts/ShortcutId.hpp>

#include <string>

namespace Ather::Shortcuts
{

class ATHER_SHORTCUTS_EXPORT ShortcutConflict final
{
public:
    ShortcutConflict() = default;

    ShortcutConflict(ShortcutId requestedShortcutId,
                     ShortcutId existingShortcutId,
                     std::string keySequence,
                     ShortcutContext context,
                     std::string reason);

    [[nodiscard]] const ShortcutId& requestedShortcutId() const noexcept;
    [[nodiscard]] const ShortcutId& existingShortcutId() const noexcept;
    [[nodiscard]] const std::string& keySequence() const noexcept;
    [[nodiscard]] ShortcutContext context() const noexcept;
    [[nodiscard]] const std::string& reason() const noexcept;

    friend bool operator==(const ShortcutConflict&, const ShortcutConflict&) = default;

private:
    ShortcutId m_requestedShortcutId;
    ShortcutId m_existingShortcutId;
    std::string m_keySequence;
    ShortcutContext m_context { ShortcutContext::Global };
    std::string m_reason;
};

} // namespace Ather::Shortcuts
