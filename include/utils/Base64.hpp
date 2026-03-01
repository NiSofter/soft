#pragma once

#include <string>
#include <vector>

namespace nova::utils {

std::string base64Encode(const std::vector<unsigned char>& data);
std::vector<unsigned char> base64Decode(const std::string& encoded);

} // namespace nova::utils
