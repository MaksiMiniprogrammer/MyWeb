#include <gtest/gtest.h>
#include <web_common/package.h>
#include <web_common/error.h>

#include <cstring>
#include <string>
#include <vector>
#ifdef _WIN32
    #include <winsock2.h>
#else
    #include <arpa/inet.h>
#endif
using namespace web_common;

class PackageTest : public ::testing::Test 
{
protected:
    void SetUp() override 
    {}

    PackageBody StringToBody(const std::string& str) 
    {
        PackageBody body;
        body.reserve(str.size());
        for (char c : str) 
        {
            body.push_back(static_cast<std::byte>(c));
        }
        return body;
    }

    std::string BodyToString(const PackageBody& body) 
    {
        std::string result;
        result.reserve(body.size());
        for (std::byte b : body)
        {
            result.push_back(static_cast<char>(b));
        }
        return result;
    }
};

TEST_F(PackageTest, DefaultConstructor) 
{
    Package pkg;
    PackageHeader hdr = pkg.GetHeader();
    EXPECT_EQ(hdr.magic, 0x55AA);
    EXPECT_EQ(hdr.version, 1);
    EXPECT_EQ(hdr.type, TypePackage::UNKNOWN);
    EXPECT_EQ(hdr.packet_id, 0);
    EXPECT_EQ(hdr.body_size, 0);
    EXPECT_EQ(hdr.crc32, 0);
    EXPECT_TRUE(pkg.GetBuffer().empty());
}

TEST_F(PackageTest, SetHeader) 
{
    Package pkg;
    PackageHeader newHdr;
    newHdr.magic = 0x1234;
    newHdr.version = 2;
    newHdr.type = TypePackage::DATA;
    newHdr.packet_id = 42;
    newHdr.body_size = 100;
    newHdr.crc32 = 0xDEADBEEF;

    pkg.SetHeader(newHdr);
    PackageHeader got = pkg.GetHeader();
    EXPECT_EQ(got.magic, newHdr.magic);
    EXPECT_EQ(got.version, newHdr.version);
    EXPECT_EQ(got.type, newHdr.type);
    EXPECT_EQ(got.packet_id, newHdr.packet_id);
    EXPECT_EQ(got.body_size, newHdr.body_size);
    EXPECT_EQ(got.crc32, newHdr.crc32);
}

TEST_F(PackageTest, SetBodyStringViewValid) 
{
    Package pkg;
    std::string text = "Hello, World!";
    int32_t ret = pkg.SetBody(text, TypePackage::DATA);
    EXPECT_EQ(ret, return_code::ErrorType::OK);

    PackageHeader hdr = pkg.GetHeader();
    EXPECT_EQ(hdr.type, TypePackage::DATA);
    EXPECT_EQ(hdr.body_size, text.size());

    const PackageBody& body = pkg.GetBuffer();
    EXPECT_EQ(body.size(), text.size());
    EXPECT_EQ(BodyToString(body), text);

    EXPECT_TRUE(pkg.VerifyCrc());
}

TEST_F(PackageTest, SetBodyStringViewTooLarge) 
{
    Package pkg;
    std::string large(Package::MAX_BODY_SIZE + 1, 'x');
    int32_t ret = pkg.SetBody(large, TypePackage::DATA);
    EXPECT_EQ(ret, return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    EXPECT_EQ(pkg.GetHeader().body_size, 0);
    EXPECT_TRUE(pkg.GetBuffer().empty());
}

TEST_F(PackageTest, SetBodyDataValid) 
{
    Package pkg;
    PackageBody data = StringToBody("Test data");
    int32_t ret = pkg.SetBody(data, TypePackage::COMMAND);
    EXPECT_EQ(ret, return_code::ErrorType::OK);

    PackageHeader hdr = pkg.GetHeader();
    EXPECT_EQ(hdr.type, TypePackage::COMMAND);
    EXPECT_EQ(hdr.body_size, data.size());

    const PackageBody& body = pkg.GetBuffer();
    EXPECT_EQ(body, data);
    EXPECT_TRUE(pkg.VerifyCrc());
}

TEST_F(PackageTest, SetBodyDataTooLarge) 
{
    Package pkg;
    PackageBody large(Package::MAX_BODY_SIZE + 1, std::byte{0});
    int32_t ret = pkg.SetBody(large, TypePackage::DATA);
    EXPECT_EQ(ret, return_code::ErrorType::ERROR_PACKAGE_SIZE_BODY);
    EXPECT_EQ(pkg.GetHeader().body_size, 0);
    EXPECT_TRUE(pkg.GetBuffer().empty());
}

TEST_F(PackageTest, VerifyCrcAfterModification) 
{
    Package pkg;
    pkg.SetBody("Hello", TypePackage::DATA);
    EXPECT_TRUE(pkg.VerifyCrc());

    PackageBody& body = const_cast<PackageBody&>(pkg.GetBuffer());
    body[0] = static_cast<std::byte>('J');
    EXPECT_FALSE(pkg.VerifyCrc());
}

TEST_F(PackageTest, Serialize) 
{
    Package pkg;
    pkg.SetBody("Test", TypePackage::DATA);
    pkg.GetHeader().packet_id = 0x12345678;

    PackageBody serialized;
    pkg.Serialize(serialized);

    EXPECT_EQ(serialized.size(), 16 + 4);

    Package pkg2;
    int32_t ret = pkg2.DeserializeHeader(serialized.data(), serialized.size());
    EXPECT_EQ(ret, return_code::ErrorType::OK);

    PackageHeader hdr1 = pkg.GetHeader();
    PackageHeader hdr2 = pkg2.GetHeader();
    EXPECT_EQ(hdr2.magic, hdr1.magic);
    EXPECT_EQ(hdr2.version, hdr1.version);
    EXPECT_EQ(hdr2.type, hdr1.type);
    EXPECT_EQ(hdr2.packet_id, hdr1.packet_id);
    EXPECT_EQ(hdr2.body_size, hdr1.body_size);
    EXPECT_EQ(hdr2.crc32, hdr1.crc32);
}

TEST_F(PackageTest, DeserializeHeaderValid) 
{
    PackageHeader hdr;
    hdr.magic = 0x55AA;
    hdr.version = 1;
    hdr.type = TypePackage::DATA;
    hdr.packet_id = 0x01020304;
    hdr.body_size = 100;
    hdr.crc32 = 0x11223344;

    PackageBody raw;
    auto append_net = [&](const void* data, size_t size) 
    {
        const std::byte* ptr = reinterpret_cast<const std::byte*>(data);
        raw.insert(raw.end(), ptr, ptr + size);
    };

    uint16_t magic_net = htons(hdr.magic);
    uint8_t version_net = hdr.version;
    uint8_t type_net = static_cast<uint8_t>(hdr.type);
    uint32_t packet_id_net = htonl(hdr.packet_id);
    uint32_t body_size_net = htonl(hdr.body_size);
    uint32_t crc32_net = htonl(hdr.crc32);

    append_net(&magic_net, sizeof(magic_net));
    raw.push_back(static_cast<std::byte>(version_net));
    raw.push_back(static_cast<std::byte>(type_net));
    append_net(&packet_id_net, sizeof(packet_id_net));
    append_net(&body_size_net, sizeof(body_size_net));
    append_net(&crc32_net, sizeof(crc32_net));

    Package pkg;
    int32_t ret = pkg.DeserializeHeader(raw.data(), raw.size());
    EXPECT_EQ(ret, return_code::ErrorType::OK);

    PackageHeader got = pkg.GetHeader();
    EXPECT_EQ(got.magic, hdr.magic);
    EXPECT_EQ(got.version, hdr.version);
    EXPECT_EQ(got.type, hdr.type);
    EXPECT_EQ(got.packet_id, hdr.packet_id);
    EXPECT_EQ(got.body_size, hdr.body_size);
    EXPECT_EQ(got.crc32, hdr.crc32);
}

TEST_F(PackageTest, DeserializeHeaderInsufficientSize) 
{
    Package pkg;
    std::byte data[15] = {};
    int32_t ret = pkg.DeserializeHeader(data, sizeof(data));
    EXPECT_EQ(ret, return_code::ErrorType::ERROR_PACKAGE_DSR_SIZE);
}

TEST_F(PackageTest, DeserializeHeaderInvalidMagic) 
{
    Package pkg;
    PackageBody raw;
    uint16_t magic_net = htons(0x1234);
    uint8_t version = 1;
    uint8_t type = static_cast<uint8_t>(TypePackage::DATA);
    uint32_t packet_id_net = htonl(0);
    uint32_t body_size_net = htonl(0);
    uint32_t crc32_net = htonl(0);

    auto append = [&](const void* data, size_t size) {
        const std::byte* ptr = reinterpret_cast<const std::byte*>(data);
        raw.insert(raw.end(), ptr, ptr + size);
    };

    append(&magic_net, sizeof(magic_net));
    raw.push_back(static_cast<std::byte>(version));
    raw.push_back(static_cast<std::byte>(type));
    append(&packet_id_net, sizeof(packet_id_net));
    append(&body_size_net, sizeof(body_size_net));
    append(&crc32_net, sizeof(crc32_net));

    int32_t ret = pkg.DeserializeHeader(raw.data(), raw.size());
    EXPECT_EQ(ret, return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
}

TEST_F(PackageTest, DeserializeHeaderInvalidVersion) 
{
    Package pkg;
    PackageBody raw;
    uint16_t magic_net = htons(0x55AA);
    uint8_t version = 2;
    uint8_t type = static_cast<uint8_t>(TypePackage::DATA);
    uint32_t packet_id_net = htonl(0);
    uint32_t body_size_net = htonl(0);
    uint32_t crc32_net = htonl(0);

    auto append = [&](const void* data, size_t size) 
    {
        const std::byte* ptr = reinterpret_cast<const std::byte*>(data);
        raw.insert(raw.end(), ptr, ptr + size);
    };

    append(&magic_net, sizeof(magic_net));
    raw.push_back(static_cast<std::byte>(version));
    raw.push_back(static_cast<std::byte>(type));
    append(&packet_id_net, sizeof(packet_id_net));
    append(&body_size_net, sizeof(body_size_net));
    append(&crc32_net, sizeof(crc32_net));

    int32_t ret = pkg.DeserializeHeader(raw.data(), raw.size());
    EXPECT_EQ(ret, return_code::ErrorType::ERROR_PACKAGE_DSR_UNKNOWN);
}

TEST_F(PackageTest, SerializeDeserializeRoundtrip) 
{
    Package pkg1;
    pkg1.SetBody("Roundtrip test", TypePackage::COMMAND);
    pkg1.GetHeader().packet_id = 999;

    PackageBody serialized;
    pkg1.Serialize(serialized);

    Package pkg2;
    int32_t ret = pkg2.DeserializeHeader(serialized.data(), serialized.size());
    EXPECT_EQ(ret, return_code::ErrorType::OK);

    // Compare headers
    PackageHeader h1 = pkg1.GetHeader();
    PackageHeader h2 = pkg2.GetHeader();
    EXPECT_EQ(h2.magic, h1.magic);
    EXPECT_EQ(h2.version, h1.version);
    EXPECT_EQ(h2.type, h1.type);
    EXPECT_EQ(h2.packet_id, h1.packet_id);
    EXPECT_EQ(h2.body_size, h1.body_size);
    EXPECT_EQ(h2.crc32, h1.crc32);

    // Body is not deserialized by DeserializeHeader, so we only check that body_size matches
    EXPECT_EQ(pkg2.GetHeader().body_size, pkg1.GetHeader().body_size);
}