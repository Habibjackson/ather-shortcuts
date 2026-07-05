#include <Ather/Shortcuts/ShortcutConflict.hpp>

namespace Ather::Shortcuts
{

ShortcutConflict::ShortcutConflict(ShortcutId requestedShortcutId,
                                   ShortcutId existingShortcutId,
                                   std::string keySequence,
                                   ShortcutContext context,
                                   std::string reason)
    : m_requestedShortcutId(std::move(requestedShortcutId))
    , m_existingShortcutId(std::move(existingShortcutId))
    , m_keySequence(std::move(keySequence))
    , m_context(context)
    , m_reason(std::move(reason))
{
}

const ShortcutId& ShortcutConflict::requestedShortcutId() const noexcept
{
    return m_requestedShortcutId;
}

const ShortcutId& ShortcutConflict::existingShortcutId() const noexcept
{
    return m_existingShortcutId;
}

const std::string& ShortcutConflict::keySequence() const noexcept
{
    return m_keySequence;
}

ShortcutContext ShortcutConflict::context() const noexcept
{
    return m_context;
}

const std::string& ShortcutConflict::reason() const noexcept
{
    return m_reason;
}

} // namespace Ather::Shortcuts
