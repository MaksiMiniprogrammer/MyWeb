#pragma once

#ifndef WEB_COMMON_TCP_SESSION_H_
#define WEB_COMMON_TCP_SESSION_H_

#include <web_common/common.h>
#include <web_common/error.h>
#include <web_common/session.h>

#include <boost/asio/ip/tcp.hpp>

#include <memory>

namespace web_common
{

class TcpSession : public Session
{
public:

    TcpSession(boost::asio::ip::tcp::socket socket);

    ~TcpSession() override = default;

    TcpSession(TcpSession&& other) noexcept;
    TcpSession(const TcpSession&) = delete;
    TcpSession& operator=(const TcpSession&) = delete;
    TcpSession& operator=(TcpSession&& other) noexcept;

    void Start(ErrorPtr errors = nullptr) override;

    void Stop(ErrorPtr errors = nullptr) override;

private:
    boost::asio::ip::tcp::socket socket_;
};

}

#endif