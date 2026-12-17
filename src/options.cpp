#include "options.h"
#include <boost/program_options.hpp>
#include <boost/algorithm/string.hpp>
#include <iostream>

namespace po = boost::program_options;

Options parse_options(int argc, char** argv) {
    Options opt;
    po::options_description desc("Search for duplicate files");

    desc.add_options()
        ("help,h", "show help")
        ("dir,d", po::value<std::vector<std::string>>(&opt.scan_dirs)->required(),
         "directory to scan (can be multiple)")
        ("exclude,e", po::value<std::vector<std::string>>(&opt.exclude_dirs),
         "directory to exclude (can be multiple)")
        ("depth,l", po::value<int>(&opt.depth)->default_value(0),
         "scan depth level (0 = no subdirectories)")
        ("min-size,m", po::value<std::uintmax_t>(&opt.min_size)->default_value(2),
         "minimum file size in bytes")
        ("mask", po::value<std::vector<std::string>>(&opt.masks),
         "file name mask (can be multiple)")
        ("block-size,s", po::value<std::size_t>(&opt.block_size)->default_value(4096),
         "read block size S")
        ("hash", po::value<std::string>(&opt.hash_algo)->default_value("crc32"),
         "hashing algorithm: crc32 or md5");

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);

    if (vm.count("help")) {
        std::cout << desc << "\n";
        std::exit(0);
    }

    po::notify(vm);
    return opt;
}