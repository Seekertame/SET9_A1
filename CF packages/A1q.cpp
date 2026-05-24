#include <iostream>
#include <string>
#include <vector>

int char_at(const std::string &s, const int depth) {
    if (depth < static_cast<int>(s.size())) {
        return static_cast<unsigned char>(s[depth]);
    }

    return -1;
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
    } else if ((mid_c <= first_c && first_c <= mid_c) ||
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
        int curr_c = char_at(arr[curr], depth);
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

    string_quick_sort(arr, 0, n - 1, 0);

    for (const std::string &s: arr) {
        std::cout << s << '\n';
    }

    return 0;
}
