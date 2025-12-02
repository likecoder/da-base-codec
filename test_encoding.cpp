#include <base64/base64.h>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<uint8_t> data = {0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00};
    
    std::string encoded = base64::Base64::encode(data);
    std::cout << "Encoded data: '" << encoded << "'" << std::endl;
    std::cout << "Length: " << encoded.size() << std::endl;
    
    // 编码单个3字节块
    std::vector<uint8_t> block1 = {0xFF, 0xFF, 0xFF};
    std::string encoded1 = base64::Base64::encode(block1);
    std::cout << "Block 1 (0xFF, 0xFF, 0xFF): '" << encoded1 << "'" << std::endl;
    
    std::vector<uint8_t> block2 = {0x00, 0x00, 0x00};
    std::string encoded2 = base64::Base64::encode(block2);
    std::cout << "Block 2 (0x00, 0x00, 0x00): '" << encoded2 << "'" << std::endl;
    
    // 检查编码表
    for (int i = 0; i < 64; ++i) {
        std::cout << i << " : '" << base64::Base64::STANDARD_ENCODE_TABLE[i] << "'";
        if ((i + 1) % 8 == 0) std::cout << std::endl;
        else std::cout << ", ";
    }
    
    return 0;
}
