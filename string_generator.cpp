#include "string_generator.h"

#include <algorithm>

const std::string StringGenerator::ALPHABET =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
        "!@#%:;^&*()-.";

StringGenerator::StringGenerator(const unsigned int seed) : rng_(seed) {
}

int StringGenerator::random_length() {
    std::uniform_int_distribution dist(MIN_LENGTH, MAX_LENGTH);
    return dist(rng_);
}

std::string StringGenerator::random_string(const int length) {
    std::uniform_int_distribution dist(0, static_cast<int>(ALPHABET.size()) - 1);
    std::string result;
    result.reserve(length);
    for (int i = 0; i < length; ++i) {
        result += ALPHABET[dist(rng_)];
    }
    return result;
}

std::vector<std::string> StringGenerator::generate_random(const int size) {
    std::vector<std::string> result;
    result.reserve(size);
    for (int i = 0; i < size; ++i) {
        result.push_back(random_string(random_length()));
    }
    return result;
}

std::vector<std::string> StringGenerator::generate_reverse_sorted(const int size) {
    std::vector<std::string> result = generate_random(size);
    std::sort(result.begin(), result.end(), std::greater<>());
    return result;
}

std::vector<std::string> StringGenerator::generate_almost_sorted(const int size, const int swaps) {
    std::vector<std::string> result = generate_random(size);
    std::sort(result.begin(), result.end());

    std::uniform_int_distribution<int> dist(0, size - 1);
    for (int i = 0; i < swaps; ++i) {
        const int a = dist(rng_);
        const int b = dist(rng_);
        std::swap(result[a], result[b]);
    }
    return result;
}

std::vector<std::string> StringGenerator::generate_common_prefix(const int size, const int prefix_length) {
    const std::string prefix = random_string(prefix_length);
    std::vector<std::string> result;
    result.reserve(size);
    for (int i = 0; i < size; ++i) {
        const int total_length = random_length();
        const int tail_length = std::max(1, total_length - prefix_length);
        result.push_back(prefix + random_string(tail_length));
    }
    return result;
}

std::vector<std::string> StringGenerator::take_prefix(
    const std::vector<std::string> &source, const int size
) {
    return {source.begin(), source.begin() + size};
}
