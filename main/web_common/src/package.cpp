#include <web_common/package.h>

#include <web_common/error.h>

#include <boost/crc.hpp>

#ifdef _WIN32
    #include <winsock2.h>
#else
    #include <arpa/inet.h>
#endif

namespace web_common
{

PackageHeader& Package::GetHeader() noexcept { return header_; }

const PackageHeader& Package::GetHeader() const noexcept { return header_; }

const PackageBody& Package::GetBuffer() const noexcept { return buffer_; }

void Package::SetHeader(const PackageHeader& h)
{
    header_ = h;
}

void Package::UpdateCrc() 
{
    boost::crc_32_type result;
    result.process_bytes(buffer_.data(), buffer_.size());
    header_.crc32 = result.checksum();
}
bool Package::VerifyCrc() const 
{
    boost::crc_32_type result;
    result.process_bytes(buffer_.data(), buffer_.size());
    return result.checksum() == header_.crc32;
}

int32_t Package::SetBody(std::string_view text, TypePackage type) 
{
    size_t textSize = text.size();

    if(textSize > MAX_BODY_SIZE)
    {
        return return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY;
    }

    header_.type = type;
    header_.body_size = static_cast<uint32_t>(textSize);

    buffer_.assign(reinterpret_cast<const std::byte*>(text.data()), 
                   reinterpret_cast<const std::byte*>(text.data()) + textSize);
    
    UpdateCrc();
    return return_code::ErrorType::OK;
}

int32_t Package::SetBody(const PackageBody& data, TypePackage type) 
{
    if(data.size() > MAX_BODY_SIZE) 
    {
        return return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY;
    }

    header_.type = type;
    header_.body_size = static_cast<uint32_t>(data.size());
    
    buffer_ = std::move(data);
    
    UpdateCrc();
    return return_code::ErrorType::OK;
}

void Package::Serialize(PackageBody& out) const
{
    out.clear();

    uint16_t magic_net = htons(header_.magic);
    uint8_t version_net = header_.version;
    uint8_t type_net = static_cast<uint8_t>(header_.type);
    uint32_t packet_id_net = htonl(header_.packet_id);
    uint32_t body_size_net = htonl(header_.body_size);
    uint32_t crc32_net = htonl(header_.crc32);

    out.reserve(17 + buffer_.size());

    auto append_net_field = [&](const void* field_ptr, size_t size) 
    {
        const std::byte* byte_ptr = reinterpret_cast<const std::byte*>(field_ptr);
        out.insert(out.end(), byte_ptr, byte_ptr + size);
    };

    append_net_field(&magic_net, sizeof(magic_net));
    out.push_back(static_cast<std::byte>(version_net));
    out.push_back(static_cast<std::byte>(type_net));
    append_net_field(&packet_id_net, sizeof(packet_id_net));
    append_net_field(&body_size_net, sizeof(body_size_net));
    append_net_field(&crc32_net, sizeof(crc32_net));

    out.insert(out.end(), buffer_.begin(), buffer_.end());
}

int32_t Package::DeserializeHeader(const std::byte* data, size_t size) 
{
    const size_t header_size = sizeof(uint16_t) + sizeof(uint8_t) + sizeof(uint8_t) +
                               sizeof(uint32_t) + sizeof(uint32_t) + sizeof(uint32_t);
    if (size < header_size) 
    {
        return return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE;
    }

    const std::byte* ptr = data;

    uint16_t magic_net;
    std::memcpy(&magic_net, ptr, sizeof(magic_net));
    uint16_t magic = ntohs(magic_net);
    ptr += sizeof(magic_net);

    uint8_t version = *reinterpret_cast<const uint8_t*>(ptr);
    ptr += 1;

    if (magic != 0x55AA || version != 1) 
    {
        return return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN;
    }

    header_.magic = magic;
    header_.version = version;

    header_.type = static_cast<TypePackage>(*reinterpret_cast<const uint8_t*>(ptr));
    ptr += 1;

    uint32_t packet_id_net;
    std::memcpy(&packet_id_net, ptr, sizeof(packet_id_net));
    header_.packet_id = ntohl(packet_id_net);
    ptr += sizeof(packet_id_net);

    uint32_t body_size_net;
    std::memcpy(&body_size_net, ptr, sizeof(body_size_net));
    header_.body_size = ntohl(body_size_net);
    ptr += sizeof(body_size_net);

    uint32_t crc32_net;
    std::memcpy(&crc32_net, ptr, sizeof(crc32_net));
    header_.crc32 = ntohl(crc32_net);

    return return_code::ErrorType::OK;
}

}