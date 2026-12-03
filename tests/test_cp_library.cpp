#include "fft_ntt.hpp"
#include "game_theory.hpp"
#include "graph_decompositions.hpp"
#include "network_flows.hpp"
#include "number_theory.hpp"
#include "persistent_ds.hpp"
#include "segment_tree.hpp"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    // 1. Lazy Segment Tree
    cp::LazySegmentTree st(5);
    st.build({1, 2, 3, 4, 5});
    st.rangeAdd(1, 3, 10);
    assert(st.rangeSum(0, 4) == 45);
    assert(st.rangeSum(1, 2) == 25);

    // 2. Persistent Segment Tree
    cp::PersistentSegTree pst(5);
    int r0 = 0;
    int r1 = pst.update(r0, 2, 7);
    int r2 = pst.update(r1, 4, 5);
    assert(pst.query(r1, 0, 4) == 7);
    assert(pst.query(r2, 0, 4) == 12);

    // 3. FFT Polynomial Multiplication: (1 + 2x + 3x^2) * (4 + 5x) = 4 + 13x + 22x^2 + 15x^3
    auto poly = cp::multiplyPolynomials({1, 2, 3}, {4, 5});
    assert(poly == (std::vector<long long>{4, 13, 22, 15}));

    // 4. Dinic Max Flow
    cp::Dinic dinic(4);
    dinic.addEdge(0, 1, 10);
    dinic.addEdge(0, 2, 5);
    dinic.addEdge(1, 2, 15);
    dinic.addEdge(1, 3, 5);
    dinic.addEdge(2, 3, 10);
    assert(dinic.maxFlow(0, 3) == 15);

    // 5. Tarjan SCC & HLD LCA
    cp::TarjanSCC scc(4);
    scc.addEdge(0, 1); scc.addEdge(1, 2); scc.addEdge(2, 0); scc.addEdge(2, 3);
    assert(scc.run() == 2);
    assert(scc.componentOf(0) == scc.componentOf(2));
    assert(scc.componentOf(0) != scc.componentOf(3));

    cp::HLD hld(5);
    hld.addEdge(0, 1); hld.addEdge(0, 2); hld.addEdge(1, 3); hld.addEdge(1, 4);
    hld.build(0);
    assert(hld.lca(3, 4) == 1);
    assert(hld.lca(3, 2) == 0);

    // 6. Miller-Rabin Primality
    assert(cp::isPrime(1000000007ULL));
    assert(!cp::isPrime(1000000009ULL * 3ULL));

    // 7. Persistent XOR Trie
    cp::PersistentXorTrie trie;
    std::vector<int> roots(1, 0);
    for (uint32_t v : {3U, 10U, 5U, 25U, 2U, 8U}) roots.push_back(trie.insert(roots.back(), v));
    assert(trie.maxXor(roots[0], roots[6], 5U) == (25U ^ 5U));

    // 8. Sprague-Grundy
    auto g = cp::computeGrundy(10, {1, 3, 4});
    assert(g[0] == 0 && g[2] == 0 && g[7] == 0);

    std::cout << "[PASS] All Online Judges CP Library tests passed!\n";
    return 0;
}
