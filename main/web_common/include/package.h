#pragma once

#ifndef WEB_COMMON_PACKAGE_H_
#define WEB_COMMON_PACKAGE_H_

#include <cstdint>
#include <web_common/common.h>

namespace web_common
{

#pragma pack(push, 1)
struct PackageHeader 
{
    uint16_t magic = 0x55AA;
    uint8_t  version = 1;
    TypePackage type = TypePackage::UNKNOWN;
    uint32_t packet_id = 0;
    uint32_t body_size = 0;
    uint32_t crc32 = 0;
};
#pragma pack(pop)

class Package
{
private:
    void UpdateCrc();

public:
    static constexpr uint32_t MAX_BODY_SIZE = 65536;

    Package() = default;
    
    bool VerifyCrc() const;

    PackageHeader& GetHeader() noexcept;

    const PackageHeader& GetHeader() const noexcept;

    const PackageBody& GetBuffer() const noexcept;

    void SetHeader(const PackageHeader& h);

    int32_t SetBody(std::string_view text, TypePackage type);

    int32_t SetBody(const PackageBody& data, TypePackage type);

    void Serialize(PackageBody& out) const;
    
    int32_t DeserializeHeader(const std::byte* data, size_t size);

private:
    PackageHeader header_;
    PackageBody buffer_;
};

} // namespace web_common

#endif
