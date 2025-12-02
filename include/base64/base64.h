#ifndef BASE64_H
#define BASE64_H

#include <string>
#include <vector>
#include <stdexcept>
#include <cstdint>

namespace base64 {

// 错误异常类
class Base64Exception : public std::runtime_error {
public:
    explicit Base64Exception(const std::string& message)
        : std::runtime_error(message) {}
};

// 配置选项
enum class Options {
    STANDARD = 0x00,        // 标准模式
    URL_SAFE = 0x01,        // URL安全模式
    NO_PADDING = 0x02,      // 省略填充字符
    IGNORE_WHITESPACE = 0x04 // 忽略空白字符(仅解码时生效)
};

// 位运算辅助函数
inline Options operator|(Options a, Options b) {
    return static_cast<Options>(
        static_cast<int>(a) | static_cast<int>(b));
}

inline bool operator&(Options a, Options b) {
    return static_cast<bool>(
        static_cast<int>(a) & static_cast<int>(b));
}

// 核心编解码类
class Base64 {
private:
    // 预计算的编码表
    static const char* const STANDARD_ENCODE_TABLE;
    static const char* const URL_SAFE_ENCODE_TABLE;
    
    // 预计算的解码表(256大小，初始化时填充)
    static const unsigned char DECODE_TABLE[256];
    
    // 初始化解码表
    static unsigned char create_decode_table();
    
public:
    // 静态编码函数
    static std::string encode(const std::vector<uint8_t>& data, Options options = Options::STANDARD);
    
    // 解码函数
    static std::vector<uint8_t> decode(const std::string& data, Options options = Options::STANDARD);
    
    // 流式文件编码
    static void encode_file(const std::string& input_path, const std::string& output_path, 
                           Options options = Options::STANDARD, size_t buffer_size = 8192);
    
    // 流式文件解码
    static void decode_file(const std::string& input_path, const std::string& output_path, 
                           Options options = Options::STANDARD, size_t buffer_size = 8192);
};

} // namespace base64

#endif // BASE64_H