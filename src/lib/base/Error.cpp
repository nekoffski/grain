#include "Error.hh"

namespace grain {
namespace {

class ErrorCategory final : public std::error_category {
   public:
    const char* name() const noexcept override { return "grain"; }

    std::string message(int value) const override {
        switch (static_cast<ErrorCode>(value)) {
            case ErrorCode::internalError:
                return "Internal error";
            case ErrorCode::notImplemented:
                return "Not implemented";
        }
        return "Unknown Grain error";
    }
};

}  // namespace

const std::error_category& errorCategory() noexcept {
    static ErrorCategory category;
    return category;
}

std::error_code make_error_code(ErrorCode code) noexcept {
    return {static_cast<int>(code), errorCategory()};
}

}  // namespace grain
