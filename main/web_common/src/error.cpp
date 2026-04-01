#include <web_common/error.h>

namespace web_common
{

void Error::AddError(return_code::ErrorType type)
{
    if(type != return_code::ErrorType::OK) 
    {
        listErrors_.push_back(type);
    }
}

bool Error::HasErrors() const noexcept
{
    return !listErrors_.empty();
}

return_code::ErrorType Error::LastError() const noexcept
{
    return HasErrors() ? listErrors_.back() : return_code::ErrorType::OK;
}

void Error::ClearError() noexcept
{
    listErrors_.clear();
}
    
} // namespace web_common
