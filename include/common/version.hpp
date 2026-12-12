#pragma once

#include <string_view>

namespace uin::examens {

/// Version du projet.
[[nodiscard]] std::string_view version() noexcept;

}  // namespace uin::examens
