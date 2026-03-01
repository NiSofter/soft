#include "utils/SecureStorage.hpp"

#include "utils/Base64.hpp"

#include <cstdlib>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace nova::utils {

static std::string buildKey() {
    const auto uid = std::to_string(std::hash<std::string>{}(std::getenv("USER") ? std::getenv("USER") : "nova"));
    return "nova-" + uid;
}

static std::vector<unsigned char> xorCipher(const std::vector<unsigned char>& data, const std::string& key) {
    std::vector<unsigned char> out(data.size());
    for (size_t i = 0; i < data.size(); ++i) {
        out[i] = data[i] ^ static_cast<unsigned char>(key[i % key.size()]);
    }
    return out;
}

bool SecureStorage::saveEncrypted(const std::string& path, const std::string& payload) {
    std::vector<unsigned char> bytes(payload.begin(), payload.end());
    auto encrypted = xorCipher(bytes, buildKey());
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        return false;
    }
    out << base64Encode(encrypted);
    return true;
}

std::string SecureStorage::loadDecrypted(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return {};
    }
    std::string encoded((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    auto encrypted = base64Decode(encoded);
    auto decrypted = xorCipher(encrypted, buildKey());
    return {decrypted.begin(), decrypted.end()};
}

} // namespace nova::utils
