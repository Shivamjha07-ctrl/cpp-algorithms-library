// AtCoder Library Practice Pattern: Exact Polynomial Convolution mod 998244353 using NTT
#include "../templates/modint_ntt.hpp"
#include <iostream>
#include <vector>

int main() {
    using mint = cp::ModInt<998244353U>;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    int sz = 1;
    while (sz < n + m) sz <<= 1;
    std::vector<mint> a(sz), b(sz);
    for (int i = 0; i < n; ++i) { int x; std::cin >> x; a[i] = x; }
    for (int i = 0; i < m; ++i) { int x; std::cin >> x; b[i] = x; }
    cp::ntt(a, false); cp::ntt(b, false);
    for (int i = 0; i < sz; ++i) a[i] *= b[i];
    cp::ntt(a, true);
    for (int i = 0; i < n + m - 1; ++i) std::cout << a[i].v << (i + 1 == n + m - 1 ? '\n' : ' ');
    return 0;
}
