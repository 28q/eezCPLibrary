#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineIntervalScheduling.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html
#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Record edits in chronological order, then solve all snapshots together.
// O(Q log^2 Q) total time, O(Q) space. No endpoint compression by the caller.
class OfflineIntervalScheduling {
    struct Job { long long l, r; int first, past; };
    std::vector<Job> jobs;
    int edits = 0;
    static constexpr int live = std::numeric_limits<int>::max();

    // Implicit splay storing the projection of the parent's candidate list.
    // A zero sum is also a lazy clear. All nodes die with this one projection.
    struct Bits {
        struct Node {
            int child[2]{}, parent = 0, size = 0, sum = 0, bit = 0;
        };
        std::vector<Node> t;
        int root = 0;
        explicit Bits(std::size_t n) {
            t.reserve(n + 2);
            t.emplace_back();
            append(1);
        }
        int size() const { return t[root].size; }
        int ones() const { return t[root].sum; }
        void pull(int x) {
            auto& a = t[x];
            a.size = 1 + t[a.child[0]].size + t[a.child[1]].size;
            a.sum = a.bit + t[a.child[0]].sum + t[a.child[1]].sum;
        }
        void clear(int x) { t[x].bit = t[x].sum = 0; }
        void push(int x) {
            if (!t[x].sum) {
                clear(t[x].child[0]);
                clear(t[x].child[1]);
            }
        }
        void attach(int x, int d, int y) {
            t[x].child[d] = y;
            if (y) t[y].parent = x;
        }
        void rotate(int x) {
            int p = t[x].parent, g = t[p].parent;
            int d = t[p].child[1] == x;
            if (g) attach(g, t[g].child[1] == p, x);
            else t[x].parent = 0;
            attach(p, d, t[x].child[!d]);
            attach(x, !d, p);
            pull(p);
            pull(x);
        }
        // Splay the k-th element (one-based). All spine tags are pushed
        // on descent, before any rotation can change a subtree.
        void select(int k) {
            int x = root;
            for (;;) {
                push(x);
                int r = t[t[x].child[0]].size + 1;
                if (k == r) break;
                x = t[x].child[k > r];
                if (k > r) k -= r;
            }
            while (int p = t[x].parent) {
                int g = t[p].parent;
                if (g) rotate((t[p].child[1] == x) == (t[g].child[1] == p) ? p : x);
                rotate(x);
            }
            root = x;
        }
        void append(int bit) {
            int x = int(t.size());
            t.emplace_back();
            t[x].bit = bit;
            attach(x, 0, root);
            pull(x);
            root = x;
        }
        // Project a prefix. If the parent keeps its slots we may only
        // clear them; a parent merge actually removes them from the list.
        int prefix(int p, bool drop, bool zero) {
            if (!p) return 0;
            select(p);
            auto& a = t[root];
            int v = a.bit + t[a.child[0]].sum;
            if (drop) {
                root = a.child[1];
                t[root].parent = 0;
            } else if (zero) {
                clear(a.child[0]);
                a.bit = 0;
                pull(root);
            }
            return v;
        }
        int shift(int k) {
            int b = k % size(), v = k / size() * ones();
            if (!b) return v;
            select(b);
            int x = root;
            root = t[x].child[1];
            t[root].parent = 0;
            t[x].child[1] = 0;
            pull(x);
            v += t[x].sum;
            select(size());
            attach(root, 1, x);
            pull(root);
            return v;
        }
    };
    static constexpr int merge = -1, rotate = -2;
    struct Op { int id, p; }; // job id if undecided, otherwise merge/rotate
    using Program = std::vector<Op>;

    Program project(const Program& parent, int l, int r) const {
        Bits bits(parent.size());
        Program out;
        auto spin = [&](int k) {
            if (!k) return;
            if (!out.empty() && out.back().id == rotate) out.back().p += k;
            else out.push_back({rotate, k});
        };
        for (auto [id, p] : parent) {
            if (id == rotate) {
                spin(bits.shift(p));
                continue;
            }
            if (id >= 0) {
                const auto& j = jobs[id];
                if (j.past <= l || r <= j.first) {
                    bits.append(0);
                    continue;
                }
                if (l < j.first || j.past < r) {
                    out.push_back({id, bits.prefix(p, false, false)});
                    bits.append(1);
                    continue;
                }
            }
            int v = bits.prefix(p, id == merge, true);
            bits.append(v > 0);
            if (v == 1) spin(1);
            if (v > 1) out.push_back({merge, v});
        }
        return out;
    }
    void divide(int l, int r, const Program& parent, std::vector<int>& ans) const {
        auto ops = project(parent, l, r);
        if (l + 1 == r) {
            ans[l] = ops.empty() ? 0 : ops.front().p;
            return;
        }
        int m = l + (r - l) / 2;
        divide(l, m, ops, ans);
        divide(m, r, ops, ans);
    }

public:
    int insert(long long l, long long r) {
        if (l >= r) throw std::invalid_argument("expected l < r");
        jobs.push_back({l, r, edits, live});
        ++edits;
        return int(jobs.size()) - 1;
    }
    bool erase(int id) {
        if (id < 0 || id >= int(jobs.size()) || jobs[id].past != live) return false;
        jobs[id].past = edits++;
        return true;
    }
    std::vector<int> solve() const {
        if (!edits) return {};
        std::vector<int> order(jobs.size());
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int a, int b) {
            return jobs[a].r == jobs[b].r ? a < b : jobs[a].r < jobs[b].r;
        });
        std::vector<long long> ends;
        Program all;
        for (int i : order) {
            int p = 1 + int(std::upper_bound(ends.begin(), ends.end(), jobs[i].l) - ends.begin());
            all.push_back({i, p});
            ends.push_back(jobs[i].r);
        }
        std::vector<int> ans(edits);
        divide(0, edits, all, ans);
        return ans;
    }
};

} // namespace eez::fast
