#pragma once

#include <unordered_set>
#include <vector>

namespace cp {

// Compute Sprague-Grundy (Nimber) values for subtraction games with allowed move set
inline std::vector<int> computeGrundy(int maxN, const std::vector<int>& moves) {
    std::vector<int> g(maxN + 1, 0);
    for (int n = 1; n <= maxN; ++n) {
        std::unordered_set<int> reachable;
        for (int m : moves) {
            if (n >= m) reachable.insert(g[n - m]);
        }
        int mex = 0;
        while (reachable.count(mex)) ++mex;
        g[n] = mex;
    }
    return g;
}

} // namespace cp
