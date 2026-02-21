#include <iostream>
#include <vector>
#include <chrono>
#include "../../include/spatial/knn.h"
#include "../../include/io/csv_loader.h"

int main(int argc, char **argv)
{
    using namespace astro;
    if (argc < 2)
    {
        std::cerr << "Usage: benchmark <stars.csv> [k]" << std::endl;
        return 1;
    }
    int k = 1;
    if (argc >= 3)
        k = std::stoi(argv[2]);
    auto stars = CSVLoader::load(argv[1]);
    Vec3 q{0, 0, 0};
    auto start = std::chrono::high_resolution_clock::now();
    auto res = KNN::search(stars, q, k);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "---------------------------------------\n";
    std::cout << "| Benchmark |\n";
    std::cout << "---------------------------------------\n";
    std::cout << "| Measures the time taken for k-NN search in the star catalog.\n";
    std::cout << "| Output: elapsed time in seconds.\n";
    std::cout << "---------------------------------------\n";
    std::cout << "k-NN search time: " << diff.count() << " s\n";
    std::cout << "---------------------------------------\n";
    return 0;
}