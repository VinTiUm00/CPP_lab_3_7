#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct Options {
    std::vector<std::string> scan_dirs;
    std::vector<std::string> exclude_dirs;
    int depth = 0;                    // 0 = только указанная директория
    std::uintmax_t min_size = 2;      // > 1 байта по умолчанию
    std::vector<std::string> masks;   // маски имён (без учёта регистра)
    std::size_t block_size = 4096;    // S
    std::string hash_algo = "crc32";  // crc32 | md5
};

Options parse_options(int argc, char** argv);