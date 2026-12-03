#pragma once

#include <algorithm>
#include <limits>
#include <queue>
#include <vector>

namespace cp {

class Dinic {
public:
    struct Edge { int to, rev; long long cap; };

    explicit Dinic(int n) : adj_(n), level_(n), ptr_(n) {}

    void addEdge(int u, int v, long long cap) {
        adj_[u].push_back({v, static_cast<int>(adj_[v].size()), cap});
        adj_[v].push_back({u, static_cast<int>(adj_[u].size()) - 1, 0});
    }

    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            std::fill(ptr_.begin(), ptr_.end(), 0);
            while (long long pushed = dfs(s, t, std::numeric_limits<long long>::max())) {
                flow += pushed;
            }
        }
        return flow;
    }

private:
    std::vector<std::vector<Edge>> adj_;
    std::vector<int> level_, ptr_;

    bool bfs(int s, int t) {
        std::fill(level_.begin(), level_.end(), -1);
        std::queue<int> q;
        level_[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const auto& e : adj_[u]) {
                if (e.cap > 0 && level_[e.to] == -1) {
                    level_[e.to] = level_[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level_[t] != -1;
    }

    long long dfs(int u, int t, long long pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int& cid = ptr_[u]; cid < static_cast<int>(adj_[u].size()); ++cid) {
            auto& e = adj_[u][cid];
            if (level_[e.to] != level_[u] + 1 || e.cap == 0) continue;
            long long tr = dfs(e.to, t, std::min(pushed, e.cap));
            if (tr == 0) continue;
            e.cap -= tr;
            adj_[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    }
};

} // namespace cp
