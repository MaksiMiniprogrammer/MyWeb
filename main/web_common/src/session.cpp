#include <web_common/session.h>

namespace web_common
{
    
Session::Session(SessionType t) noexcept
: type_(t) 
, sessionId_(boost::uuids::random_generator()())
{}

Session::Session(Session&& other) noexcept 
: std::enable_shared_from_this<Session>(),
type_(std::move(other.type_)),
status_(std::exchange(other.status_, SessionStatus::UNKNOWN)),
sessionId_(std::move(other.sessionId_)),
userId_(std::exchange(other.userId_, 0)) 
{}

Session& Session::operator=(Session&& other) noexcept 
{
    if (this != &other) 
    {
        type_ = std::move(other.type_);
        status_ = std::exchange(other.status_, SessionStatus::UNKNOWN);
        sessionId_ = std::move(other.sessionId_);
        userId_ = std::exchange(other.userId_, 0);
    }
    return *this;
}

SessionStatus Session::GetStatus() const noexcept
{
    return status_;
}

SessionType Session::GetType() const noexcept
{
    return type_;
}

} // namespace web_common
