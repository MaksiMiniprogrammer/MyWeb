#pragma once

#ifndef WEB_COMMON_ERROR_H_
#define WEB_COMMON_ERROR_H_

#include <string>
#include <memory>
#include <vector>
#include <cstdint>

namespace web_common
{
namespace return_code
{

enum ErrorType
{
    OK = 0,
    ERROR_UNKNOWN = 1,

    ERROR_PACKAGE_SIZE_BODY,
    ERROR_PACKAGE_DSR_SIZE,
    ERROR_PACKAGE_DSR_UNKNOWN
};

} // namespace return_code

class Error
{
public:

    Error() = default;

    Error(const Error&) = default;
    Error& operator=(const Error&) = default;
    Error(Error&&) noexcept = default;
    Error& operator=(Error&&) noexcept = default;
    
    bool HasErrors() const noexcept;

    return_code::ErrorType LastError() const noexcept;

    void ClearError() noexcept;

    void AddError(return_code::ErrorType type);

    ~Error() = default;

private:

    std::vector< return_code::ErrorType > listErrors_;

};

using ErrorPtr = std::shared_ptr< Error >;

}

#endif