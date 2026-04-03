#pragma once

#ifndef WEB_COMMON_SESSION_H_
#define WEB_COMMON_SESSION_H_

#include <web_common/common.h>
#include <web_common/error.h>

#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <memory>

namespace web_common
{

class Session : public std::enable_shared_from_this<Session> 
{
protected:
    SessionType type_;
    SessionStatus status_ = SessionStatus::UNKNOWN;

    boost::uuids::uuid sessionId_;
    uint64_t userId_ = 0;

public:

    Session(SessionType t) noexcept;

    Session() = delete;
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    Session(Session&& other) noexcept;

    Session& operator=(Session&& other) noexcept;

    virtual ~Session() = default;

    virtual void Start( ErrorPtr errors = nullptr ) = 0;

    virtual void Stop( ErrorPtr errors = nullptr ) = 0;

    SessionStatus GetStatus() const noexcept;

    SessionType GetType() const noexcept;
};

}

#endif