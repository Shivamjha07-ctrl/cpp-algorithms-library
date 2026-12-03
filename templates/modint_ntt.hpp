#pragma once

#include <cstdint>
#include <vector>

namespace cp {

template <uint32_t MOD = 998244353U>
struct ModInt {
    uint32_t v = 0;
    ModInt(int64_t x = 0) {
        int64_t m = x % static_cast<int64_t>(MOD);
        if (m < 0) m += MOD;
        v = static_cast<uint32_t>(m);
    }
    ModInt& operator+=(ModInt o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    ModInt& operator-=(ModInt o) { v = (v >= o.v) ? (v - o.v) : (v + MOD - o.v); return *this; }
    ModInt& operator*=(ModInt o) { v = static_cast<uint32_t>((1ULL * v * o.v) % MOD); return *this; }
    friend ModInt operator+(ModInt a, ModInt b) { return a += b; }
    friend ModInt operator-(ModInt a, ModInt b) { return a -= b; }
    friend ModInt operator*(ModInt a, ModInt b) { return a *= b; }
    ModInt pow(uint64_t e) const {
        ModInt r(1), b(*this);
        while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
        return r;
    }
    ModInt inv() const { return pow(MOD - 2); }
};

// Exact Number Theoretic Transform (NTT) modulo 998244353 (primitive root g = 3)
inline void ntt(std::vector<ModInt<998244353U>>& a, bool invert) {
    using mint = ModInt<998244353U>;
    int n = static_cast<int>(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        mint wlen = mint(3).pow((998244353U - 1) / len);
        if (invert) wlen = wlen.inv();
        for (int i = 0; i < n; i += len) {
            mint w(1);
            for (int j = 0; j < len / 2; ++j) {
                mint u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        mint invN = mint(n).inv();
        for (auto& x : a) x *= invN;
    }
}

} // namespace cp
