#ifndef BASE64_H
#define BASE64_H

#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>
#include <cstdint>
#include <cctype>

namespace base64 {

/**
 * @brief Base64编码选项
 */
enum class EncodeOption {
    Standard,        ///< 标准Base64编码，使用+和/，添加填充
    UrlSafe,         ///< URL安全Base64编码，使用-和_，添加填充
    UrlSafeNoPadding ///< URL安全Base64编码，使用-和_，不添加填充
};

/**
 * @brief Base64解码异常
 */
class DecodeError : public std::runtime_error {
public:
    explicit DecodeError(const std::string& what) : std::runtime_error(what) {}
};

/**
 * @brief Base64编解码类
 */
class Base64 {
public:
    /**
     * @brief 编码二进制数据到Base64字符串
     * @param input 输入二进制数据
     * @param option 编码选项
     * @return Base64编码后的字符串
     */
    static std::string encode(const std::vector<uint8_t>& input, EncodeOption option = EncodeOption::Standard);

    /**
     * @brief 解码Base64字符串到二进制数据
     * @param input Base64编码的字符串
     * @param url_safe 是否为URL安全模式
     * @return 解码后的二进制数据
     * @throws DecodeError 如果输入包含非法字符
     */
    static std::vector<uint8_t> decode(const std::string& input, bool url_safe = false);

    /**
     * @brief 编码二进制文件到Base64文本文件
     * @param input_file_path 输入二进制文件路径
     * @param output_file_path 输出Base64文本文件路径
     * @param option 编码选项
     * @param buffer_size 缓冲区大小（字节）
     * @return 成功返回true，失败返回false
     */
    static bool encode_file(const std::string& input_file_path,
                              const std::string& output_file_path,
                              EncodeOption option = EncodeOption::Standard,
                              size_t buffer_size = 8192);

    /**
     * @brief 解码Base64文本文件到二进制文件
     * @param input_file_path 输入Base64文本文件路径
     * @param output_file_path 输出二进制文件路径
     * @param url_safe 是否为URL安全模式
     * @param buffer_size 缓冲区大小（字节）
     * @return 成功返回true，失败返回false
     * @throws DecodeError 如果输入包含非法字符
     */
    static bool decode_file(const std::string& input_file_path,
                              const std::string& output_file_path,
                              bool url_safe = false,
                              size_t buffer_size = 8192);

private:
    // 标准Base64字符表
    static const char* const STANDARD_CHARSET;
    // URL安全Base64字符表
    static const char* const URL_SAFE_CHARSET;
    
    // 标准反向索引表（值为-1表示非法字符）
    static const int8_t* const STANDARD_REVERSE_TABLE;
    // URL安全反向索引表（值为-1表示非法字符）
    static const int8_t* const URL_SAFE_REVERSE_TABLE;

    /**
     * @brief 获取指定选项的字符表
     */
    static const char* get_charset(EncodeOption option);

    /**
     * @brief 获取指定模式的反向索引表
     */
    static const int8_t* get_reverse_table(bool url_safe);
};

} // namespace base64

#endif // BASE64_H
