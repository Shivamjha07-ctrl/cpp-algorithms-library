#pragma once

#include <algorithm>
#include <stack>
#include <vector>

namespace cp {

// Tarjan's Strongly Connected Components
class TarjanSCC {
public:
    explicit TarjanSCC(int n) : n_(n), adj_(n), disc_(n, -1), low_(n, 0), onStack_(n, false), comp_(n, -1) {}

    void addEdge(int u, int v) { adj_[u].push_back(v); }

    int run() {
        for (int i = 0; i < n_; ++i) {
            if (disc_[i] == -1) dfs(i);
        }
        return sccCount_;
    }

    int componentOf(int u) const { return comp_[u]; }

private:
    int n_, timer_ = 0, sccCount_ = 0;
    std::vector<std::vector<int>> adj_;
    std::vector<int> disc_, low_;
    std::vector<bool> onStack_;
    std::stack<int> st_;
    std::vector<int> comp_;

    void dfs(int u) {
        disc_[u] = low_[u] = timer_++;
        st_.push(u);
        onStack_[u] = true;
        for (int v : adj_[u]) {
            if (disc_[v] == -1) {
                dfs(v);
                low_[u] = std::min(low_[u], low_[v]);
            } else if (onStack_[v]) {
                low_[u] = std::min(low_[u], disc_[v]);
            }
        }
        if (low_[u] == disc_[u]) {
            while (true) {
                int v = st_.top(); st_.pop();
                onStack_[v] = false;
                comp_[v] = sccCount_;
                if (v == u) break;
            }
            ++sccCount_;
        }
    }
};

// Heavy-Light Decomposition (LCA & Path Decomposition)
class HLD {
public:
    explicit HLD(int n)
        : adj_(n), parent_(n, -1), depth_(n, 0), heavy_(n, -1), head_(n, 0), pos_(n, 0), curPos_(0) {}

    void addEdge(int u, int v) {
        adj_[u].push_back(v);
        adj_[v].push_back(u);
    }

    void build(int root = 0) {
        dfs(root);
        decompose(root, root);
    }

    int lca(int u, int v) const {
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] > depth_[head_[v]]) u = parent_[head_[u]];
            else v = parent_[head_[v]];
        }
        return depth_[u] < depth_[v] ? u : v;
    }

private:
    std::vector<std::vector<int>> adj_;
    std::vector<int> parent_, depth_, heavy_, head_, pos_;
    int curPos_;

    int dfs(int u) {
        int size = 1, maxSub = 0;
        for (int v : adj_[u]) {
            if (v == parent_[u]) continue;
            parent_[v] = u;
            depth_[v] = depth_[u] + 1;
            int sub = dfs(v);
            size += sub;
            if (sub > maxSub) { maxSub = sub; heavy_[u] = v; }
        }
        return size;
    }

    void decompose(int u, int h) {
        head_[u] = h;
        pos_[u] = curPos_++;
        if (heavy_[u] != -1) decompose(heavy_[u], h);
        for (int v : adj_[u]) {
            if (v != parent_[u] && v != heavy_[u]) decompose(v, v);
        }
    }
};

} // namespace cp
