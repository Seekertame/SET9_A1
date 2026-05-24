#include "string_sort_tester.h"

#include <algorithm>
#include <chrono>
#include <utility>

namespace {
    constexpr int ALPHABET_SIZE = 256;
    constexpr int SWITCH_THRESHOLD = 74;
}

SortResult StringSortTester::measure(
    const std::string &algorithm_name, std::vector<std::string> data
) {
    comparisons_ = 0;
    const auto start = std::chrono::steady_clock::now();

    if (algorithm_name == "standard_quick_sort") standard_quick_sort(data);
    else if (algorithm_name == "standard_merge_sort") standard_merge_sort(data);
    else if (algorithm_name == "string_quick_sort") string_quick_sort(data);
    else if (algorithm_name == "string_merge_sort") string_merge_sort(data);
    else if (algorithm_name == "msd_radix_sort") msd_radix_sort(data);
    else if (algorithm_name == "msd_radix_quick_sort") msd_radix_quick_sort(data);

    const auto end = std::chrono::steady_clock::now();
    const int64_t micros = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    return {micros, comparisons_};
}

int StringSortTester::compare_strings(const std::string &a, const std::string &b) {
    const int len_a = static_cast<int>(a.size());
    const int len_b = static_cast<int>(b.size());
    const int min_len = std::min(len_a, len_b);
    for (int i = 0; i < min_len; ++i) {
        ++comparisons_;
        if (a[i] != b[i]) {
            return static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[i]) ? -1 : 1;
        }
    }
    if (len_a == len_b) return 0;
    return len_a < len_b ? -1 : 1;
}

// Standard QuickSort

void StringSortTester::standard_quick_sort(std::vector<std::string> &arr) {
    if (!arr.empty()) {
        standard_quick_sort_impl(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

void StringSortTester::standard_quick_sort_impl(std::vector<std::string> &arr, int l, int r) {
    if (r <= l) return;

    const int mid = l + (r - l) / 2;
    const int cmp_lm = compare_strings(arr[l], arr[mid]);
    const int cmp_mr = compare_strings(arr[mid], arr[r]);
    const int cmp_lr = compare_strings(arr[l], arr[r]);

    int pivot_idx;
    if ((cmp_lm <= 0 && cmp_mr <= 0) || (cmp_lm >= 0 && cmp_mr >= 0)) {
        pivot_idx = mid;

    } else if ((cmp_lm >= 0 && cmp_lr <= 0) || (cmp_lm <= 0 && cmp_lr >= 0)) {
        pivot_idx = l;

    } else {
        pivot_idx = r;
    }
    std::swap(arr[l], arr[pivot_idx]);

    std::string pivot = arr[l];
    int less_end = l;
    int greater_start = r;
    int curr = l + 1;

    while (curr <= greater_start) {
        const int cmp = compare_strings(arr[curr], pivot);

        if (cmp < 0) {
            std::swap(arr[less_end], arr[curr]);
            ++less_end;
            ++curr;

        } else if (cmp > 0) {
            std::swap(arr[curr], arr[greater_start]);
            --greater_start;

        } else {
            ++curr;
        }
    }

    standard_quick_sort_impl(arr, l, less_end - 1);
    standard_quick_sort_impl(arr, greater_start + 1, r);
}

// Standard MergeSort

void StringSortTester::standard_merge_sort(std::vector<std::string> &arr) {
    if (arr.empty()) return;
    std::vector<std::string> buffer(arr.size());
    standard_merge_sort_impl(arr, buffer, 0, static_cast<int>(arr.size()) - 1);
}

void StringSortTester::standard_merge_sort_impl(
    std::vector<std::string> &arr, std::vector<std::string> &buffer, int l, int r
) {
    if (l >= r) return;
    const int mid = l + (r - l) / 2;

    standard_merge_sort_impl(arr, buffer, l, mid);
    standard_merge_sort_impl(arr, buffer, mid + 1, r);
    standard_merge_impl(arr, buffer, l, mid, r);
}

void StringSortTester::standard_merge_impl(
    std::vector<std::string> &arr, std::vector<std::string> &buffer, int l, int mid, int r
) {
    int i = l;
    int j = mid + 1;
    int out = l;

    while (i <= mid && j <= r) {
        if (compare_strings(arr[i], arr[j]) <= 0) {
            buffer[out++] = std::move(arr[i++]);
        } else {
            buffer[out++] = std::move(arr[j++]);
        }
    }

    while (i <= mid) buffer[out++] = std::move(arr[i++]);
    while (j <= r) buffer[out++] = std::move(arr[j++]);

    for (int k = l; k <= r; ++k) arr[k] = std::move(buffer[k]);
}

// String QuickSort

void StringSortTester::string_quick_sort(std::vector<std::string> &arr) {
    if (!arr.empty()) {
        string_quick_sort_impl(arr, 0, static_cast<int>(arr.size()) - 1, 0);
    }
}

void StringSortTester::string_quick_sort_impl(
    std::vector<std::string> &arr, int l, int r, int depth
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
    const int first_c = static_cast<unsigned char>(arr[finished][depth]);
    const int mid_c = static_cast<unsigned char>(arr[mid][depth]);
    const int last_c = static_cast<unsigned char>(arr[r][depth]);

    int pivot_idx;
    comparisons_ += 4;
    if ((first_c <= mid_c && mid_c <= last_c) || (last_c <= mid_c && mid_c <= first_c)) {
        pivot_idx = mid;

    } else if ((mid_c <= first_c && first_c <= last_c) || (last_c <= first_c && first_c <= mid_c)) {
        pivot_idx = finished;

    } else {
        pivot_idx = r;
    }
    std::swap(arr[finished], arr[pivot_idx]);

    const int pivot_c = static_cast<unsigned char>(arr[finished][depth]);
    int less_end = finished;
    int greater_start = r;
    int curr = finished + 1;

    while (curr <= greater_start) {
        ++comparisons_;
        const int curr_c = static_cast<unsigned char>(arr[curr][depth]);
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

    string_quick_sort_impl(arr, finished, less_end - 1, depth);
    string_quick_sort_impl(arr, less_end, greater_start, depth + 1);
    string_quick_sort_impl(arr, greater_start + 1, r, depth);
}

// String MergeSort с LCP

StringSortTester::LcpResult StringSortTester::lcp_compare(
    const std::string &a, const std::string &b, int known_lcp
) {
    const int len_a = static_cast<int>(a.size());
    const int len_b = static_cast<int>(b.size());
    const int min_len = std::min(len_a, len_b);

    int i = known_lcp;
    while (i < min_len) {
        ++comparisons_;
        if (a[i] != b[i]) break;
        ++i;
    }

    if (i == min_len) {
        if (len_a == len_b) return {0, i};
        return {len_a < len_b ? -1 : 1, i};
    }
    return {static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[i]) ? -1 : 1, i};
}

void StringSortTester::string_merge_sort(std::vector<std::string> &arr) {
    if (arr.empty()) return;
    const int n = static_cast<int>(arr.size());
    std::vector lcp(n, 0);
    std::vector<std::string> buffer_strings(n);
    std::vector buffer_lcp(n, 0);
    string_merge_sort_impl(arr, lcp, buffer_strings, buffer_lcp, 0, n - 1);
}

void StringSortTester::string_merge_sort_impl(
    std::vector<std::string> &strings, std::vector<int> &lcp,
    std::vector<std::string> &buffer_strings, std::vector<int> &buffer_lcp,
    int l, int r
) {
    if (l >= r) return;
    const int mid = l + (r - l) / 2;
    string_merge_sort_impl(strings, lcp, buffer_strings, buffer_lcp, l, mid);
    string_merge_sort_impl(strings, lcp, buffer_strings, buffer_lcp, mid + 1, r);
    string_merge_impl(strings, lcp, buffer_strings, buffer_lcp, l, mid, r);
}

void StringSortTester::string_merge_impl(
    std::vector<std::string> &strings, std::vector<int> &lcp,
    std::vector<std::string> &buffer_strings, std::vector<int> &buffer_lcp,
    int l, int mid, int r
) {
    int i = l;
    int j = mid + 1;
    int out = l;

    while (i <= mid && j <= r) {
        if (lcp[i] > lcp[j]) {
            buffer_strings[out] = std::move(strings[i]);
            buffer_lcp[out++] = lcp[i++];
        } else if (lcp[i] < lcp[j]) {
            buffer_strings[out] = std::move(strings[j]);
            buffer_lcp[out++] = lcp[j++];
        } else {
            const auto [order, new_lcp] = lcp_compare(strings[i], strings[j], lcp[i]);
            if (order < 0) {
                buffer_strings[out] = std::move(strings[i]);
                buffer_lcp[out++] = lcp[i++];
                lcp[j] = new_lcp;
            } else {
                buffer_strings[out] = std::move(strings[j]);
                buffer_lcp[out++] = lcp[j++];
                lcp[i] = new_lcp;
            }
        }
    }
    while (i <= mid) {
        buffer_strings[out] = std::move(strings[i]);
        buffer_lcp[out++] = lcp[i++];
    }
    while (j <= r) {
        buffer_strings[out] = std::move(strings[j]);
        buffer_lcp[out++] = lcp[j++];
    }

    for (int k = l; k <= r; ++k) {
        strings[k] = std::move(buffer_strings[k]);
        lcp[k] = buffer_lcp[k];
    }
}

// MSD Radix Sort (с переключением и без)

void StringSortTester::msd_radix_sort(std::vector<std::string> &arr) {
    if (arr.empty()) return;
    std::vector<std::string> buffer(arr.size());
    msd_radix_sort_impl(arr, buffer, 0, static_cast<int>(arr.size()) - 1, 0, false);
}

void StringSortTester::msd_radix_quick_sort(std::vector<std::string> &arr) {
    if (arr.empty()) return;
    std::vector<std::string> buffer(arr.size());
    msd_radix_sort_impl(arr, buffer, 0, static_cast<int>(arr.size()) - 1, 0, true);
}

void StringSortTester::msd_radix_sort_impl(
    std::vector<std::string> &arr, std::vector<std::string> &buffer,
    int l, int r, int depth, bool with_switch
) {
    if (r <= l) return;

    if (with_switch && r - l + 1 < SWITCH_THRESHOLD) {
        string_quick_sort_impl(arr, l, r, depth);
        return;
    }

    std::vector count(ALPHABET_SIZE + 2, 0);
    for (int i = l; i <= r; ++i) {
        int idx;
        if (depth >= static_cast<int>(arr[i].size())) {
            idx = -1;
        } else {
            ++comparisons_;
            idx = static_cast<unsigned char>(arr[i][depth]);
        }
        ++count[idx + 1];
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
        int idx;
        if (depth >= static_cast<int>(arr[i].size())) {
            idx = -1;
        } else {
            idx = static_cast<unsigned char>(arr[i][depth]);
        }
        const int bucket = idx + 1;
        buffer[l + write_pos[bucket]] = std::move(arr[i]);
        ++write_pos[bucket];
    }
    for (int i = l; i <= r; ++i) arr[i] = std::move(buffer[i]);

    for (int bucket = 1; bucket <= ALPHABET_SIZE; ++bucket) {
        const int sub_l = l + bucket_end[bucket - 1];
        const int sub_r = l + bucket_end[bucket] - 1;
        if (sub_r > sub_l) {
            msd_radix_sort_impl(arr, buffer, sub_l, sub_r, depth + 1, with_switch);
        }
    }
}
