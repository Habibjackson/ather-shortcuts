#include <Ather/Shortcuts/ShortcutId.hpp>

#include <cctype>

namespace Ather::Shortcuts
{

ShortcutId::ShortcutId(std::string value)
    : m_value(std::move(value))
{
}

const std::string& ShortcutId::value() const noexcept
{
    return m_value;
}

bool ShortcutId::empty() const noexcept
{
    return m_value.empty();
}

bool ShortcutId::valid() const noexcept
{
    return isValid(m_value);
}

bool ShortcutId::isValid(std::string_view value) noexcept
{
    if (value.empty()) {
        return false;
    }

    for (char character : value) {
        const unsigned char ch = static_cast<unsigned char>(character);
        if (!std::isalnum(ch) && character != '.' && character != '-' && character != '_') {
            return false;
        }
    }

    return true;
}

} // namespace Ather::Shortcuts
