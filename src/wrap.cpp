#include <cstdint>
#include <immintrin.h>

extern "C" size_t __cdecl __wrap_strlen(const char *s){
  const __m128i *vp =((__m128i*)s)-4, all0 = (__m128i){0};
  __m128i v0,v1,v2,v3,v;
  do{
    vp+=4;
    v = v0 = _mm_cmpeq_epi8(_mm_loadu_si128(vp+0),all0);
    v|= v1 = _mm_cmpeq_epi8(_mm_loadu_si128(vp+1),all0);
    v|= v2 = _mm_cmpeq_epi8(_mm_loadu_si128(vp+2),all0);
    v|= v3 = _mm_cmpeq_epi8(_mm_loadu_si128(vp+3),all0);
  }while(!(_mm_movemask_epi8(v)));
  uint64_t m = (uint64_t)_mm_movemask_epi8(v0) | ((uint64_t)_mm_movemask_epi8(v1)<<16) |
    ((uint64_t)_mm_movemask_epi8(v2)<<32) | ((uint64_t)_mm_movemask_epi8(v3)<<48);
  return (char*)vp - s + __builtin_ctzll(m);
}

extern "C" int __cdecl __wrap_strcmp(const char *s0, const char *s1) {
    const __m128i *lp = (const __m128i *)s0;
    const __m128i *rp = (const __m128i *)s1;

    const __m128i zero = _mm_setzero_si128();
    size_t i = 0;

    while (1) {
        __m128i l = _mm_loadu_si128(lp + i);
        __m128i r = _mm_loadu_si128(rp + i);

        __m128i diff = _mm_xor_si128(l, r);

        __m128i null_mask = _mm_cmpeq_epi8(l, zero);

        __m128i stop_mask = _mm_or_si128(diff, null_mask);

        if (!_mm_testz_si128(stop_mask, stop_mask)) {
            unsigned int m = _mm_movemask_epi8(stop_mask);
            int index = __builtin_ctz(m);

            const unsigned char* p0 =
                reinterpret_cast<const unsigned char*>(s0) + i * 16;
            const unsigned char* p1 =
                reinterpret_cast<const unsigned char*>(s1) + i * 16;

            int val = (int)p0[index] - (int)p1[index];
            return (val > 0) - (val < 0);
        }

        ++i;
    }
}

extern "C" char* __cdecl __wrap_strstr(const char* Str, const char* SubStr) {
    if (!*SubStr) return (char*)Str;

    __m128i needle = _mm_loadu_si128((const __m128i*)SubStr);
    const int mode = _SIDD_CMP_EQUAL_ORDERED | _SIDD_BIT_MASK | _SIDD_MASKED_POSITIVE_POLARITY;

    const char* s = Str;
    while (true) {
        __m128i hay = _mm_loadu_si128((const __m128i*)s);

        int idx = _mm_cmpistri(needle, hay, mode);
        bool found_null = _mm_cmpistrz(needle, hay, mode);

        if (idx < 16) {
            const char* candidate = s + idx;
            const char* p = candidate;
            const char* q = SubStr;

            while (*q && *p == *q) {
                p++; q++;

                if (!*q || *p != *q) break;
                p++; q++;

                if (!*q || *p != *q) break;
                p++; q++;

                if (!*q || *p != *q) break;
                p++; q++;
            }
            if (!*q) return (char*)candidate;

            s = candidate + 1;
            continue;
        }

        if (found_null) break;

        s += 16;
    }

    return nullptr;
}

inline int trailing_memcmp(const void* s1, const void* s2, size_t n) {
    const uint8_t *p1 = (const uint8_t*)s1, *p2 = (const uint8_t*)s2;

    if (n >= 8) {
        uint64_t a, b;
        __builtin_memcpy(&a, p1, 8); __builtin_memcpy(&b, p2, 8);
        if (a != b) {
            return __builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 8, 8); __builtin_memcpy(&b, p2 + n - 8, 8);
        return (a == b) ? 0 : (__builtin_bswap64(a) > __builtin_bswap64(b) ? 1 : -1);
    }

    if (n >= 4) {
        uint32_t a, b;
        __builtin_memcpy(&a, p1, 4); __builtin_memcpy(&b, p2, 4);
        if (a != b) {
            return __builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 4, 4); __builtin_memcpy(&b, p2 + n - 4, 4);
        return (a == b) ? 0 : (__builtin_bswap32(a) > __builtin_bswap32(b) ? 1 : -1);
    }

    if (n >= 2) {
        uint16_t a, b;
        __builtin_memcpy(&a, p1, 2); __builtin_memcpy(&b, p2, 2);
        if (a != b) {
            return __builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1;
        }

        __builtin_memcpy(&a, p1 + n - 2, 2); __builtin_memcpy(&b, p2 + n - 2, 2);
        return (a == b) ? 0 : (__builtin_bswap16(a) > __builtin_bswap16(b) ? 1 : -1);
    }

    return n ? (int)*p1 - (int)*p2 : 0;
}

extern "C" int __cdecl __wrap_memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    while (n >= 16) {
        __m128i v1 = _mm_loadu_si128((const __m128i *)p1);
        __m128i v2 = _mm_loadu_si128((const __m128i *)p2);
        __m128i cmp = _mm_cmpeq_epi8(v1, v2);
        uint32_t mask = _mm_movemask_epi8(cmp);

        if (mask != 0xFFFF) {
            uint32_t first_mismatch = __builtin_ctz(~mask);
            return (int)p1[first_mismatch] - (int)p2[first_mismatch];
        }
        p1 += 16;
        p2 += 16;
        n -= 16;
    }

    return trailing_memcmp(p1, p2, n);
}
