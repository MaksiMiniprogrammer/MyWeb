#pragma once

#ifndef WEB_COMMON_COMMON_H_
#define WEB_COMMON_COMMON_H_

#include <string>
#include <cstddef>
#include <vector>

namespace web_common
{

using SessionId = std::string;
using PackageBody = std::vector<std::byte>;

enum class SessionType : uint8_t
{
    UNKNOWN = 0,
    TCPSESSION,
    UDPSESSION
};

enum class TypePackage : uint8_t
{
    UNKNOWN = 0,
    MESSAGE,
    DATA,
    COMMAND
};

}

#endif