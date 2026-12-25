#pragma once
#include <cstdint>
#include <cstring>
#include <functional>
#include <iomanip>
#include <random>
#include <sstream>
#include <string>

typedef struct _GUID {
  unsigned long data1;
  unsigned short data2;
  unsigned short data3;
  unsigned char data4[8];
} GUID;

inline GUID randomGUID() {
  thread_local std::mt19937_64 rng = []() {
    std::random_device rd;
    std::seed_seq seq{rd(), rd(), rd(), rd()};
    std::mt19937_64 engine;
    engine.seed(seq);
    return engine;
  }();
  static std::uniform_int_distribution<uint32_t> dist32(0, UINT32_MAX);
  static std::uniform_int_distribution<uint16_t> dist16(0, UINT16_MAX);
  static std::uniform_int_distribution<uint64_t> dist64(0, UINT64_MAX);
  GUID guid{};
  guid.data1 = dist32(rng);
  guid.data2 = dist16(rng);
  guid.data3 = (dist16(rng) & 0x0FFF) | 0x4000;
  uint64_t d4 = dist64(rng);
  std::memcpy(guid.data4, &d4, 8);
  guid.data4[0] = (guid.data4[0] & 0x3F) | 0x80;
  return guid;
}
inline bool guidEquals(const GUID &a, const GUID &b) {
  return std::memcmp(&a, &b, sizeof(GUID)) == 0;
}

inline bool operator==(const GUID &a, const GUID &b) {
  return guidEquals(a, b);
}
inline bool operator!=(const GUID &a, const GUID &b) {
  return !guidEquals(a, b);
}

inline int guidCompare(const GUID &a, const GUID &b) {
  return std::memcmp(&a, &b, sizeof(GUID));
}

inline bool operator<(const GUID &a, const GUID &b) {
  return guidCompare(a, b) < 0;
}
inline bool operator<=(const GUID &a, const GUID &b) {
  return guidCompare(a, b) <= 0;
}
inline bool operator>(const GUID &a, const GUID &b) {
  return guidCompare(a, b) > 0;
}
inline bool operator>=(const GUID &a, const GUID &b) {
  return guidCompare(a, b) >= 0;
}

namespace std {
template <> struct hash<GUID> {
  size_t operator()(const GUID &g) const noexcept {
    size_t h = 14695981039346656037ULL;
    const auto *p = reinterpret_cast<const unsigned char *>(&g);
    for (size_t i = 0; i < sizeof(GUID); ++i) {
      h ^= static_cast<size_t>(p[i]);
      h *= 1099511628211ULL;
    }
    return h;
  }
};
} // namespace std

inline std::string guidToString(const GUID &g) {
  std::ostringstream ss;
  ss << std::hex << std::setfill('0') << '{' << std::setw(8) << g.data1 << '-'
     << std::setw(4) << g.data2 << '-' << std::setw(4) << g.data3 << '-'
     << std::setw(2) << static_cast<unsigned>(g.data4[0]) << std::setw(2)
     << static_cast<unsigned>(g.data4[1]) << '-' << std::setw(2)
     << static_cast<unsigned>(g.data4[2]) << std::setw(2)
     << static_cast<unsigned>(g.data4[3]) << std::setw(2)
     << static_cast<unsigned>(g.data4[4]) << std::setw(2)
     << static_cast<unsigned>(g.data4[5]) << std::setw(2)
     << static_cast<unsigned>(g.data4[6]) << std::setw(2)
     << static_cast<unsigned>(g.data4[7]) << '}';
  return ss.str();
}

inline bool guidFromString(const std::string &str, GUID &out) {
  std::string hex;
  hex.reserve(32);
  for (char c : str) {
    if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') ||
        (c >= 'A' && c <= 'F'))
      hex += c;
  }
  if (hex.size() != 32)
    return false;

  auto parseHex = [](const std::string &s, size_t offset,
                     size_t len) -> uint64_t {
    uint64_t val = 0;
    for (size_t i = 0; i < len; ++i) {
      char c = s[offset + i];
      unsigned nibble = (c >= '0' && c <= '9')   ? (c - '0')
                        : (c >= 'a' && c <= 'f') ? (c - 'a' + 10)
                                                 : (c - 'A' + 10);
      val = (val << 4) | nibble;
    }
    return val;
  };

  out.data1 = static_cast<unsigned long>(parseHex(hex, 0, 8));
  out.data2 = static_cast<unsigned short>(parseHex(hex, 8, 4));
  out.data3 = static_cast<unsigned short>(parseHex(hex, 12, 4));
  uint64_t tail = parseHex(hex, 16, 16);
  for (int i = 0; i < 8; ++i)
    out.data4[i] = static_cast<unsigned char>((tail >> (56 - i * 8)) & 0xFF);

  return true;
}

inline GUID nullGUID() { return {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}}; }
inline bool isNullGUID(const GUID &g) { return guidEquals(g, nullGUID()); }

inline std::ostream &operator<<(std::ostream &os, const GUID &g) {
  return os << guidToString(g);
}
