#include <web_common/tcpsession.h>

namespace web_common
{

TcpSession::TcpSession(boost::asio::ip::tcp::socket socket) 
: Session(SessionType::TCP)
, socket_(std::move(socket))
{}

TcpSession::TcpSession(TcpSession&& other) noexcept 
: Session(std::move(other))
, socket_(std::move(other.socket_))
{}

TcpSession& TcpSession::operator=(TcpSession&& other) noexcept 
{
    if (this != &other) 
    {
        Session::operator=(std::move(other)); 
        socket_ = std::move(other.socket_);  
    }
    return *this;
}

void TcpSession::Start(ErrorPtr errors)
{

}

void TcpSession::Stop(ErrorPtr errors)
{

}

} // namespace web_common
