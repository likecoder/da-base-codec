#include "base64.h"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

void test_basic_encode_decode() {
    cout << "=== 基础编解码测试 ===" << endl;

    // 测试空输入
    vector<uint8_t> empty_input;
    string empty_encoded = Base64::encode(empty_input);
    if (empty_encoded.empty()) {
        cout << "✓ 空输入测试通过" << endl;
    } else {
        cout << "✗ 空输入测试失败" << endl;
    }

    // 测试普通字符串
    const char* test_str = "Hello, Base64!";
    vector<uint8_t> test_input(reinterpret_cast<const uint8_t*>(test_str), reinterpret_cast<const uint8_t*>(test_str) + strlen(test_str));
    
    string encoded = Base64::encode(test_input);
    cout << "原始字符串: " << test_str << endl;
    cout << "编码结果: " << encoded << endl;

    try {
        vector<uint8_t> decoded = Base64::decode(encoded);
        string decoded_str(reinterpret_cast<const char*>(decoded.data()), decoded.size());
        cout << "解码结果: " << decoded_str << endl;

        if (decoded_str == test_str) {
            cout << "✓ 普通字符串编解码测试通过" << endl;
        } else {
            cout << "✗ 普通字符串编解码测试失败" << endl;
        }
    } catch (const exception& e) {
        cout << "✗ 解码失败: " << e.what() << endl;
    }

    cout << endl;
}

void test_url_safe_mode() {
    cout << "=== URL安全模式测试 ===" << endl;

    vector<uint8_t> test_input = {0x00, 0xff, 0x7f, 0x80};
    
    // 标准模式
    string standard_encoded = Base64::encode(test_input, Base64::Mode::STANDARD);
    cout << "标准模式编码: " << standard_encoded << endl;

    // URL安全模式
    string url_encoded = Base64::encode(test_input, Base64::Mode::URL_SAFE);
    cout << "URL安全编码: " << url_encoded << endl;

    // 省略填充字符
    string url_encoded_no_padding = Base64::encode(test_input, Base64::Mode::URL_SAFE, true);
    cout << "URL安全编码(无填充): " << url_encoded_no_padding << endl;

    try {
        vector<uint8_t> decoded1 = Base64::decode(standard_encoded, Base64::Mode::STANDARD);
        vector<uint8_t> decoded2 = Base64::decode(url_encoded, Base64::Mode::URL_SAFE);
        vector<uint8_t> decoded3 = Base64::decode(url_encoded_no_padding, Base64::Mode::URL_SAFE);

        bool all_ok = true;
        if (decoded1 != test_input) all_ok = false;
        if (decoded2 != test_input) all_ok = false;
        if (decoded3 != test_input) all_ok = false;

        if (all_ok) {
            cout << "✓ URL安全模式编解码测试通过" << endl;
        } else {
            cout << "✗ URL安全模式编解码测试失败" << endl;
            cout << "  decoded1 size: " << decoded1.size() << endl;
            cout << "  decoded2 size: " << decoded2.size() << endl;
            cout << "  decoded3 size: " << decoded3.size() << endl;
        }
    } catch (const exception& e) {
        cout << "✗ 解码失败: " << e.what() << endl;
    }

    cout << endl;
}

void test_padding_cases() {
    cout << "=== 补位测试 ===" << endl;

    // 1字节输入
    vector<uint8_t> input1 = {0x12};
    string encoded1 = Base64::encode(input1);
    cout << "1字节输入编码结果: " << encoded1 << endl;
    
    // 2字节输入
    vector<uint8_t> input2 = {0x12, 0x34};
    string encoded2 = Base64::encode(input2);
    cout << "2字节输入编码结果: " << encoded2 << endl;
    
    // 3字节输入
    vector<uint8_t> input3 = {0x12, 0x34, 0x56};
    string encoded3 = Base64::encode(input3);
    cout << "3字节输入编码结果: " << encoded3 << endl;

    try {
        vector<uint8_t> decoded1 = Base64::decode(encoded1);
        vector<uint8_t> decoded2 = Base64::decode(encoded2);
        vector<uint8_t> decoded3 = Base64::decode(encoded3);

        bool ok1 = (decoded1 == input1);
        bool ok2 = (decoded2 == input2);
        bool ok3 = (decoded3 == input3);

        if (ok1 && ok2 && ok3) {
            cout << "✓ 补位测试通过" << endl;
        } else {
            cout << "✗ 补位测试失败" << endl;
            if (!ok1) cout << "  1字节解码失败" << endl;
            if (!ok2) cout << "  2字节解码失败" << endl;
            if (!ok3) cout << "  3字节解码失败" << endl;
        }
    } catch (const exception& e) {
        cout << "✗ 解码失败: " << e.what() << endl;
    }

    cout << endl;
}

void test_error_handling() {
    cout << "=== 错误处理测试 ===" << endl;

    // 测试非法字符
    const char* invalid_str = "SGVsbG8gYmFzZTY0IQ==\x00";
    try {
        Base64::decode(invalid_str);
        cout << "✗ 非法字符测试失败" << endl;
    } catch (const exception& e) {
        cout << "✓ 非法字符测试通过: " << e.what() << endl;
    }

    // 测试格式错误
    const char* bad_format_str = "SGVsbG8gYmFzZTY0I";
    try {
        Base64::decode(bad_format_str);
        cout << "✗ 格式错误测试失败" << endl;
    } catch (const exception& e) {
        cout << "✓ 格式错误测试通过: " << e.what() << endl;
    }

    cout << endl;
}

void test_file_processing() {
    cout << "=== 文件处理测试 ===" << endl;

    // 创建测试二进制文件
    ofstream test_file("test.bin", ios::binary);
    const char* test_str = "Base64 File Processing Test";
    uint8_t extra_data[] = {0x00, 0xff, 0x7f, 0x80};
    test_file.write(test_str, strlen(test_str));
    test_file.write(reinterpret_cast<const char*>(extra_data), sizeof(extra_data));
    test_file.close();

    // 编码文件
    bool encode_success = Base64::encode_file("test.bin", "test.b64");
    if (encode_success) {
        cout << "✓ 文件编码成功" << endl;
    } else {
        cout << "✗ 文件编码失败" << endl;
        return;
    }

    // 解码文件
    bool decode_success = Base64::decode_file("test.b64", "test_decoded.bin");
    if (decode_success) {
        cout << "✓ 文件解码成功" << endl;
    } else {
        cout << "✗ 文件解码失败" << endl;
        return;
    }

    // 验证文件一致性
    ifstream original("test.bin", ios::binary | ios::ate);
    ifstream decoded("test_decoded.bin", ios::binary | ios::ate);

    if (original.tellg() == decoded.tellg()) {
        original.seekg(0, ios::beg);
        decoded.seekg(0, ios::beg);

        vector<char> orig_data(original.tellg());
        vector<char> dec_data(decoded.tellg());

        original.read(orig_data.data(), orig_data.size());
        decoded.read(dec_data.data(), dec_data.size());

        if (orig_data == dec_data) {
            cout << "✓ 文件内容一致" << endl;
        } else {
            cout << "✗ 文件内容不一致" << endl;
        }
    } else {
        cout << "✗ 文件大小不一致" << endl;
    }

    original.close();
    decoded.close();

    cout << endl;
}

int main() {
    cout << "Base64 编解码库测试程序" << endl;
    cout << "=====================" << endl << endl;

    test_basic_encode_decode();
    test_url_safe_mode();
    test_padding_cases();
    test_error_handling();
    test_file_processing();

    cout << "所有测试完成!" << endl;
    return 0;
}
