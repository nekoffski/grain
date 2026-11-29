#pragma once

#include <kcore/Error.hh>

namespace grain {

enum class ErrorCode {
    internalError = 1,
    notImplemented = 2,
};

const std::error_category& errorCategory() noexcept;
std::error_code make_error_code(ErrorCode code) noexcept;

using Error = kc::Error;

template <typename T>
using Result = kc::Result<T>;

}  // namespace grain

template <>
struct std::is_error_code_enum<grain::ErrorCode> : std::true_type {};
