#include <iostream>
#include <algorithm>
#include <chrono>
#include <random>
#include <cassert>
#include <cstring>
#include <vector>
#include <iomanip>
#include <immintrin.h>
#include <omp.h>

// Simple scalar selection sort for 16 elements.
static inline void selectionSort16(int* arr) {
    for (int i = 0; i < 15; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < 16; ++j)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        std::swap(arr[i], arr[min_idx]);
    }
}

// 32-wide bitonic sorter following Chhugani et al.
static inline void bitonicSort32(__m512i a, __m512i b, __m512i& out1, __m512i& out2) {
    // Reverse indices for the first step (L1)
    const __m512i rev = _mm512_setr_epi32(15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0);
    // Permutation tables generated from Figure 5 of Chhugani et al.
    // L2
    const __m512i idx1_a = _mm512_set_epi32(23,22,21,20,19,18,17,16,7,6,5,4,3,2,1,0);
    const __m512i idx1_b = _mm512_set_epi32(31,30,29,28,27,26,25,24,15,14,13,12,11,10,9,8);
    // L3
    const __m512i idx2_a = _mm512_set_epi32(27,26,25,24,11,10,9,8,19,18,17,16,3,2,1,0);
    const __m512i idx2_b = _mm512_set_epi32(31,30,29,28,15,14,13,12,23,22,21,20,7,6,5,4);
    // L4
    const __m512i idx3_a = _mm512_set_epi32(29,28,13,12,25,24,9,8,21,20,5,4,17,16,1,0);
    const __m512i idx3_b = _mm512_set_epi32(31,30,15,14,27,26,11,10,23,22,7,6,19,18,3,2);
    // L5
    const __m512i idx4_a = _mm512_set_epi32(30,14,28,12,26,10,24,8,22,6,20,4,18,2,16,0);
    const __m512i idx4_b = _mm512_set_epi32(31,15,29,13,27,11,25,9,23,7,21,5,19,3,17,1);
    // Output permutation (final merge)
    const __m512i out_idx1 = _mm512_set_epi32(23,7,22,6,21,5,20,4,19,3,18,2,17,1,16,0);
    const __m512i out_idx2 = _mm512_set_epi32(31,15,30,14,29,13,28,12,27,11,26,10,25,9,24,8);

    b = _mm512_permutexvar_epi32(rev, b);
    __m512i low  = _mm512_min_epi32(a, b);
    __m512i high = _mm512_max_epi32(a, b);

    a = _mm512_permutex2var_epi32(low, idx1_a, high);
    b = _mm512_permutex2var_epi32(low, idx1_b, high);

    low  = _mm512_min_epi32(a, b);
    high = _mm512_max_epi32(a, b);

    a = _mm512_permutex2var_epi32(low, idx2_a, high);
    b = _mm512_permutex2var_epi32(low, idx2_b, high);

    low  = _mm512_min_epi32(a, b);
    high = _mm512_max_epi32(a, b);

    a = _mm512_permutex2var_epi32(low, idx3_a, high);
    b = _mm512_permutex2var_epi32(low, idx3_b, high);

    low  = _mm512_min_epi32(a, b);
    high = _mm512_max_epi32(a, b);

    a = _mm512_permutex2var_epi32(low, idx4_a, high);
    b = _mm512_permutex2var_epi32(low, idx4_b, high);

    low  = _mm512_min_epi32(a, b);
    high = _mm512_max_epi32(a, b);

    out1 = _mm512_permutex2var_epi32(low, out_idx1, high);
    out2 = _mm512_permutex2var_epi32(low, out_idx2, high);
}

// Sort a block of 32 integers using the bitonic network.
static inline void sortBlock32(int* ptr) {
    selectionSort16(ptr);
    selectionSort16(ptr + 16);
    __m512i a = _mm512_load_epi32(ptr);
    __m512i b = _mm512_load_epi32(ptr + 16);
    __m512i o1, o2;
    bitonicSort32(a, b, o1, o2);
    _mm512_store_epi32(ptr, o1);
    _mm512_store_epi32(ptr + 16, o2);
}

// Iteratively sort the entire array (n must be multiple of 32).
void bitonicVectorSort(int* arr, int n) {
    assert(n % 32 == 0);
    std::cout << "Initial block sort (size 32)" << std::endl;
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i += 32)
        sortBlock32(arr + i);

    std::vector<int> buf(n);
    for (int size = 32; size < n; size *= 2) {
        std::cout << "Merging blocks of " << size << " into " << size * 2 << "..." << std::endl;
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < n; i += 2 * size) {
            int l   = i;
            int mid = std::min(i + size, n);
            int r   = std::min(i + 2 * size, n);
            std::merge(arr + l, arr + mid, arr + mid, arr + r, buf.data() + l);
        }
        std::memcpy(arr, buf.data(), n * sizeof(int));
    }
}

bool isSorted(const int* arr, int n) {
    for (int i = 1; i < n; ++i)
        if (arr[i-1] > arr[i]) return false;
    return true;
}

static void runUnitTests() {
    std::cout << "Running unit tests..." << std::endl;
    {
        std::cout << "  Test descending 32 elements" << std::endl;
        alignas(64) int arr[32];
        for (int i = 0; i < 32; ++i) arr[i] = 31 - i;
        bitonicVectorSort(arr, 32);
        assert(isSorted(arr, 32));
    }
    {
        std::cout << "  Test ascending 32 elements" << std::endl;
        alignas(64) int arr[32];
        for (int i = 0; i < 32; ++i) arr[i] = i;
        bitonicVectorSort(arr, 32);
        assert(isSorted(arr, 32));
    }
    {
        std::cout << "  Test random 64 elements" << std::endl;
        alignas(64) int arr[64];
        std::mt19937 rng(42);
        std::uniform_int_distribution<int> dist(0, 1000);
        for (int i = 0; i < 64; ++i) arr[i] = dist(rng);
        bitonicVectorSort(arr, 64);
        assert(isSorted(arr, 64));
    }
    std::cout << "Unit tests passed" << std::endl;
}

int main() {
    const int n = 1 << 24; // 16,777,216 numbers
    std::cout << "Allocating arrays with " << n << " integers" << std::endl;
    std::cout << "Using up to " << omp_get_max_threads() << " threads" << std::endl;
    int* data = (int*)aligned_alloc(64, n * sizeof(int));
    int* ref  = (int*)aligned_alloc(64, n * sizeof(int));

    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(0, 1'000'000);
    for (int i = 0; i < n; ++i) {
        int v = dist(rng);
        data[i] = v;
        ref[i]  = v;
    }

    runUnitTests();

    std::cout << "Sorting " << n << " random integers..." << std::endl;

    auto t1 = std::chrono::high_resolution_clock::now();
    bitonicVectorSort(data, n);
    auto t2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> ms = t2 - t1;
    std::cout << "Bitonic vector sort time: " << ms.count() << " ms" << std::endl;
    std::cout << "Verification: "
              << (isSorted(data, n) ? "sorted" : "NOT sorted") << std::endl;

    t1 = std::chrono::high_resolution_clock::now();
    std::stable_sort(ref, ref + n);
    t2 = std::chrono::high_resolution_clock::now();
    ms = t2 - t1;
    std::cout << "std::stable_sort time: " << ms.count() << " ms" << std::endl;
    std::cout << "Results match: " << (std::equal(data, data + n, ref) ? "yes" : "NO") << std::endl;

    assert(std::equal(data, data + n, ref));

    free(data);
    free(ref);
    return 0;
}
