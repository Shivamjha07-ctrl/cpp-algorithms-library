#pragma once

#include <cstdint>
#include <vector>

namespace cp {

// Range Add + Range Sum Lazy Segment Tree
class LazySegmentTree {
public:
    explicit LazySegmentTree(int n) : n_(n), tree_(4 * n, 0), lazy_(4 * n, 0) {}

    void build(const std::vector<long long>& a) { build(1, 0, n_ - 1, a); }
    void rangeAdd(int l, int r, long long val) { update(1, 0, n_ - 1, l, r, val); }
    long long rangeSum(int l, int r) { return query(1, 0, n_ - 1, l, r); }

private:
    int n_;
    std::vector<long long> tree_, lazy_;

    void build(int idx, int l, int r, const std::vector<long long>& a) {
        if (l == r) { tree_[idx] = a[l]; return; }
        int mid = (l + r) / 2;
        build(idx * 2, l, mid, a);
        build(idx * 2 + 1, mid + 1, r, a);
        tree_[idx] = tree_[idx * 2] + tree_[idx * 2 + 1];
    }

    void push(int idx, int l, int r) {
        if (lazy_[idx] != 0) {
            int mid = (l + r) / 2;
            tree_[idx * 2] += lazy_[idx] * (mid - l + 1);
            lazy_[idx * 2] += lazy_[idx];
            tree_[idx * 2 + 1] += lazy_[idx] * (r - mid);
            lazy_[idx * 2 + 1] += lazy_[idx];
            lazy_[idx] = 0;
        }
    }

    void update(int idx, int l, int r, int ql, int qr, long long val) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) {
            tree_[idx] += val * (r - l + 1);
            lazy_[idx] += val;
            return;
        }
        push(idx, l, r);
        int mid = (l + r) / 2;
        update(idx * 2, l, mid, ql, qr, val);
        update(idx * 2 + 1, mid + 1, r, ql, qr, val);
        tree_[idx] = tree_[idx * 2] + tree_[idx * 2 + 1];
    }

    long long query(int idx, int l, int r, int ql, int qr) {
        if (ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return tree_[idx];
        push(idx, l, r);
        int mid = (l + r) / 2;
        return query(idx * 2, l, mid, ql, qr) + query(idx * 2 + 1, mid + 1, r, ql, qr);
    }
};

// Persistent Segment Tree (Point Update, Historical Range Sum)
class PersistentSegTree {
public:
    struct Node { int l = 0, r = 0; long long sum = 0; };

    explicit PersistentSegTree(int n) : n_(n) { nodes_.push_back({0, 0, 0}); }

    int update(int prevRoot, int pos, long long delta) {
        return updateImpl(prevRoot, 0, n_ - 1, pos, delta);
    }

    long long query(int root, int ql, int qr) const {
        return queryImpl(root, 0, n_ - 1, ql, qr);
    }

private:
    int n_;
    std::vector<Node> nodes_;

    int updateImpl(int prev, int l, int r, int pos, long long delta) {
        int cur = static_cast<int>(nodes_.size());
        nodes_.push_back(nodes_[prev]);
        nodes_[cur].sum += delta;
        if (l == r) return cur;
        int mid = (l + r) / 2;
        if (pos <= mid) {
            int nl = updateImpl(nodes_[prev].l, l, mid, pos, delta);
            nodes_[cur].l = nl;
        } else {
            int nr = updateImpl(nodes_[prev].r, mid + 1, r, pos, delta);
            nodes_[cur].r = nr;
        }
        return cur;
    }

    long long queryImpl(int cur, int l, int r, int ql, int qr) const {
        if (!cur || ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return nodes_[cur].sum;
        int mid = (l + r) / 2;
        return queryImpl(nodes_[cur].l, l, mid, ql, qr) +
               queryImpl(nodes_[cur].r, mid + 1, r, ql, qr);
    }
};

} // namespace cp
