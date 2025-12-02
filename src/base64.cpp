#include <base64/base64.h>
#include <fstream>
#include <iostream>

namespace base64 {

// 标准Base64编码表
const char* const Base64::STANDARD_ENCODE_TABLE = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// URL安全Base64编码表
const char* const Base64::URL_SAFE_ENCODE_TABLE = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

// 解码表初始化
const unsigned char Base64::DECODE_TABLE[256] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3E, 0xFF, 0xFF, 0xFF, 0x3F,
    0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
    0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

std::string Base64::encode(const std::vector<uint8_t>& data, Options options) {
    const bool url_safe = (options & Options::URL_SAFE);
    const bool no_padding = (options & Options::NO_PADDING);
    const char* const encode_table = url_safe ? URL_SAFE_ENCODE_TABLE : STANDARD_ENCODE_TABLE;
    
    std::string result;
    const size_t input_size = data.size();
    
    // 预分配空间以提高性能
    const size_t output_size = (input_size + 2) / 3 * 4;
    result.reserve(output_size);
    
    // 处理所有字节
    for (size_t i = 0; i < input_size; i += 3) {
        uint32_t three_bytes = 0;
        int valid_bytes = 0;
        
        // 读取最多3字节
        for (int j = 0; j < 3 && i + j < input_size; ++j) {
            three_bytes |= static_cast<uint32_t>(data[i + j]) << (16 - j * 8);
            valid_bytes++;
        }
        
        // 编码为4个6位组
        result.push_back(encode_table[(three_bytes >> 18) & 0x3F]);
        result.push_back(encode_table[(three_bytes >> 12) & 0x3F]);
        
        if (valid_bytes >= 2) {
            result.push_back(encode_table[(three_bytes >> 6) & 0x3F]);
        } else if (!no_padding) {
            result.push_back('=');
        }
        
        if (valid_bytes >= 3) {
            result.push_back(encode_table[three_bytes & 0x3F]);
        } else if (!no_padding) {
            result.push_back('=');
        }
    }
    
    return result;
}

std::vector<uint8_t> Base64::decode(const std::string& data, Options options) {
    const bool ignore_whitespace = (options & Options::IGNORE_WHITESPACE);
    const bool url_safe = (options & Options::URL_SAFE);
    
    // 预处理输入数据，移除空白字符
    std::string filtered_data;
    for (char c : data) {
        if (ignore_whitespace && std::isspace(static_cast<unsigned char>(c))) {
            continue;
        }
        // URL安全模式下，将-和_转换为+和/
        if (url_safe) {
            if (c == '-') {
                filtered_data.push_back('+');
            } else if (c == '_') {
                filtered_data.push_back('/');
            } else {
                filtered_data.push_back(c);
            }
        } else {
            filtered_data.push_back(c);
        }
    }
    
    const size_t input_size = filtered_data.size();
    if (input_size % 4 != 0) {
        throw Base64Exception("Invalid Base64 data: length must be multiple of 4");
    }
    
    std::vector<uint8_t> result;
    
    // 处理每个4字节块
    for (size_t i = 0; i < input_size; i += 4) {
        uint32_t four_bytes = 0;
        int valid_chars = 0;
        
        // 解码4个Base64字符
        for (size_t j = 0; j < 4; ++j) {
            const char c = filtered_data[i + j];
            
            // 跳过填充字符
            if (c == '=') {
                four_bytes <<= 6;
                continue;
            }
            
            const unsigned char decoded = DECODE_TABLE[static_cast<unsigned char>(c)];
            
            if (decoded == 0xFF) {
                throw Base64Exception("Invalid Base64 character: " + std::string(1, c));
            }
            
            four_bytes = (four_bytes << 6) | decoded;
            valid_chars++;
        }
        
        // 提取字节
        result.push_back(static_cast<uint8_t>((four_bytes >> 16) & 0xFF));
        
        if (valid_chars >= 3) {
            result.push_back(static_cast<uint8_t>((four_bytes >> 8) & 0xFF));
        }
        
        if (valid_chars >= 4) {
            result.push_back(static_cast<uint8_t>(four_bytes & 0xFF));
        }
    }
    
    return result;
}

void Base64::encode_file(const std::string& input_path, const std::string& output_path, 
                        Options options, size_t buffer_size) {
    std::ifstream input_file(input_path, std::ios::binary);
    if (!input_file) {
        throw Base64Exception("Failed to open input file: " + input_path);
    }
    
    std::ofstream output_file(output_path);
    if (!output_file) {
        throw Base64Exception("Failed to open output file: " + output_path);
    }
    
    std::vector<uint8_t> buffer(buffer_size);
    
    while (!input_file.eof()) {
        input_file.read(reinterpret_cast<char*>(buffer.data()), buffer_size);
        const std::streamsize bytes_read = input_file.gcount();
        
        if (bytes_read > 0) {
            const std::vector<uint8_t> data(buffer.begin(), buffer.begin() + bytes_read);
            const std::string encoded = encode(data, options);
            output_file.write(encoded.data(), encoded.size());
        }
    }
}

void Base64::decode_file(const std::string& input_path, const std::string& output_path, 
                        Options options, size_t buffer_size) {
    // 添加忽略空白字符选项
    const Options decode_options = options | Options::IGNORE_WHITESPACE;
    
    std::ifstream input_file(input_path);
    if (!input_file) {
        throw Base64Exception("Failed to open input file: " + input_path);
    }
    
    std::ofstream output_file(output_path, std::ios::binary);
    if (!output_file) {
        throw Base64Exception("Failed to open output file: " + output_path);
    }
    
    std::string buffer;
    buffer.reserve(buffer_size);
    
    char c;
    while (input_file.get(c)) {
        buffer.push_back(c);
        
        // 当缓冲区积累到4的倍数时进行解码
        if (buffer.size() >= buffer_size && buffer.size() % 4 == 0) {
            const std::vector<uint8_t> decoded = decode(buffer, decode_options);
            output_file.write(reinterpret_cast<const char*>(decoded.data()), decoded.size());
            buffer.clear();
        }
    }
    
    // 处理剩余数据
    if (!buffer.empty()) {
        // 填充到4的倍数
        while (buffer.size() % 4 != 0) {
            buffer.push_back('=');
        }
        const std::vector<uint8_t> decoded = decode(buffer, decode_options);
        output_file.write(reinterpret_cast<const char*>(decoded.data()), decoded.size());
    }
}

} // namespace base64