#include <cassert>
#include <vector>
#include <filesystem>
#include "../../include/io/csv_loader.h"
#include "../../include/io/binary_cache.h"
#include "../../include/core/types.h"

int main()
{
    using namespace astro;
    // verify binary cache roundtrip
    std::vector<StarRecord> stars;
    StarRecord s;
    s.id = "a";
    s.pos = {1, 2, 3};
    s.mag = 5.0;
    stars.push_back(s);
    BinaryCache::save("test.bin", stars);
    auto load = BinaryCache::load("test.bin");
    assert(load.size() == 1);
    assert(load[0].id == "a");

    // ensure CSV loader can read the sample file in the data directory
    std::filesystem::path csvpath = std::filesystem::path("..") / "data" / "stars1.csv";
    auto csvstars = CSVLoader::load(csvpath.string());
    assert(csvstars.size() == 10);
    assert(csvstars[0].id == "s0");
    assert(csvstars[9].id == "s9");

    return 0;
}
