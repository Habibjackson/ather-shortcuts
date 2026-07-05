#include <Ather/Shortcuts/ShortcutTrigger.hpp>

namespace Ather::Shortcuts
{

ShortcutTrigger::ShortcutTrigger(ShortcutDefinition shortcut,
                                 std::string source,
                                 ShortcutContext activeContext)
    : m_shortcut(std::move(shortcut))
    , m_source(std::move(source))
    , m_activeContext(activeContext)
{
}

const ShortcutDefinition& ShortcutTrigger::shortcut() const noexcept
{
    return m_shortcut;
}

const std::string& ShortcutTrigger::source() const noexcept
{
    return m_source;
}

ShortcutContext ShortcutTrigger::activeContext() const noexcept
{
    return m_activeContext;
}

} // namespace Ather::Shortcuts
