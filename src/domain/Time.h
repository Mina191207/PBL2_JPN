#pragma once
#include <string>

#include <cstdint>
std::string utcNow();
std::string utcText(std::int64_t seconds);
std::int64_t utcSeconds(const std::string& text);
bool validUtcTimestamp(const std::string& text);
