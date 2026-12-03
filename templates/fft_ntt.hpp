#pragma once

#include <cmath>
#include <complex>
#include <vector>

namespace cp {

using cd = std::complex<double>;
constexpr double PI = 3.14159265358979323846;

inline void fft(std::vector<cd>& a, bool invert) {
    int n = static_cast<int>(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(std::cos(ang), std::sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; ++j) {
                cd u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (cd& x : a) x /= n;
    }
}

inline std::vector<long long> multiplyPolynomials(const std::vector<long long>& a,
                                                  const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < static_cast<int>(a.size() + b.size())) n <<= 1;
    fa.resize(n);
    fb.resize(n);
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; ++i) fa[i] *= fb[i];
    fft(fa, true);
    std::vector<long long> res(a.size() + b.size() - 1);
    for (size_t i = 0; i < res.size(); ++i) res[i] = std::llround(fa[i].real());
    return res;
}

} // namespace cp
