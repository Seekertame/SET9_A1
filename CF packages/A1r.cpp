#include <iostream>
#include <string>
#include <vector>

constexpr int ALPHABET_SIZE = 256;

int char_idx(const std::string &s, const int depth) {
    if (depth >= static_cast<int>(s.size())) return -1;
    return static_cast<unsigned char>(s[depth]);
}

void msd_radix_sort(
    std::vector<std::string> &arr,
    std::vector<std::string> &buffer,
    int l, int r, int depth
) {
    if (r <= l) return;

    std::vector count(ALPHABET_SIZE + 2, 0);
    for (int i = l; i <= r; ++i) {
        ++count[char_idx(arr[i], depth) + 1];
    }

    std::vector bucket_end(ALPHABET_SIZE + 2, 0);
    bucket_end[0] = count[0];
    for (int i = 1; i <= ALPHABET_SIZE; ++i) {
        bucket_end[i] = bucket_end[i - 1] + count[i];
    }

    std::vector write_pos(ALPHABET_SIZE + 2, 0);
    for (int i = 1; i <= ALPHABET_SIZE; ++i) {
        write_pos[i] = bucket_end[i - 1];
    }

    for (int i = l; i <= r; ++i) {
        const int bucket = char_idx(arr[i], depth) + 1;
        buffer[l + write_pos[bucket]] = std::move(arr[i]);
        ++write_pos[bucket];
    }

    for (int i = l; i <= r; ++i) {
        arr[i] = std::move(buffer[i]);
    }

    for (int bucket = 1; bucket <= ALPHABET_SIZE; ++bucket) {
        const int sub_l = l + bucket_end[bucket - 1];
        const int sub_r = l + bucket_end[bucket] - 1;
        if (sub_r > sub_l) {
            msd_radix_sort(arr, buffer, sub_l, sub_r, depth + 1);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore();

    std::vector<std::string> arr(n);
    for (int i = 0; i < n; ++i) {
        std::getline(std::cin, arr[i]);
    }

    if (n > 0) {
        std::vector<std::string> buffer(n);
        msd_radix_sort(arr, buffer, 0, n - 1, 0);
    }

    for (const std::string &s: arr) {
        std::cout << s << '\n';
    }

    return 0;
}
