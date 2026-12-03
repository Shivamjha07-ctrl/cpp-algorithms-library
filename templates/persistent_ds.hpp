#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace cp {

// Persistent Binary Trie for Maximum XOR over array subranges [l, r]
class PersistentXorTrie {
public:
    static constexpr int BITS = 30;
    struct Node {
        std::array<int, 2> ch{0, 0};
        int count = 0;
    };

    PersistentXorTrie() { nodes_.push_back(Node{}); }

    int insert(int prevRoot, uint32_t val) {
        int newRoot = clone(prevRoot);
        int cur = newRoot;
        nodes_[cur].count++;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (val >> b) & 1U;
            int nxt = clone(nodes_[cur].ch[bit]);
            nodes_[cur].ch[bit] = nxt;
            cur = nxt;
            nodes_[cur].count++;
        }
        return newRoot;
    }

    uint32_t maxXor(int rootL, int rootR, uint32_t x) const {
        uint32_t ans = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (x >> b) & 1U;
            int want = bit ^ 1;
            int cnt = nodes_[nodes_[rootR].ch[want]].count - nodes_[nodes_[rootL].ch[want]].count;
            if (cnt > 0) {
                ans |= (1U << b);
                rootL = nodes_[rootL].ch[want];
                rootR = nodes_[rootR].ch[want];
            } else {
                rootL = nodes_[rootL].ch[bit];
                rootR = nodes_[rootR].ch[bit];
            }
        }
        return ans;
    }

private:
    std::vector<Node> nodes_;

    int clone(int idx) {
        nodes_.push_back(nodes_[idx]);
        return static_cast<int>(nodes_.size()) - 1;
    }
};

} // namespace cp
