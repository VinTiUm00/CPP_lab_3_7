#pragma once
#include <string>
#include <vector>
#include <cstdint>

class BlockHasher {
public:
    BlockHasher(const std::string& algo, std::size_t block_size);

    // Вычисляет хеш одного блока, блок дополняется нулями до block_size
    std::string hash_block(const std::vector<char>& data) const;

    std::size_t block_size() const { return block_size_; }

private:
    std::string algo_;
    std::size_t block_size_;
};