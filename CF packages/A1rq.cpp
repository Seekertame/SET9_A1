#include <iostream>
#include <string>
#include <vector>

constexpr int ALPHABET_SIZE = 256;
constexpr int SWITCH_THRESHOLD = 74;

int char_at(const std::string &s, const int depth) {
    if (depth < static_cast<int>(s.size())) {
        return static_cast<unsigned char>(s[depth]);
    }
    return -1;
}

int char_idx(const std::string &s, const int depth) {
    if (depth >= static_cast<int>(s.size())) return -1;

    return static_cast<unsigned char>(s[depth]);
}

void string_quick_sort(
    std::vector<std::string> &arr,
    int l, int r, int depth
) {
    if (r <= l) return;

    int finished = l;
    for (int i = l; i <= r; ++i) {
        if (static_cast<int>(arr[i].size()) == depth) {
            std::swap(arr[finished], arr[i]);
            ++finished;
        }
    }

    if (finished > r) return;

    const int mid = finished + (r - finished) / 2;

    const int first_c = char_at(arr[finished], depth);
    const int mid_c = char_at(arr[mid], depth);
    const int last_c = char_at(arr[r], depth);

    int pivot_idx;
    if ((first_c <= mid_c && mid_c <= last_c) ||
        (last_c <= mid_c && mid_c <= first_c)) {
        pivot_idx = mid;

    } else if ((mid_c <= first_c && first_c <= last_c) ||
               (last_c <= first_c && first_c <= mid_c)) {
        pivot_idx = finished;

    } else {
        pivot_idx = r;
    }

    std::swap(arr[finished], arr[pivot_idx]);

    const int pivot_c = char_at(arr[finished], depth);
    int less_end = finished;
    int greater_start = r;
    int curr = finished + 1;

    while (curr <= greater_start) {
        const int curr_c = char_at(arr[curr], depth);
        if (curr_c < pivot_c) {
            std::swap(arr[less_end], arr[curr]);
            ++less_end;
            ++curr;

        } else if (curr_c > pivot_c) {
            std::swap(arr[curr], arr[greater_start]);
            --greater_start;

        } else {
            ++curr;
        }
    }

    string_quick_sort(arr, finished, less_end - 1, depth);
    string_quick_sort(arr, less_end, greater_start, depth + 1);
    string_quick_sort(arr, greater_start + 1, r, depth);
}

void msd_radix_sort(
    std::vector<std::string> &arr,
    std::vector<std::string> &buffer,
    int l, int r, int depth
) {
    if (r <= l) return;

    if (r - l + 1 < SWITCH_THRESHOLD) {
        string_quick_sort(arr, l, r, depth);
        return;
    }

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