#include "hasher.h"
#include <boost/crc.hpp>
#include <cstdint>
#include <iomanip>
#include <sstream>

namespace {

// Компактный MD5 по RFC 1321. Свой, т.к. boost::uuids::detail::md5 —
// внутренний API Boost, у которого между версиями менялся формат дайджеста.
std::string md5_hex(const std::vector<char>& data) {
    static const std::uint32_t K[64] = {
        0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
        0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
        0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
        0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
        0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
        0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
        0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
        0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u
    };
    static const unsigned S[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
    };

    std::uint32_t h0 = 0x67452301u, h1 = 0xefcdab89u, h2 = 0x98badcfeu, h3 = 0x10325476u;

    // дополнение: 0x80, нули до 56 mod 64, затем 8 байт длины в битах (little-endian)
    std::vector<unsigned char> msg(data.begin(), data.end());
    const std::uint64_t bit_len = static_cast<std::uint64_t>(data.size()) * 8u;
    msg.push_back(0x80);
    while (msg.size() % 64 != 56) msg.push_back(0);
    for (int i = 0; i < 8; ++i)
        msg.push_back(static_cast<unsigned char>((bit_len >> (8 * i)) & 0xFFu));

    for (std::size_t off = 0; off < msg.size(); off += 64) {
        std::uint32_t M[16];
        for (int i = 0; i < 16; ++i)
            M[i] = static_cast<std::uint32_t>(msg[off + 4*i])
                 | (static_cast<std::uint32_t>(msg[off + 4*i + 1]) << 8)
                 | (static_cast<std::uint32_t>(msg[off + 4*i + 2]) << 16)
                 | (static_cast<std::uint32_t>(msg[off + 4*i + 3]) << 24);

        std::uint32_t A = h0, B = h1, C = h2, D = h3;
        for (unsigned i = 0; i < 64; ++i) {
            std::uint32_t F; unsigned g;
            if (i < 16)      { F = (B & C) | (~B & D); g = i; }
            else if (i < 32) { F = (D & B) | (~D & C); g = (5*i + 1) % 16; }
            else if (i < 48) { F = B ^ C ^ D;          g = (3*i + 5) % 16; }
            else             { F = C ^ (B | ~D);       g = (7*i) % 16; }
            const std::uint32_t x = A + F + K[i] + M[g];
            const std::uint32_t tmp = D;
            D = C; C = B;
            B = B + ((x << S[i]) | (x >> (32 - S[i])));
            A = tmp;
        }
        h0 += A; h1 += B; h2 += C; h3 += D;
    }

    const std::uint32_t h[4] = {h0, h1, h2, h3};
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (int w = 0; w < 4; ++w)
        for (int b = 0; b < 4; ++b)
            oss << std::setw(2) << ((h[w] >> (8 * b)) & 0xFFu);
    return oss.str();
}

} // namespace

BlockHasher::BlockHasher(const std::string& algo, std::size_t block_size)
    : algo_(algo), block_size_(block_size) {}

std::string BlockHasher::hash_block(const std::vector<char>& data) const {
    // Дополнение нулями до block_size
    std::vector<char> padded = data;
    if (padded.size() < block_size_)
        padded.resize(block_size_, '\0');

    if (algo_ == "crc32") {
        boost::crc_32_type crc;
        crc.process_bytes(padded.data(), padded.size());
        std::ostringstream oss;
        oss << std::hex << std::setw(8) << std::setfill('0') << crc.checksum();
        return oss.str();
    }
    if (algo_ == "md5")
        return md5_hex(padded);

    return ""; // неизвестный алгоритм
}