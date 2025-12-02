#include "base64.h"
#include <algorithm>
#include <cstddef>

namespace base64 {

// 标准Base64字符表
const char* const Base64::STANDARD_CHARSET = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// URL安全Base64字符表
const char* const Base64::URL_SAFE_CHARSET = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

// 标准反向索引表初始化
const int8_t* const Base64::STANDARD_REVERSE_TABLE = []() {
    static int8_t table[256];
    for (int i = 0; i < 256; ++i) {
        table[i] = -1;
    }
    for (int i = 0; i < 64; ++i) {
        table[static_cast<unsigned char>(STANDARD_CHARSET[i])] = static_cast<int8_t>(i);
    }
    // 等号作为填充字符
    table['='] = 0;
    return table;
}();

// URL安全反向索引表初始化
const int8_t* const Base64::URL_SAFE_REVERSE_TABLE = []() {
    static int8_t table[256];
    for (int i = 0; i < 256; ++i) {
        table[i] = -1;
    }
    for (int i = 0; i < 64; ++i) {
        table[static_cast<unsigned char>(URL_SAFE_CHARSET[i])] = static_cast<int8_t>(i);
    }
    // 等号作为填充字符
    table['='] = 0;
    return table;
}();

const char* Base64::get_charset(EncodeOption option) {
    switch (option) {
        case EncodeOption::Standard:
        case EncodeOption::UrlSafeNoPadding:
            return STANDARD_CHARSET;
        case EncodeOption::UrlSafe:
            return URL_SAFE_CHARSET;
        default:
            return STANDARD_CHARSET;
    }
}

const int8_t* Base64::get_reverse_table(bool url_safe) {
    return url_safe ? URL_SAFE_REVERSE_TABLE : STANDARD_REVERSE_TABLE;
}

std::string Base64::encode(const std::vector<uint8_t>& input, EncodeOption option) {
    if (input.empty()) {
        return {};
    }

    const char* charset = get_charset(option);
    const bool no_padding = (option == EncodeOption::UrlSafeNoPadding);

    // 计算输出长度
    const size_t input_len = input.size();
    const size_t output_len = ((input_len + 2) / 3) * 4;

    std::string output;
    output.reserve(output_len);

    size_t i = 0;
    // 处理完整的三个字节组
    while (i + 2 < input_len) {
        const uint32_t combined = (static_cast<uint32_t>(input[i]) << 16) |
                                    (static_cast<uint32_t>(input[i + 1]) << 8) |
                                     static_cast<uint32_t>(input[i + 2]);

        output.push_back(charset[(combined >> 18) & 0x3F]);
        output.push_back(charset[(combined >> 12) & 0x3F]);
        output.push_back(charset[(combined >> 6) & 0x3F]);
        output.push_back(charset[combined & 0x3F]);

        i += 3;
    }

    // 处理剩余的字节（1或2个字节）
    if (i < input_len) {
        uint32_t combined = static_cast<uint32_t>(input[i]) << 16;
        if (i + 1 < input_len) {
            combined |= static_cast<uint32_t>(input[i + 1]) << 8;
        }

        output.push_back(charset[(combined >> 18) & 0x3F]);
        output.push_back(charset[(combined >> 12) & 0x3F]);

        if (i + 1 < input_len) {
            output.push_back(charset[(combined >> 6) & 0x3F]);
        } else if (!no_padding) {
            output.push_back('=');
        }

        if (!no_padding) {
            output.push_back('=');
        }
    }

    return output;
}

std::vector<uint8_t> Base64::decode(const std::string& input, bool url_safe) {
    if (input.empty()) {
        return {};
    }

    const int8_t* reverse_table = get_reverse_table(url_safe);

    std::vector<uint8_t> output;
    output.reserve((input.size() / 4) * 3);

    uint32_t combined = 0;
    int bits_collected = 0;

    for (char c : input) {
        // 跳过空白字符
        if (std::isspace(static_cast<unsigned char>(c))) {
            continue;
        }

        const int8_t value = reverse_table[static_cast<unsigned char>(c)];
        if (value == -1) {
            throw DecodeError("Invalid character in Base64 input");
        }

        // 收集6位值
        combined = (combined << 6) | static_cast<uint32_t>(value);
        bits_collected += 6;

        // 当收集到24位时，输出三个字节
        if (bits_collected >= 8) {
            bits_collected -= 8;
            output.push_back(static_cast<uint8_t>((combined >> bits_collected) & 0xFF));
        }
    }

    // 移除由于填充字符导致的额外零值
    const size_t padding_count = std::count(input.begin(), input.end(), '=');
    if (padding_count > 0 && padding_count < 3) {
        const size_t expected_output_len = ((input.size() / 4) * 3) - padding_count;
        if (output.size() > expected_output_len) {
            output.resize(expected_output_len);
        }
    }

    return output;
}

bool Base64::encode_file(const std::string& input_file_path,
                            const std::string& output_file_path,
                            EncodeOption option,
                            size_t buffer_size) {
    std::ifstream input_file(input_file_path, std::ios::binary | std::ios::ate);
    if (!input_file.is_open()) {
        return false;
    }

    const size_t file_size = input_file.tellg();
    input_file.seekg(0, std::ios::beg);

    std::ofstream output_file(output_file_path, std::ios::out | std::ios::trunc);
    if (!output_file.is_open()) {
        return false;
    }

    std::vector<uint8_t> buffer(buffer_size);
    size_t bytes_read = 0;

    while (input_file.read(reinterpret_cast<char*>(buffer.data()), buffer_size)) {
        const std::string encoded = encode(buffer, option);
        output_file.write(encoded.data(), encoded.size());
        bytes_read += buffer_size;
    }

    // 处理剩余的字节
    const size_t remaining_bytes = input_file.gcount();
    if (remaining_bytes > 0) {
        buffer.resize(remaining_bytes);
        const std::string encoded = encode(buffer, option);
        output_file.write(encoded.data(), encoded.size());
    }

    input_file.close();
    output_file.close();

    return true;
}

bool Base64::decode_file(const std::string& input_file_path,
                            const std::string& output_file_path,
                            bool url_safe,
                            size_t buffer_size) {
    std::ifstream input_file(input_file_path, std::ios::in);
    if (!input_file.is_open()) {
        return false;
    }

    std::ofstream output_file(output_file_path, std::ios::binary | std::ios::trunc);
    if (!output_file.is_open()) {
        return false;
    }

    // Base64解码的输入缓冲区应该是4的倍数
    const size_t base64_buffer_size = ((buffer_size + 3) / 4) * 4;
    std::string buffer(base64_buffer_size, '\0');
    size_t bytes_read = 0;

    try {
        while (input_file.read(&buffer[0], base64_buffer_size)) {
            const std::vector<uint8_t> decoded = decode(buffer, url_safe);
            output_file.write(reinterpret_cast<const char*>(decoded.data()), decoded.size());
            bytes_read += base64_buffer_size;
        }

        // 处理剩余的字节
        const size_t remaining_bytes = input_file.gcount();
        if (remaining_bytes > 0) {
            buffer.resize(remaining_bytes);
            const std::vector<uint8_t> decoded = decode(buffer, url_safe);
            output_file.write(reinterpret_cast<const char*>(decoded.data()), decoded.size());
        }
    } catch (const DecodeError&) {
        input_file.close();
        output_file.close();
        return false;
    }

    input_file.close();
    output_file.close();

    return true;
}

} // namespace base64
