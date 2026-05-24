#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct LcpResult {
    int order;
    int lcp;
};

LcpResult lcp_compare(const std::string &a, const std::string &b, const int known_lcp) {
    const int len_a = static_cast<int>(a.size());
    const int len_b = static_cast<int>(b.size());
    const int min_len = std::min(len_a, len_b);

    int i = known_lcp;
    while (i < min_len && a[i] == b[i]) {
        ++i;
    }

    if (i == min_len) {
        if (len_a == len_b) return {0, i};
        return {len_a < len_b ? -1 : 1, i};
    }

    return {static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[i]) ? -1 : 1, i};
}

void string_merge(
    std::vector<std::string> &strings,
    std::vector<int> &lcp,
    std::vector<std::string> &buffer_strings,
    std::vector<int> &buffer_lcp,
    int l, int mid, int r
) {
    int i = l;
    int j = mid + 1;
    int out = l;

    while (i <= mid && j <= r) {
        if (lcp[i] > lcp[j]) {
            buffer_strings[out] = std::move(strings[i]);
            buffer_lcp[out] = lcp[i];
            ++i;

        } else if (lcp[i] < lcp[j]) {
            buffer_strings[out] = std::move(strings[j]);
            buffer_lcp[out] = lcp[j];
            ++j;

        } else {
            const auto [order, new_lcp] = lcp_compare(strings[i], strings[j], lcp[i]);

            if (order < 0) {
                buffer_strings[out] = std::move(strings[i]);
                buffer_lcp[out] = lcp[i];
                lcp[j] = new_lcp;
                ++i;

            } else {
                buffer_strings[out] = std::move(strings[j]);
                buffer_lcp[out] = lcp[j];
                lcp[i] = new_lcp;
                ++j;

            }
        }
        ++out;
    }

    while (i <= mid) {
        buffer_strings[out] = std::move(strings[i]);
        buffer_lcp[out] = lcp[i];
        ++i;
        ++out;

    }
    while (j <= r) {
        buffer_strings[out] = std::move(strings[j]);
        buffer_lcp[out] = lcp[j];
        ++j;
        ++out;

    }

    for (int k = l; k <= r; ++k) {
        strings[k] = std::move(buffer_strings[k]);
        lcp[k] = buffer_lcp[k];
    }
}

void string_merge_sort(
    std::vector<std::string> &strings,
    std::vector<int> &lcp,
    std::vector<std::string> &buffer_strings,
    std::vector<int> &buffer_lcp,
    int l, int r
) {
    if (l >= r) return;

    const int mid = l + (r - l) / 2;

    string_merge_sort(strings, lcp, buffer_strings, buffer_lcp, l, mid);
    string_merge_sort(strings, lcp, buffer_strings, buffer_lcp, mid + 1, r);
    string_merge(strings, lcp, buffer_strings, buffer_lcp, l, mid, r);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore();

    std::vector<std::string> strings(n);
    for (int i = 0; i < n; ++i) {
        std::getline(std::cin, strings[i]);
    }

    if (n > 0) {
        std::vector lcp(n, 0);
        std::vector<std::string> buffer_strings(n);
        std::vector buffer_lcp(n, 0);

        string_merge_sort(strings, lcp, buffer_strings, buffer_lcp, 0, n - 1);
    }

    for (const std::string &s: strings) {
        std::cout << s << '\n';
    }

    return 0;
}
