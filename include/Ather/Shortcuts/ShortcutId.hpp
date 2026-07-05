#pragma once

#include <Ather/Shortcuts/Export.hpp>

#include <compare>
#include <functional>
#include <string>
#include <string_view>

namespace Ather::Shortcuts
{

class ATHER_SHORTCUTS_EXPORT ShortcutId final
{
public:
    ShortcutId() = default;
    explicit ShortcutId(std::string value);

    [[nodiscard]] const std::string& value() const noexcept;
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] bool valid() const noexcept;
    [[nodiscard]] static bool isValid(std::string_view value) noexcept;

    friend bool operator==(const ShortcutId&, const ShortcutId&) = default;
    friend auto operator<=>(const ShortcutId&, const ShortcutId&) = default;

private:
    std::string m_value;
};

} // namespace Ather::Shortcuts

template <>
struct std::hash<Ather::Shortcuts::ShortcutId>
{
    std::size_t operator()(const Ather::Shortcuts::ShortcutId& id) const noexcept
    {
        return std::hash<std::string>{}(id.value());
    }
};
