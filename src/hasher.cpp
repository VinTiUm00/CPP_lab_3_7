#include "hasher.h"
#include <boost/crc.hpp>
#include <boost/uuid/detail/md5.hpp>
#include <sstream>
#include <iomanip>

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
    else if (algo_ == "md5") {
        boost::uuids::detail::md5 md5;
        md5.process_bytes(padded.data(), padded.size());
        boost::uuids::detail::md5::digest_type digest;
        md5.get_digest(digest);

        std::ostringstream oss;
        for (int i = 0; i < 4; ++i)
            oss << std::hex << std::setw(8) << std::setfill('0') << digest[i];
        return oss.str();
    }

    return ""; // неизвестный алгоритм
}