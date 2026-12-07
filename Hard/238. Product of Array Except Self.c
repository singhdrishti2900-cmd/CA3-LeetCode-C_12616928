#pragma GCC optimize("O3")
#pragma GCC target("avx2")
#include <immintrin.h>
#include <stdlib.h>

int* productExceptSelf(int* nums, int numsSize, int* returnSize) {
    int n = numsSize;
    int* res = malloc(n * sizeof(int));
    *returnSize = n;
    const __m256i ONE  = _mm256_set1_epi32(1);
    const __m256i idx3 = _mm256_setr_epi32(0, 0, 0, 0, 3, 3, 3, 3);
    const __m256i idx4 = _mm256_setr_epi32(4, 4, 4, 4, 0, 0, 0, 0);

    /* ---- Pass 1: res[i] = nums[0] * ... * nums[i-1] ---- */
    res[0] = 1;
    unsigned p = 1;                  // carry: product of everything processed so far
    int m = n - 1, i = 0;            // we scan nums[0..n-2] and write to res[1..n-1]
    for (; i + 8 <= m; i += 8) {
        __m256i x = _mm256_loadu_si256((const __m256i*)(nums + i));
        // prefix product inside each half: shift by 1 lane, then 2 (fill = 1)
        x = _mm256_mullo_epi32(x, _mm256_alignr_epi8(x, ONE, 12));
        x = _mm256_mullo_epi32(x, _mm256_alignr_epi8(x, ONE, 8));
        // high half also multiplies by the low half's total (lane 3)
        x = _mm256_mullo_epi32(x, _mm256_blend_epi32(ONE,
                _mm256_permutevar8x32_epi32(x, idx3), 0xF0));
        unsigned total = (unsigned)_mm256_extract_epi32(x, 7);   // block product
        _mm256_storeu_si256((__m256i*)(res + 1 + i),
                _mm256_mullo_epi32(x, _mm256_set1_epi32((int)p)));
        p *= total;                  // cheap scalar carry: the only cross-block step
    }
    for (; i < m; i++) { p *= (unsigned)nums[i]; res[i + 1] = (int)p; }

    /* ---- Pass 2: res[i] *= nums[i+1] * ... * nums[n-1], right to left ---- */
    unsigned s = 1;                  // carry: product of everything to the right
    int j = n - 1;                   // block = nums[j-7..j], fixes res[j-8..j-1]
    for (; j - 8 >= 0; j -= 8) {
        __m256i x = _mm256_loadu_si256((const __m256i*)(nums + j - 7));
        // suffix product: same trick mirrored, so shift lanes the other way
        x = _mm256_mullo_epi32(x, _mm256_alignr_epi8(ONE, x, 4));
        x = _mm256_mullo_epi32(x, _mm256_alignr_epi8(ONE, x, 8));
        // low half also multiplies by the high half's total (lane 4)
        x = _mm256_mullo_epi32(x, _mm256_blend_epi32(ONE,
                _mm256_permutevar8x32_epi32(x, idx4), 0x0F));
        unsigned total = (unsigned)_mm256_cvtsi256_si32(x);      // lane 0 = block product
        x = _mm256_mullo_epi32(x, _mm256_set1_epi32((int)s));
        __m256i r = _mm256_loadu_si256((const __m256i*)(res + j - 8));
        _mm256_storeu_si256((__m256i*)(res + j - 8), _mm256_mullo_epi32(r, x));
        s *= total;
    }
    for (; j >= 1; j--) { s *= (unsigned)nums[j]; res[j - 1] = (int)((unsigned)res[j - 1] * s); }
    return res;
}
