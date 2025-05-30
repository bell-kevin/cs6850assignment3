#include <iostream>
#include <algorithm>
#include <chrono>
#include <random>
#include <cassert>
#include <cstring>

// Scalar, sorts up if dir==true, down otherwise
void bitonic_merge(int* arr, int n, bool dir) {
    if (n <= 1) return;
    int m = n / 2;
    for (int i = 0; i < m; ++i) {
        if ((arr[i] > arr[i + m]) == dir)
            std::swap(arr[i], arr[i + m]);
    }
    bitonic_merge(arr, m, dir);
    bitonic_merge(arr + m, m, dir);
}

// Scalar bitonic sort (calls merge, recursive)
void bitonic_sort(int* arr, int n, bool dir) {
    if (n <= 1) return;
    int m = n / 2;
    bitonic_sort(arr, m, true);      // Sort in ascending order
    bitonic_sort(arr + m, m, false); // Sort in descending order
    bitonic_merge(arr, n, dir);
}

// Wrapper for std::aligned_alloc and correct pointer freeing
int* aligned_malloc(size_t n) {
    void* p = nullptr;
    if (posix_memalign(&p, 64, n * sizeof(int)) != 0) p = nullptr;
    return reinterpret_cast<int*>(p);
}

void aligned_free(int* p) {
    free(p);
}

// Utility: Validate that array is sorted
bool is_sorted(const int* arr, int n) {
    for (int i = 1; i < n; ++i)
        if (arr[i - 1] > arr[i])
            return false;
    return true;
}

int main() {
    constexpr int n = 1 << 15;
    int* data = aligned_malloc(n);
    int* ref = aligned_malloc(n);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < n; ++i)
        data[i] = dist(rng);

    std::memcpy(ref, data, n * sizeof(int));

    auto t1 = std::chrono::high_resolution_clock::now();
    bitonic_sort(data, n, true);
    auto t2 = std::chrono::high_resolution_clock::now();

    bool ok = is_sorted(data, n);
    std::cout << "Bitonic Scalar Sort " << (ok ? "SUCCESS" : "FAIL") << std::endl;
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    std::cout << "Bitonic Scalar Sort Time: " << ms << " ms" << std::endl;

    t1 = std::chrono::high_resolution_clock::now();
    std::stable_sort(ref, ref + n);
    t2 = std::chrono::high_resolution_clock::now();

    ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    std::cout << "std::stable_sort Time: " << ms << " ms" << std::endl;

    assert(std::equal(data, data + n, ref));
    aligned_free(data);
    aligned_free(ref);
    return 0;
}
