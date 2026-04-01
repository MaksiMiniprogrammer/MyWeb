#pragma once

#ifndef WEB_COMMON_SESSION_H_
#define WEB_COMMON_SESSION_H_

#include <web_common/common.h>
#include <web_common/error.h>

#include <memory>

namespace web_common
{

class Session : public std::enable_shared_from_this<Session> 
{
public:

    virtual ~Session() = default;

    virtual int32_t Start( ErrorPtr errors ) = 0;

    virtual int32_t Stop( ErrorPtr errors ) = 0;

};

}

#endif