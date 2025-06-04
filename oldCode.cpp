#include <iostream>
#include <algorithm>
#include <chrono>
#include <random>
#include <cassert>
#include <cstring>
#include <immintrin.h>

// SIMD selection sort for 16 elements using AVX-512 load/store (showing vectorization)
void simd_selection_sort16(int* arr) {
    // Load 16 integers into AVX-512 register
    __m512i v = _mm512_load_epi32(arr);
    alignas(64) int temp[16];
    _mm512_store_epi32(temp, v);

    // Scalar selection sort in temp
    for (int i = 0; i < 15; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < 16; ++j) {
            if (temp[j] < temp[min_idx]) min_idx = j;
        }
        std::swap(temp[i], temp[min_idx]);
    }

    // Store sorted values back with AVX-512
    v = _mm512_load_epi32(temp);
    _mm512_store_epi32(arr, v);
}

// Scalar merge: merges two sorted blocks of length len
void merge_blocks(const int* left, const int* right, int* out, int len) {
    int i = 0, j = 0, k = 0;
    while (i < len && j < len) {
        if (left[i] < right[j])
            out[k++] = left[i++];
        else
            out[k++] = right[j++];
    }
    while (i < len) out[k++] = left[i++];
    while (j < len) out[k++] = right[j++];
}

// Align helpers
int* aligned_malloc(size_t n) {
    void* p = nullptr;
    if (posix_memalign(&p, 64, n * sizeof(int)) != 0) p = nullptr;
    return reinterpret_cast<int*>(p);
}
void aligned_free(int* p) { free(p); }

bool is_sorted(const int* arr, int n) {
    for (int i = 1; i < n; ++i)
        if (arr[i - 1] > arr[i]) return false;
    return true;
}

// Blockwise merge sort with AVX-512 block sort
void blockwise_merge_sort_avx512(int* arr, int n, int block_size = 16) {
    // 1. SIMD sort every block of 16 (uses AVX-512 load/store)
    for (int i = 0; i < n; i += block_size)
        simd_selection_sort16(arr + i);

    // 2. Iterative block-wise merge (scalar)
    int* buf = aligned_malloc(n);
    for (int size = block_size; size < n; size *= 2) {
        for (int i = 0; i < n; i += 2 * size) {
            if (i + 2 * size <= n) {
                merge_blocks(arr + i, arr + i + size, buf + i, size);
            } else if (i + size < n) {
                int left_size = size;
                int right_size = n - (i + size);
                merge_blocks(arr + i, arr + i + size, buf + i, right_size);
            } else {
                std::copy(arr + i, arr + n, buf + i);
            }
        }
        std::memcpy(arr, buf, n * sizeof(int));
    }
    aligned_free(buf);
}

int main() {
    constexpr int n = 1 << 15; // 32768, must be multiple of 16
    int* data = aligned_malloc(n);
    int* ref = aligned_malloc(n);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < n; ++i)
        data[i] = dist(rng);

    std::memcpy(ref, data, n * sizeof(int));

    auto t1 = std::chrono::high_resolution_clock::now();
    blockwise_merge_sort_avx512(data, n, 16);
    auto t2 = std::chrono::high_resolution_clock::now();

    bool ok = is_sorted(data, n);
    std::cout << "Blockwise Merge Sort (AVX-512 block sort, scalar merge) " << (ok ? "SUCCESS" : "FAIL") << std::endl;
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    std::cout << "Blockwise Merge Sort Time: " << ms << " ms" << std::endl;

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
