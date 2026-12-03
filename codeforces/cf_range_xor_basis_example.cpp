// Classic Codeforces Pattern: Maximum XOR over subrange [l, r] using Persistent Binary Trie
#include "../templates/persistent_ds.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    cp::PersistentXorTrie trie;
    std::vector<int> roots(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        uint32_t x; std::cin >> x;
        roots[i] = trie.insert(roots[i - 1], x);
    }
    while (q--) {
        int l, r; uint32_t x;
        std::cin >> l >> r >> x;
        std::cout << trie.maxXor(roots[l - 1], roots[r], x) << "\n";
    }
    return 0;
}
