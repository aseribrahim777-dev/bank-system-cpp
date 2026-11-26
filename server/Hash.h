#pragma once
#include <string>

// Password hashing: salted, iterated SHA-256 (self-contained, no extra libraries).
// Stored format: "<salt_hex>$<hash_hex>".
std::string sha256Hex(const std::string& data);
std::string makePasswordHash(const std::string& password);
bool verifyPassword(const std::string& password, const std::string& stored);
std::string randomHex(size_t bytes);
