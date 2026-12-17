#include "options.h"
#include "scanner.h"
#include "hasher.h"
#include "duplicate_finder.h"
#include <iostream>

int main(int argc, char** argv) {
    try {
        Options opt = parse_options(argc, argv);

        auto files = scan_files(opt);

        BlockHasher hasher(opt.hash_algo, opt.block_size);
        DuplicateFinder finder(hasher);

        auto groups = finder.find_duplicates(files);

        for (std::size_t i = 0; i < groups.size(); ++i) {
            if (i > 0) std::cout << "\n";
            for (const auto& p : groups[i])
                std::cout << p.string() << "\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}