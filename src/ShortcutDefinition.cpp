#include <Ather/Shortcuts/ShortcutDefinition.hpp>

namespace Ather::Shortcuts
{

ShortcutDefinition::ShortcutDefinition(ShortcutId shortcutId,
                                       std::string name,
                                       std::string description,
                                       std::string keySequence,
                                       ShortcutContext context,
                                       std::string owner,
                                       bool enabled,
                                       int priority)
    : m_shortcutId(std::move(shortcutId))
    , m_name(std::move(name))
    , m_description(std::move(description))
    , m_keySequence(std::move(keySequence))
    , m_context(context)
    , m_owner(std::move(owner))
    , m_enabled(enabled)
    , m_priority(priority)
{
}

const ShortcutId& ShortcutDefinition::shortcutId() const noexcept
{
    return m_shortcutId;
}

const std::string& ShortcutDefinition::name() const noexcept
{
    return m_name;
}

const std::string& ShortcutDefinition::description() const noexcept
{
    return m_description;
}

const std::string& ShortcutDefinition::keySequence() const noexcept
{
    return m_keySequence;
}

ShortcutContext ShortcutDefinition::context() const noexcept
{
    return m_context;
}

const std::string& ShortcutDefinition::owner() const noexcept
{
    return m_owner;
}

bool ShortcutDefinition::enabled() const noexcept
{
    return m_enabled;
}

int ShortcutDefinition::priority() const noexcept
{
    return m_priority;
}

bool ShortcutDefinition::valid() const noexcept
{
    return m_shortcutId.valid() && !m_name.empty() && !m_keySequence.empty() && !m_owner.empty();
}

ShortcutDefinition ShortcutDefinition::withEnabled(bool enabled) const
{
    return ShortcutDefinition(m_shortcutId,
                              m_name,
                              m_description,
                              m_keySequence,
                              m_context,
                              m_owner,
                              enabled,
                              m_priority);
}

} // namespace Ather::Shortcuts
