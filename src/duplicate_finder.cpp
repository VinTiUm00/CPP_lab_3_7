#include "duplicate_finder.h"
#include <boost/filesystem/fstream.hpp>
#include <algorithm>

DuplicateFinder::DuplicateFinder(const BlockHasher& hasher)
    : hasher_(hasher) {}

std::string DuplicateFinder::get_block_hash(
    const boost::filesystem::path& p,
    std::size_t block_idx,
    std::uintmax_t file_size)
{
    auto it = block_cache_.find(p);
    if (it != block_cache_.end() && block_idx < it->second.size())
        return it->second[block_idx];

    // Читаем блок с диска
    boost::filesystem::ifstream in(p, std::ios::binary);
    if (!in) return "";

    std::size_t offset = block_idx * hasher_.block_size();
    if (offset >= file_size) return ""; // за пределами файла

    in.seekg(static_cast<std::streamoff>(offset));
    std::vector<char> buf(hasher_.block_size());
    in.read(buf.data(), static_cast<std::streamsize>(hasher_.block_size()));
    std::size_t bytes_read = static_cast<std::size_t>(in.gcount());
    buf.resize(bytes_read); // hash_block дополнит нулями

    std::string h = hasher_.hash_block(buf);

    // Кешируем
    auto& vec = block_cache_[p];
    if (vec.size() <= block_idx)
        vec.resize(block_idx + 1);
    vec[block_idx] = h;

    return h;
}

bool DuplicateFinder::files_equal(const FileEntry& a, const FileEntry& b) {
    if (a.size != b.size) return false;

    std::size_t num_blocks = (a.size + hasher_.block_size() - 1) / hasher_.block_size();

    for (std::size_t i = 0; i < num_blocks; ++i) {
        std::string ha = get_block_hash(a.path, i, a.size);
        std::string hb = get_block_hash(b.path, i, b.size);

        if (ha != hb)
            return false; // первое несовпадение — дальше не читаем
    }

    return true;
}

std::vector<std::vector<boost::filesystem::path>>
DuplicateFinder::find_duplicates(const std::vector<FileEntry>& files) {
    // Группировка по размеру (без чтения диска)
    std::map<std::uintmax_t, std::vector<FileEntry>> by_size;
    for (const auto& f : files)
        by_size[f.size].push_back(f);

    std::vector<std::vector<boost::filesystem::path>> result;

    // Внутри каждой группы одинакового размера — ленивое сравнение
    for (auto& [size, group] : by_size) {
        if (group.size() < 2) continue;

        std::vector<bool> used(group.size(), false);

        for (std::size_t i = 0; i < group.size(); ++i) {
            if (used[i]) continue;

            std::vector<boost::filesystem::path> cluster;
            cluster.push_back(group[i].path);
            used[i] = true;

            for (std::size_t j = i + 1; j < group.size(); ++j) {
                if (used[j]) continue;

                if (files_equal(group[i], group[j])) {
                    cluster.push_back(group[j].path);
                    used[j] = true;
                }
            }

            if (cluster.size() > 1)
                result.push_back(std::move(cluster));
        }
    }

    return result;
}