#ifndef SET9_A1_STRING_SORT_TESTER_H
#define SET9_A1_STRING_SORT_TESTER_H

#include "sort_result.h"

#include <functional>
#include <string>
#include <vector>

class StringSortTester {
public:
    SortResult measure(
        const std::string &algorithm_name,
        std::vector<std::string> data
    );

    void standard_quick_sort(std::vector<std::string> &arr);

    void standard_merge_sort(std::vector<std::string> &arr);

    void string_quick_sort(std::vector<std::string> &arr);

    void string_merge_sort(std::vector<std::string> &arr);

    void msd_radix_sort(std::vector<std::string> &arr);

    void msd_radix_quick_sort(std::vector<std::string> &arr);

private:
    int64_t comparisons_ = 0;

    int compare_strings(const std::string &a, const std::string &b);

    void standard_quick_sort_impl(std::vector<std::string> &arr, int l, int r);

    void standard_merge_impl(std::vector<std::string> &arr, std::vector<std::string> &buffer,
                             int l, int mid, int r);

    void standard_merge_sort_impl(std::vector<std::string> &arr, std::vector<std::string> &buffer,
                                  int l, int r);

    void string_quick_sort_impl(std::vector<std::string> &arr, int l, int r, int depth);

    struct LcpResult {
        int order;
        int lcp;
    };

    LcpResult lcp_compare(const std::string &a, const std::string &b, int known_lcp);

    void string_merge_impl(std::vector<std::string> &strings, std::vector<int> &lcp,
                           std::vector<std::string> &buffer_strings, std::vector<int> &buffer_lcp,
                           int l, int mid, int r);

    void string_merge_sort_impl(std::vector<std::string> &strings, std::vector<int> &lcp,
                                std::vector<std::string> &buffer_strings, std::vector<int> &buffer_lcp,
                                int l, int r);

    void msd_radix_sort_impl(std::vector<std::string> &arr, std::vector<std::string> &buffer,
                             int l, int r, int depth, bool with_switch);
};

#endif //SET9_A1_STRING_SORT_TESTER_H
