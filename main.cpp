#include "sort_result.h"
#include "string_generator.h"
#include "string_sort_tester.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    StringGenerator generator(42);
    StringSortTester tester;

    const std::vector<std::string> algorithms = {
        "standard_quick_sort", "standard_merge_sort",
        "string_quick_sort", "string_merge_sort",
        "msd_radix_sort", "msd_radix_quick_sort"
    };

    const std::vector<std::string> data_types = {"random", "reverse", "almost_sorted", "common_prefix"};

    auto random_full = generator.generate_random(StringGenerator::MAX_ARRAY_SIZE);
    auto reverse_full = generator.generate_reverse_sorted(StringGenerator::MAX_ARRAY_SIZE);
    auto almost_full = generator.generate_almost_sorted(StringGenerator::MAX_ARRAY_SIZE, 50);
    auto common_prefix_full = generator.generate_common_prefix(StringGenerator::MAX_ARRAY_SIZE, 20);

    std::ofstream csv("results.csv");
    csv << "algorithm,data_type,size,time_micros,comparisons\n";

    constexpr int REPEATS = 15;

    for (int size = 100; size <= StringGenerator::MAX_ARRAY_SIZE; size += 100) {
        for (const auto &data_type: data_types) {
            const std::vector<std::string> *source = nullptr;

            if (data_type == "random") source = &random_full;

            else if (data_type == "reverse") source = &reverse_full;

            else if (data_type == "almost_sorted") source = &almost_full;

            else source = &common_prefix_full;

            auto data = StringGenerator::take_prefix(*source, size);

            for (const auto &algo: algorithms) {
                int64_t time_sum = 0;
                int64_t comp_sum = 0;

                for (int rep = 0; rep < REPEATS; ++rep) {
                    const SortResult result = tester.measure(algo, data);
                    time_sum += result.time_micros;
                    comp_sum += result.char_comparisons;
                }
                const int64_t avg_time = time_sum / REPEATS;
                const int64_t avg_comp = comp_sum / REPEATS;
                csv << algo << "," << data_type << "," << size << ","
                        << avg_time << "," << avg_comp << "\n";

                std::cout << "size=" << size << " type=" << data_type
                        << " algo=" << algo
                        << " time=" << avg_time << "us"
                        << " comp=" << avg_comp << "\n";
            }
        }
    }

    csv.close();
    std::cout << "Results written to results.csv\n";
    return 0;
}
