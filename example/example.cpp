#include "base64.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace base64;

void print_usage(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " <command> [options]" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  encode <input_file> <output_file> [url-safe] [no-padding]" << std::endl;
    std::cout << "  decode <input_file> <output_file> [url-safe]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  url-safe: Use URL-safe Base64 encoding/decoding" << std::endl;
    std::cout << "  no-padding: Omit padding characters (only for URL-safe encoding)" << std::endl;
}

int main(int argc, char** argv) {
    if (argc < 4) {
        print_usage(argv[0]);
        return 1;
    }

    const std::string command = argv[1];
    const std::string input_file = argv[2];
    const std::string output_file = argv[3];

    if (command == "encode") {
        EncodeOption option = EncodeOption::Standard;
        bool url_safe = false;
        bool no_padding = false;

        for (int i = 4; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "url-safe") {
                url_safe = true;
                option = EncodeOption::UrlSafe;
            } else if (arg == "no-padding") {
                no_padding = true;
                if (url_safe) {
                    option = EncodeOption::UrlSafeNoPadding;
                }
            }
        }

        if (no_padding && !url_safe) {
            std::cerr << "Error: no-padding option can only be used with url-safe encoding" << std::endl;
            return 1;
        }

        const bool success = Base64::encode_file(input_file, output_file, option);
        if (success) {
            std::cout << "File encoded successfully" << std::endl;
        } else {
            std::cerr << "Error encoding file" << std::endl;
            return 1;
        }
    } else if (command == "decode") {
        bool url_safe = false;

        for (int i = 4; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "url-safe") {
                url_safe = true;
            }
        }

        const bool success = Base64::decode_file(input_file, output_file, url_safe);
        if (success) {
            std::cout << "File decoded successfully" << std::endl;
        } else {
            std::cerr << "Error decoding file (invalid characters or format)" << std::endl;
            return 1;
        }
    } else {
        std::cerr << "Error: unknown command '" << command << "'" << std::endl;
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}
