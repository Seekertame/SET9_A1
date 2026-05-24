#ifndef SET9_A1_STRING_GENERATOR_H
#define SET9_A1_STRING_GENERATOR_H

#include <random>
#include <string>
#include <vector>

class StringGenerator {
public:
    static constexpr int MIN_LENGTH = 10;
    static constexpr int MAX_LENGTH = 200;
    static constexpr int MAX_ARRAY_SIZE = 3000;

    explicit StringGenerator(unsigned int seed = 42);

    std::vector<std::string> generate_random(int size);

    std::vector<std::string> generate_reverse_sorted(int size);

    std::vector<std::string> generate_almost_sorted(int size, int swaps);

    std::vector<std::string> generate_common_prefix(int size, int prefix_length);

    static std::vector<std::string> take_prefix(const std::vector<std::string> &source, int size);

private:
    std::mt19937 rng_;
    static const std::string ALPHABET;

    std::string random_string(int length);

    int random_length();
};

#endif //SET9_A1_STRING_GENERATOR_H
