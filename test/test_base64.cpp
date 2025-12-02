#include "base64.h"
#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <fstream>

using namespace base64;

// 测试数据
const std::vector<uint8_t> TEST_DATA_EMPTY;
const std::vector<uint8_t> TEST_DATA_1 = {0x1A};
const std::vector<uint8_t> TEST_DATA_2 = {0x1A, 0x2B};
const std::vector<uint8_t> TEST_DATA_3 = {0x1A, 0x2B, 0x3C};
const std::vector<uint8_t> TEST_DATA_4 = {0x1A, 0x2B, 0x3C, 0x4D};
const std::vector<uint8_t> TEST_DATA_5 = {0x1A, 0x2B, 0x3C, 0x4D, 0x5E};
const std::vector<uint8_t> TEST_DATA_6 = {0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x6F};

// 标准Base64编码预期结果
const std::string EXPECTED_STANDARD_EMPTY = "";
const std::string EXPECTED_STANDARD_1 = "Gg==";
const std::string EXPECTED_STANDARD_2 = "Gq8=";
const std::string EXPECTED_STANDARD_3 = "Gq88";
const std::string EXPECTED_STANDARD_4 = "Gq88TQ==";
const std::string EXPECTED_STANDARD_5 = "Gq88TXP=";
const std::string EXPECTED_STANDARD_6 = "Gq88TXPv";

// URL安全Base64编码预期结果
const std::string EXPECTED_URLSAFE_EMPTY = "";
const std::string EXPECTED_URLSAFE_1 = "Gg==";
const std::string EXPECTED_URLSAFE_2 = "Gq8=";
const std::string EXPECTED_URLSAFE_3 = "Gq88";
const std::string EXPECTED_URLSAFE_4 = "Gq88TQ==";
const std::string EXPECTED_URLSAFE_5 = "Gq88TXP=";
const std::string EXPECTED_URLSAFE_6 = "Gq88TXPv";

// URL安全无填充Base64编码预期结果
const std::string EXPECTED_URLSAFE_NOPADDING_EMPTY = "";
const std::string EXPECTED_URLSAFE_NOPADDING_1 = "Gg";
const std::string EXPECTED_URLSAFE_NOPADDING_2 = "Gq8";
const std::string EXPECTED_URLSAFE_NOPADDING_3 = "Gq88";
const std::string EXPECTED_URLSAFE_NOPADDING_4 = "Gq88TQ";
const std::string EXPECTED_URLSAFE_NOPADDING_5 = "Gq88TXP";
const std::string EXPECTED_URLSAFE_NOPADDING_6 = "Gq88TXPv";

// 标准编码测试
TEST(Base64EncodeTest, StandardEncode) {
    EXPECT_EQ(Base64::encode(TEST_DATA_EMPTY, EncodeOption::Standard), EXPECTED_STANDARD_EMPTY);
    EXPECT_EQ(Base64::encode(TEST_DATA_1, EncodeOption::Standard), EXPECTED_STANDARD_1);
    EXPECT_EQ(Base64::encode(TEST_DATA_2, EncodeOption::Standard), EXPECTED_STANDARD_2);
    EXPECT_EQ(Base64::encode(TEST_DATA_3, EncodeOption::Standard), EXPECTED_STANDARD_3);
    EXPECT_EQ(Base64::encode(TEST_DATA_4, EncodeOption::Standard), EXPECTED_STANDARD_4);
    EXPECT_EQ(Base64::encode(TEST_DATA_5, EncodeOption::Standard), EXPECTED_STANDARD_5);
    EXPECT_EQ(Base64::encode(TEST_DATA_6, EncodeOption::Standard), EXPECTED_STANDARD_6);
}

// URL安全编码测试
TEST(Base64EncodeTest, UrlSafeEncode) {
    EXPECT_EQ(Base64::encode(TEST_DATA_EMPTY, EncodeOption::UrlSafe), EXPECTED_URLSAFE_EMPTY);
    EXPECT_EQ(Base64::encode(TEST_DATA_1, EncodeOption::UrlSafe), EXPECTED_URLSAFE_1);
    EXPECT_EQ(Base64::encode(TEST_DATA_2, EncodeOption::UrlSafe), EXPECTED_URLSAFE_2);
    EXPECT_EQ(Base64::encode(TEST_DATA_3, EncodeOption::UrlSafe), EXPECTED_URLSAFE_3);
    EXPECT_EQ(Base64::encode(TEST_DATA_4, EncodeOption::UrlSafe), EXPECTED_URLSAFE_4);
    EXPECT_EQ(Base64::encode(TEST_DATA_5, EncodeOption::UrlSafe), EXPECTED_URLSAFE_5);
    EXPECT_EQ(Base64::encode(TEST_DATA_6, EncodeOption::UrlSafe), EXPECTED_URLSAFE_6);
}

// URL安全无填充编码测试
TEST(Base64EncodeTest, UrlSafeNoPaddingEncode) {
    EXPECT_EQ(Base64::encode(TEST_DATA_EMPTY, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_EMPTY);
    EXPECT_EQ(Base64::encode(TEST_DATA_1, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_1);
    EXPECT_EQ(Base64::encode(TEST_DATA_2, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_2);
    EXPECT_EQ(Base64::encode(TEST_DATA_3, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_3);
    EXPECT_EQ(Base64::encode(TEST_DATA_4, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_4);
    EXPECT_EQ(Base64::encode(TEST_DATA_5, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_5);
    EXPECT_EQ(Base64::encode(TEST_DATA_6, EncodeOption::UrlSafeNoPadding), EXPECTED_URLSAFE_NOPADDING_6);
}

// 标准解码测试
TEST(Base64DecodeTest, StandardDecode) {
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_EMPTY, false), TEST_DATA_EMPTY);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_1, false), TEST_DATA_1);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_2, false), TEST_DATA_2);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_3, false), TEST_DATA_3);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_4, false), TEST_DATA_4);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_5, false), TEST_DATA_5);
    EXPECT_EQ(Base64::decode(EXPECTED_STANDARD_6, false), TEST_DATA_6);
}

// URL安全解码测试
TEST(Base64DecodeTest, UrlSafeDecode) {
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_EMPTY, true), TEST_DATA_EMPTY);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_1, true), TEST_DATA_1);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_2, true), TEST_DATA_2);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_3, true), TEST_DATA_3);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_4, true), TEST_DATA_4);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_5, true), TEST_DATA_5);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_6, true), TEST_DATA_6);
}

// URL安全无填充解码测试
TEST(Base64DecodeTest, UrlSafeNoPaddingDecode) {
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_EMPTY, true), TEST_DATA_EMPTY);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_1, true), TEST_DATA_1);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_2, true), TEST_DATA_2);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_3, true), TEST_DATA_3);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_4, true), TEST_DATA_4);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_5, true), TEST_DATA_5);
    EXPECT_EQ(Base64::decode(EXPECTED_URLSAFE_NOPADDING_6, true), TEST_DATA_6);
}

// 解码错误测试
TEST(Base64DecodeTest, DecodeError) {
    // 包含非法字符
    EXPECT_THROW(Base64::decode("Gq88#TXPv", false), DecodeError);
    // URL安全模式包含非法字符
    EXPECT_THROW(Base64::decode("Gq88#TXPv", true), DecodeError);
}

// 空白字符处理测试
TEST(Base64DecodeTest, WhitespaceHandling) {
    // 包含空格、换行符和制表符
    std::string input_with_whitespace = "Gq8 8\nT\tXPv";
    EXPECT_EQ(Base64::decode(input_with_whitespace, false), TEST_DATA_6);
}

// 示例程序测试
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
