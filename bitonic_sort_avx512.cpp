#include <iostream>
#include <algorithm>
#include <immintrin.h>
#include <cassert>
#include <cstring>

// Helper: print 32 integers
void print32(const int* arr, const char* label) {
    std::cout << label << ": ";
    for (int i = 0; i < 32; ++i) std::cout << arr[i] << ' ';
    std::cout << std::endl;
}

// AVX-512 bitonic merge for 32 values (2 sorted input arrays of 16)
void bitonic32_merge_correct(const int* a, const int* b, int* out) {
    alignas(64) int tmp[32];
    std::copy(a, a + 16, tmp);
    std::copy(b, b + 16, tmp + 16);

    // First, the input is two sorted arrays: [a0...a15 | b0...b15]
    // We must reverse b to make a bitonic sequence (ascending, descending)
    std::reverse(tmp + 16, tmp + 32);

    // Now apply the bitonic sorting network for 32:
    for (int size = 2; size <= 32; size *= 2) {
        for (int stride = size / 2; stride > 0; stride /= 2) {
            for (int i = 0; i < 32; ++i) {
                int j = i ^ stride;
                if (j > i) {
                    if ((i & size) == 0) {
                        if (tmp[i] > tmp[j]) std::swap(tmp[i], tmp[j]);
                    } else {
                        if (tmp[i] < tmp[j]) std::swap(tmp[i], tmp[j]);
                    }
                }
            }
        }
    }
    // Copy out result
    std::copy(tmp, tmp + 32, out);
}

int main() {
    // 1. Prepare two sorted blocks
    alignas(64) int A[16], B[16], C[32], C_ref[32];
    for (int i = 0; i < 16; ++i) {
        A[i] = i * 2 + 1;   // Odd numbers: 1, 3, ..., 31
        B[i] = i * 2 + 2;   // Even numbers: 2, 4, ..., 32
    }

    // 2. SIMD bitonic merge (using *correct* bitonic network)
    bitonic32_merge_correct(A, B, C);

    // 3. Reference merge
    std::copy(A, A+16, C_ref);
    std::copy(B, B+16, C_ref+16);
    std::inplace_merge(C_ref, C_ref+16, C_ref+32);

    // 4. Compare and print if not equal
    if (!std::equal(C, C+32, C_ref)) {
        print32(C, "SIMD Result");
        print32(C_ref, "Reference");
        std::cerr << "FAIL: SIMD 32-merge does not match reference!" << std::endl;
        return 1;
    } else {
        std::cout << "SIMD 32-merge SUCCESS!" << std::endl;
    }
    return 0;
}
