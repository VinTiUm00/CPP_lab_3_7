#pragma once
#include "options.h"
#include <boost/filesystem.hpp>
#include <vector>

struct FileEntry {
    boost::filesystem::path path;
    std::uintmax_t size;
};

std::vector<FileEntry> scan_files(const Options& opt);