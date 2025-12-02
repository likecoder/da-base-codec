#include <base64/base64.h>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>

// 测试标准Base64编码解码
void test_standard_base64() {
    std::cout << "Testing Standard Base64...\n";
    
    // 测试空数据
    std::vector<uint8_t> empty_data;
    std::string encoded = base64::Base64::encode(empty_data);
    assert(encoded.empty());
    std::vector<uint8_t> decoded = base64::Base64::decode(encoded);
    assert(decoded.empty());
    
    // 测试1字节
    std::vector<uint8_t> data1 = {0x01};
    encoded = base64::Base64::encode(data1);
    assert(encoded == "AQ==");
    decoded = base64::Base64::decode(encoded);
    assert(decoded == data1);
    
    // 测试2字节
    std::vector<uint8_t> data2 = {0x01, 0x02};
    encoded = base64::Base64::encode(data2);
    assert(encoded == "AQI=");
    decoded = base64::Base64::decode(encoded);
    assert(decoded == data2);
    
    // 测试3字节
    std::vector<uint8_t> data3 = {0x01, 0x02, 0x03};
    encoded = base64::Base64::encode(data3);
    assert(encoded == "AQID");
    decoded = base64::Base64::decode(encoded);
    assert(decoded == data3);
    
    // 测试多字节数据
    std::string test_str = "Hello, World!";
    std::vector<uint8_t> test_data(test_str.begin(), test_str.end());
    encoded = base64::Base64::encode(test_data);
    assert(encoded == "SGVsbG8sIFdvcmxkIQ==");
    decoded = base64::Base64::decode(encoded);
    std::string decoded_str(decoded.begin(), decoded.end());
    assert(decoded_str == test_str);
    
    std::cout << "Standard Base64 tests passed!\n";
}

// 测试URL安全Base64编码解码
void test_url_safe_base64() {
    std::cout << "Testing URL-Safe Base64...\n";
    
    // 测试包含特殊字符的数据
    std::vector<uint8_t> data = {0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00};
    
    // 标准编码
    std::string standard_encoded = base64::Base64::encode(data);
    // 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00 的正确Base64编码是 "////////"
    assert(standard_encoded == "////////");
    
    // URL安全编码
    std::string url_safe_encoded = base64::Base64::encode(data, base64::Options::URL_SAFE);
    assert(url_safe_encoded == "________");
    
    // URL安全编码无填充
    std::string url_safe_no_padding = base64::Base64::encode(data, 
        base64::Options::URL_SAFE | base64::Options::NO_PADDING);
    assert(url_safe_no_padding == "________");
    
    // 解码URL安全数据
    std::vector<uint8_t> decoded = base64::Base64::decode(url_safe_encoded);
    assert(decoded == data);
    
    decoded = base64::Base64::decode(url_safe_no_padding, base64::Options::NO_PADDING);
    assert(decoded == data);
    
    std::cout << "URL-Safe Base64 tests passed!\n";
}

// 测试空白字符忽略
void test_ignore_whitespace() {
    std::cout << "Testing Whitespace Handling...\n";
    
    std::string encoded_with_whitespace = 
        "SG\nVsb\r\tG8\n\n, I\nFdv\r\tcmxkI\rQ==";
    
    std::vector<uint8_t> decoded = base64::Base64::decode(encoded_with_whitespace);
    std::string decoded_str(decoded.begin(), decoded.end());
    assert(decoded_str == "Hello, World!");
    
    std::cout << "Whitespace handling tests passed!\n";
}

// 测试错误处理
void test_error_handling() {
    std::cout << "Testing Error Handling...\n";
    
    // 无效字符
    try {
        base64::Base64::decode("Invalid!Data");
        assert(false && "Should have thrown for invalid characters");
    } catch (const base64::Base64Exception& e) {
        // 预期异常
    }
    
    // 无效长度
    try {
        base64::Base64::decode("Invalid");
        assert(false && "Should have thrown for invalid length");
    } catch (const base64::Base64Exception& e) {
        // 预期异常
    }
    
    std::cout << "Error handling tests passed!\n";
}

// 测试大型数据
void test_large_data() {
    std::cout << "Testing Large Data...\n";
    
    // 创建1KB随机数据
    const size_t size = 1024;
    std::vector<uint8_t> data(size);
    for (size_t i = 0; i < size; ++i) {
        data[i] = static_cast<uint8_t>(i % 256);
    }
    
    std::string encoded = base64::Base64::encode(data);
    std::vector<uint8_t> decoded = base64::Base64::decode(encoded);
    assert(decoded == data);
    
    std::cout << "Large data tests passed!\n";
}

int main() {
    try {
        test_standard_base64();
        test_url_safe_base64();
        test_ignore_whitespace();
        test_error_handling();
        test_large_data();
        
        std::cout << "\nAll tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }
}