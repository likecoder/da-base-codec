#pragma once

#include <vector>
#include <string>
#include <stdexcept>
#include <cstdint>

class Base64 {
public:
    // 编码选项
    enum class Mode {
        STANDARD,    // 标准Base64模式
        URL_SAFE     // URL安全模式
    };

    // 将二进制数据编码为Base64字符串
    static std::string encode(const std::vector<uint8_t>& input, Mode mode = Mode::STANDARD, bool omit_padding = false);

    // 将Base64字符串解码为二进制数据
    static std::vector<uint8_t> decode(const std::string& input, Mode mode = Mode::STANDARD);

    // 流式文件编码：将二进制文件编码为Base64文本文件
    static bool encode_file(const std::string& input_file, const std::string& output_file, Mode mode = Mode::STANDARD, bool omit_padding = false, size_t buffer_size = 8192);

    // 流式文件解码：将Base64文本文件解码为二进制文件
    static bool decode_file(const std::string& input_file, const std::string& output_file, Mode mode = Mode::STANDARD, size_t buffer_size = 8192);

private:
    // 预计算的编码表
    static const char standard_encoding_table_[];
    static const char url_safe_encoding_table_[];
    // 预计算的解码表
    static int8_t decoding_table_[];

    // 初始化解码表
    static void init_decoding_table_();
    static bool decoding_table_initialized_;

    // 内部编码函数
    static void encode_block_(const uint8_t* input, size_t length, char* output, const char* encoding_table);
};
