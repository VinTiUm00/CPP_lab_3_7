#include "scanner.h"
#include <boost/algorithm/string.hpp>
#include <boost/filesystem.hpp>

namespace fs = boost::filesystem;

static bool is_excluded(const fs::path& p, const std::vector<std::string>& excludes) {
    std::string path_str = p.string();
    for (const auto& ex : excludes) {
        if (path_str.find(ex) != std::string::npos)
            return true;
    }
    return false;
}

static bool matches_mask(const fs::path& p, const std::vector<std::string>& masks) {
    if (masks.empty()) return true;

    std::string filename = p.filename().string();
    std::string lower_name = boost::algorithm::to_lower_copy(filename);

    for (const auto& mask : masks) {
        std::string lower_mask = boost::algorithm::to_lower_copy(mask);
        // Простое сравнение с поддержкой *
        if (lower_mask == "*" || lower_mask == lower_name)
            return true;
        if (lower_mask.find('*') != std::string::npos) {
            // Упрощённая проверка (если маска "*ext" — проверяем суффикс)
            auto pos = lower_mask.find('*');
            std::string suffix = lower_mask.substr(pos + 1);
            if (!suffix.empty() &&
                lower_name.size() >= suffix.size() &&
                lower_name.compare(lower_name.size() - suffix.size(),
                                   suffix.size(), suffix) == 0)
                return true;
        }
    }
    return false;
}

std::vector<FileEntry> scan_files(const Options& opt) {
    std::vector<FileEntry> result;

    for (const auto& dir_str : opt.scan_dirs) {
        fs::path root(dir_str);
        if (!fs::exists(root) || !fs::is_directory(root))
            continue;

        if (opt.depth == 0) {
            // Только указанная директория, без вложенных
            for (fs::directory_iterator it(root), end; it != end; ++it) {
                if (!fs::is_regular_file(it->path())) continue;
                if (is_excluded(it->path(), opt.exclude_dirs)) continue;
                if (!matches_mask(it->path(), opt.masks)) continue;

                auto sz = fs::file_size(it->path());
                if (sz < opt.min_size) continue;

                result.push_back({it->path(), sz});
            }
        } else {
            // Рекурсивный обход с ограничением глубины
            for (fs::recursive_directory_iterator it(root), end; it != end; ++it) {
                if (it.depth() > opt.depth) {
                    it.disable_recursion_pending();  // не заходить глубже
                    continue;
                }
                if (!fs::is_regular_file(it->path())) continue;
                if (is_excluded(it->path(), opt.exclude_dirs)) continue;
                if (!matches_mask(it->path(), opt.masks)) continue;

                auto sz = fs::file_size(it->path());
                if (sz < opt.min_size) continue;

                result.push_back({it->path(), sz});
            }
        }
    }

    return result;
}