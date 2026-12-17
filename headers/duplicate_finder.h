#pragma once
#include "scanner.h"
#include "hasher.h"
#include <map>
#include <vector>
#include <memory>

class DuplicateFinder {
public:
    DuplicateFinder(const BlockHasher& hasher);

    // Возвращает группы файлов с одинаковым содержимым
    // Каждая группа — вектор путей
    std::vector<std::vector<boost::filesystem::path>>
    find_duplicates(const std::vector<FileEntry>& files);

private:
    const BlockHasher& hasher_;

    // Кеш хешей блоков для файла: путь -> вектор хешей
    std::map<boost::filesystem::path, std::vector<std::string>> block_cache_;

    // Читает блок с номером block_idx из файла, кеширует результат
    std::string get_block_hash(const boost::filesystem::path& p,
                               std::size_t block_idx,
                               std::uintmax_t file_size);

    // Сравнивает два файла, дочитывая блоки по мере необходимости
    // Возвращает true, если файлы идентичны
    bool files_equal(const FileEntry& a, const FileEntry& b);
};