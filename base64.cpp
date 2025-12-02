#include "base64.h"
#include <fstream>
#include <algorithm>

using namespace std;

// 静态成员初始化
bool Base64::decoding_table_initialized_ = false;
int8_t Base64::decoding_table_[256];

const char Base64::standard_encoding_table_[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
    'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
    'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
};

const char Base64::url_safe_encoding_table_[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
    'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
    'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '_'
};

void Base64::init_decoding_table_() {
    // 初始化所有值为-1（无效字符）
    for (int i = 0; i < 256; ++i) {
        decoding_table_[i] = -1;
    }

    // 填充标准Base64字符映射
    for (int i = 0; i < 64; ++i) {
        decoding_table_[static_cast<uint8_t>(standard_encoding_table_[i])] = i;
    }

    // 添加URL安全字符映射
    decoding_table_[static_cast<uint8_t>('-')] = 62;
    decoding_table_[static_cast<uint8_t>('_')] = 63;
    // 填充字符
    decoding_table_[static_cast<uint8_t>('=')] = 0;

    decoding_table_initialized_ = true;
}

void Base64::encode_block_(const uint8_t* input, size_t length, char* output, const char* encoding_table) {
    if (length == 1) {
        uint32_t block = static_cast<uint32_t>(input[0]);
        output[0] = encoding_table[(block >> 2) & 0x3F];
        output[1] = encoding_table[((block & 0x03) << 4) & 0x3F];
        output[2] = '=';
        output[3] = '=';
    } else if (length == 2) {
        uint32_t block = (static_cast<uint32_t>(input[0]) << 8) | static_cast<uint32_t>(input[1]);
        output[0] = encoding_table[(block >> 10) & 0x3F];
        output[1] = encoding_table[(block >> 4) & 0x3F];
        output[2] = encoding_table[((block & 0x0F) << 2) & 0x3F];
        output[3] = '=';
    } else if (length == 3) {
        uint32_t block = (static_cast<uint32_t>(input[0]) << 16) | (static_cast<uint32_t>(input[1]) << 8) | static_cast<uint32_t>(input[2]);
        output[0] = encoding_table[(block >> 18) & 0x3F];
        output[1] = encoding_table[(block >> 12) & 0x3F];
        output[2] = encoding_table[(block >> 6) & 0x3F];
        output[3] = encoding_table[block & 0x3F];
    }
}

string Base64::encode(const vector<uint8_t>& input, Mode mode, bool omit_padding) {
    const char* encoding_table = (mode == Mode::STANDARD) ? standard_encoding_table_ : url_encoding_table_;

    size_t input_length = input.size();
    if (input_length == 0) {
        return {};
    }

    // 计算输出长度
    size_t output_length = (input_length + 2) / 3 * 4;
    string output(output_length, '\0');

    // 处理完整的3字节块
    size_t i = 0;
    for (; i < input_length / 3 * 3; i += 3) {
        encode_block_(&input[i], 3, &output[i / 3 * 4], encoding_table);
    }

    // 处理剩余的1或2字节
    if (i < input_length) {
        encode_block_(&input[i], input_length - i, &output[i / 3 * 4], encoding_table);
    }

    // 如果需要省略填充字符
    if (omit_padding) {
        output.erase(remove(output.begin(), output.end(), '='), output.end());
    }

    return output;
}

vector<uint8_t> Base64::decode(const string& input, Mode mode) {
    if (!decoding_table_initialized_) {
        init_decoding_table_();
    }

    string filtered_input;
    // 过滤空白字符（空格、换行、制表符等）
    for (char c : input) {
        if (c > ' ' && decoding_table_[static_cast<uint8_t>(c)] != -1) {
            filtered_input += c;
        }
    }

    size_t input_length = filtered_input.size();
    if (input_length == 0) {
        return {};
    }

    // 处理URL安全模式下可能缺少的填充字符
    if (mode == Mode::URL_SAFE && input_length % 4 != 0) {
        size_t padding_needed = (4 - (input_length % 4)) % 4;
        for (size_t i = 0; i < padding_needed; ++i) {
            filtered_input += '=';
        }
        input_length = filtered_input.size();
    } else if (input_length % 4 != 0) {
        throw invalid_argument("Invalid Base64 input length");
    }

    // 计算填充字符数量
    size_t padding = 0;
    if (input_length >= 1 && filtered_input[input_length - 1] == '=') {
        padding = 1;
        if (input_length >= 2 && filtered_input[input_length - 2] == '=') {
            padding = 2;
        }
    }

    // 计算输出长度
    size_t output_length = (input_length / 4) * 3 - padding;
    vector<uint8_t> output(output_length, 0);

    // 处理每个4字节块
    size_t output_idx = 0;
    for (size_t i = 0; i < input_length; i += 4) {
        uint32_t block = 0;
        int padding_count = 0;

        for (size_t j = 0; j < 4 && i + j < input_length; ++j) {
            char c = filtered_input[i + j];
            int8_t value = decoding_table_[static_cast<uint8_t>(c)];
            
            if (value == -1) {
                throw invalid_argument(string("Invalid Base64 character: ") + c);
            }

            if (c == '=') {
                padding_count++;
            }

            block = (block << 6) | static_cast<uint32_t>(value);
        }

        // 根据填充数量决定输出字节数
        if (padding_count == 0) {
            // 无填充，输出3字节
            output[output_idx++] = static_cast<uint8_t>((block >> 16) & 0xFF);
            output[output_idx++] = static_cast<uint8_t>((block >> 8) & 0xFF);
            output[output_idx++] = static_cast<uint8_t>(block & 0xFF);
        } else if (padding_count == 1) {
            // 1个填充，输出2字节
            output[output_idx++] = static_cast<uint8_t>((block >> 10) & 0xFF);
            output[output_idx++] = static_cast<uint8_t>((block >> 2) & 0xFF);
        } else if (padding_count == 2) {
            // 2个填充，输出1字节
            output[output_idx++] = static_cast<uint8_t>((block >> 4) & 0xFF);
        }
    }

    return output;
}

bool Base64::encode_file(const string& input_file, const string& output_file, Mode mode, bool omit_padding, size_t buffer_size) {
    ifstream infile(input_file, ios::binary);
    if (!infile.is_open()) {
        return false;
    }

    ofstream outfile(output_file);
    if (!outfile.is_open()) {
        infile.close();
        return false;
    }

    const char* encoding_table = (mode == Mode::STANDARD) ? standard_encoding_table_ : url_safe_encoding_table_;
    vector<uint8_t> buffer(buffer_size);
    char encode_buffer[4096]; // 每个3字节生成4字节Base64

    while (infile.good()) {
        infile.read(reinterpret_cast<char*>(buffer.data()), buffer_size);
        streamsize bytes_read = infile.gcount();

        if (bytes_read <= 0) {
            break;
        }

        size_t i = 0;
        for (; i < bytes_read / 3 * 3; i += 3) {
            encode_block_(&buffer[i], 3, &encode_buffer[i / 3 * 4], encoding_table);
            outfile.write(&encode_buffer[i / 3 * 4], 4);
        }

        // 处理剩余字节
        if (i < bytes_read) {
            char temp_output[4];
            encode_block_(&buffer[i], static_cast<size_t>(bytes_read) - i, temp_output, encoding_table);
            
            if (omit_padding) {
                // 去掉填充字符
                size_t output_len = static_cast<size_t>(bytes_read) - i + 1;
                outfile.write(temp_output, output_len);
            } else {
                outfile.write(temp_output, 4);
            }
        }
    }

    infile.close();
    outfile.close();
    return true;
}

bool Base64::decode_file(const string& input_file, const string& output_file, Mode mode, size_t buffer_size) {
    if (!decoding_table_initialized_) {
        init_decoding_table_();
    }

    ifstream infile(input_file);
    if (!infile.is_open()) {
        return false;
    }

    ofstream outfile(output_file, ios::binary);
    if (!outfile.is_open()) {
        infile.close();
        return false;
    }

    vector<char> buffer(buffer_size);
    string filtered_data;
    filtered_data.reserve(buffer_size);

    while (infile.good()) {
        infile.read(buffer.data(), buffer_size);
        streamsize bytes_read = infile.gcount();

        if (bytes_read <= 0) {
            break;
        }

        // 过滤空白字符
        for (size_t i = 0; i < static_cast<size_t>(bytes_read); ++i) {
            char c = buffer[i];
            if (c > ' ' && decoding_table_[static_cast<uint8_t>(c)] != -1) {
                filtered_data += c;
            }
        }

        // 处理完整的4字节块
        while (filtered_data.size() >= 4) {
            uint32_t block = 0;
            int valid_chars = 0;

            for (size_t j = 0; j < 4; ++j) {
                char c = filtered_data[j];
                int8_t value = decoding_table_[static_cast<uint8_t>(c)];
                
                if (value == -1) {
                    infile.close();
                    outfile.close();
                    return false;
                }

                if (c != '=') {
                    valid_chars++;
                }

                block = (block << 6) | value;
            }

            // 写入解码后的数据
            if (valid_chars >= 3) {
                outfile.put(static_cast<uint8_t>((block >> 16) & 0xFF));
                outfile.put(static_cast<uint8_t>((block >> 8) & 0xFF));
                outfile.put(static_cast<uint8_t>(block & 0xFF));
            } else if (valid_chars == 2) {
                outfile.put(static_cast<uint8_t>((block >> 10) & 0xFF));
                outfile.put(static_cast<uint8_t>((block >> 2) & 0xFF));
            } else if (valid_chars == 1) {
                outfile.put(static_cast<uint8_t>((block >> 4) & 0xFF));
            }

            filtered_data.erase(filtered_data.begin(), filtered_data.begin() + 4);
        }
    }

    // 处理剩余的数据
    if (!filtered_data.empty()) {
        try {
            vector<uint8_t> remaining = decode(filtered_data, mode);
            outfile.write(reinterpret_cast<const char*>(remaining.data()), remaining.size());
        } catch (...) {
            infile.close();
            outfile.close();
            return false;
        }
    }

    infile.close();
    outfile.close();
    return true;
}
