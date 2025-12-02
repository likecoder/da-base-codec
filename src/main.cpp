#include <base64/base64.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

void print_help() {
    std::cout << "Base64 Encoding/Decoding Tool\n";
    std::cout << "Usage:\n";
    std::cout << "  base64-tool encode [input_file] [output_file] [options]\n";
    std::cout << "  base64-tool decode [input_file] [output_file] [options]\n";
    std::cout << "  base64-tool encode-str [string] [options]\n";
    std::cout << "  base64-tool decode-str [string] [options]\n";
    std::cout << "\nOptions:\n";
    std::cout << "  --url-safe   Use URL-safe encoding (+ to -, / to _)\n";
    std::cout << "  --no-padding Omit padding characters\n";
    std::cout << "  --help       Show this help message\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2 || std::strcmp(argv[1], "--help") == 0) {
        print_help();
        return 0;
    }
    
    const std::string command = argv[1];
    
    try {
        base64::Options options = base64::Options::STANDARD;
        
        // 解析选项
        for (int i = 2; i < argc; ++i) {
            if (std::strcmp(argv[i], "--url-safe") == 0) {
                options = options | base64::Options::URL_SAFE;
            } else if (std::strcmp(argv[i], "--no-padding") == 0) {
                options = options | base64::Options::NO_PADDING;
            }
        }
        
        if (command == "encode") {
            if (argc < 4) {
                print_help();
                return 1;
            }
            const std::string input_path = argv[2];
            const std::string output_path = argv[3];
            base64::Base64::encode_file(input_path, output_path, options);
            std::cout << "File encoded successfully!\n";
            
        } else if (command == "decode") {
            if (argc < 4) {
                print_help();
                return 1;
            }
            const std::string input_path = argv[2];
            const std::string output_path = argv[3];
            base64::Base64::decode_file(input_path, output_path, options);
            std::cout << "File decoded successfully!\n";
            
        } else if (command == "encode-str") {
            if (argc < 3) {
                print_help();
                return 1;
            }
            const std::string input_str = argv[2];
            const std::vector<uint8_t> data(input_str.begin(), input_str.end());
            const std::string encoded = base64::Base64::encode(data, options);
            std::cout << "Encoded: " << encoded << std::endl;
            
        } else if (command == "decode-str") {
            if (argc < 3) {
                print_help();
                return 1;
            }
            const std::string input_str = argv[2];
            const std::vector<uint8_t> decoded = base64::Base64::decode(input_str, options);
            const std::string decoded_str(decoded.begin(), decoded.end());
            std::cout << "Decoded: " << decoded_str << std::endl;
            
        } else {
            print_help();
            return 1;
        }
        
    } catch (const base64::Base64Exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}