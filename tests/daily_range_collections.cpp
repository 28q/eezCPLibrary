#include "../daily/data-structure/BucketMultiset.hpp"
#include "../daily/data-structure/CartesianTree.hpp"
#include "../daily/data-structure/FenwickTree2D.hpp"
#include "../daily/data-structure/RangeModeIndex.hpp"
#include "../daily/data-structure/SegmentTreeBeats.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
std::mt19937 rng(548921);
int rnd(int n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); }

void check_fenwick() {
    for (int k = 0; k < 320; ++k) {
        int h = rnd(24), w = rnd(24);
        std::vector a(h, std::vector<long long>(w));
        for (auto& row : a) for (auto& x : row) x = rnd(201) - 100;
        FenwickTree2D<long long> built(a), t(h, w);
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            assert(built.get(y, x) == a[y][x]);
            t.add(y, x, a[y][x]);
        }
        for (int j = 0; j < 160; ++j) {
            int y = rnd(h + 1), x = rnd(w + 1), Y = rnd(h + 1), X = rnd(w + 1);
            if (j % 4 == 0 && y < h && x < w) {
                auto v = rnd(201) - 100;
                if (j % 8) { t.add(y, x, v); a[y][x] += v; }
                else { t.set(y, x, v); a[y][x] = v; }
            }
            if (y > Y) std::swap(y, Y);
            if (x > X) std::swap(x, X);
            long long expected = 0;
            for (int i = y; i < Y; ++i) for (int c = x; c < X; ++c) expected += a[i][c];
            assert(t.sum(y, x, Y, X) == expected);
        }
    }
    FenwickTree2D<int> empty(std::numeric_limits<std::size_t>::max(), 0);
    assert(empty.prefix_sum(empty.height(), 0) == 0);
    bool thrown = false;
    try { FenwickTree2D<int> oversized(empty.height(), 2); } catch (const std::length_error&) { thrown = true; }
    assert(thrown);
}
void check_beats() {
    using V = long long;
    for (int it = 0; it < 550; ++it) {
        int n = rnd(110);
        std::vector<V> a(n);
        for (auto& x : a) x = rnd(201) - 100;
        SegmentTreeBeats s(a);
        for (int j = 0; j < 330; ++j) {
            int l = rnd(n + 1), r = rnd(n + 1);
            if (l > r) std::swap(l, r);
            V x = rnd(501) - 250;
            int op = rnd(5);
            if (op == 0) { s.add(l, r, x); for (int k = l; k < r; ++k) a[k] += x; }
            if (op == 1) { s.chmin(l, r, x); for (int k = l; k < r; ++k) a[k] = std::min(a[k], x); }
            if (op == 2) { s.chmax(l, r, x); for (int k = l; k < r; ++k) a[k] = std::max(a[k], x); }
            if (op >= 3 || j % 15 == 0) {
                auto out = s.fold(l, r);
                assert(out.sum == std::accumulate(a.begin() + l, a.begin() + r, V{}));
                assert(out.min.has_value() == (l < r) && out.max.has_value() == (l < r));
                if (l < r) {
                    assert(out.min == *std::min_element(a.begin() + l, a.begin() + r));
                    assert(out.max == *std::max_element(a.begin() + l, a.begin() + r));
                }
            }
        }
    }
    const V lo = std::numeric_limits<V>::min(), hi = std::numeric_limits<V>::max();
    SegmentTreeBeats extremos({lo, hi});
    assert(extremos.fold(0, 2).sum == -1);
    extremos.chmax(0, 1, lo + 5);
    extremos.chmin(1, 2, hi - 7);
    assert(extremos.fold(0, 2).sum == -3);
}
void check_mode() {
    for (int it = 0; it < 480; ++it) {
        int n = rnd(230), kinds = 1 + rnd(250);
        std::vector<int> a(n);
        for (auto& x : a) x = rnd(kinds) - 90;
        RangeModeIndex<int> up(a);
        RangeModeIndex<int, std::greater<int>> down(a);
        for (int j = 0; j < 220; ++j) {
            int l = rnd(n + 1), r = rnd(n + 1);
            if (l > r) std::swap(l, r);
            auto x = up.mode(l, r);
            auto y = down.mode(l, r);
            if (l == r) { assert(!x && !y); continue; }
            std::map<int, std::size_t> c;
            for (int k = l; k < r; ++k) ++c[a[k]];
            std::size_t count = 0;
            int min = 0, max = 0;
            for (auto [k, v] : c) {
                if (v > count) { min = max = k; count = v; }
                else if (v == count) max = k;
            }
            assert(x && x->value == min && x->frequency == count);
            assert(y && y->value == max && y->frequency == count);
        }
    }
}
void check_cartesian() {
    for (int it = 0; it < 1200; ++it) {
        int n = rnd(300);
        std::vector<int> a(n);
        for (auto& x : a) x = rnd(17);
        auto less = [&](int x, int y) { return (it % 2) ? x < y : x > y; };
        const auto t = cartesian_tree(a, less);
        auto dfs = [&](auto&& self, std::size_t l, std::size_t r, std::size_t p, std::size_t v) -> void {
            if (l == r) { assert(v == a.size()); return; }
            auto m = static_cast<std::size_t>(std::min_element(a.begin() + l, a.begin() + r, less) - a.begin());
            assert(m == v && t.parent[v] == p);
            self(self, l, m, v, t.left[v]); self(self, m + 1, r, v, t.right[v]);
        };
        dfs(dfs, 0, a.size(), a.size(), t.root);
    }
    std::vector<int> same(250000, 1);
    auto t = cartesian_tree(same);
    assert(t.root == 0 && t.parent.back() == same.size() - 2);
}
void check_buckets() {
    auto cmp = std::greater<std::string>{};
    BucketMultiset<std::string, decltype(cmp)> b(cmp);
    std::vector<std::string> a;
    for (int i = 0; i < 65000; ++i) {
        auto s = std::to_string(rnd(3000));
        auto it = std::lower_bound(a.begin(), a.end(), s, cmp);
        if ((i / 4000) % 2 ? rnd(3) == 0 : rnd(3) != 0) {
            b.insert(s); a.insert(it, s);
        } else {
            bool exists = it != a.end() && *it == s;
            assert(b.erase_one(s) == exists);
            if (exists) a.erase(it);
        }
        auto q = std::to_string(rnd(3000));
        auto l = std::lower_bound(a.begin(), a.end(), q, cmp);
        auto r = std::upper_bound(a.begin(), a.end(), q, cmp);
        std::size_t k = rng() % (a.size() + 1);
        assert(b.size() == a.size() && b.rank(q) == static_cast<std::size_t>(l - a.begin()));
        assert(b.upper_rank(q) == static_cast<std::size_t>(r - a.begin()));
        assert(b.count(q) == static_cast<std::size_t>(r - l));
        assert(b.kth(k) == (k == a.size() ? std::optional<std::string>{} : a[k]));
    }
    BucketMultiset<bool> bits(std::vector<bool>{true,false,true});
    bits.insert(false);
    assert(bits.kth(1) == false && bits.erase_one(true) && bits.count(true) == 1);
}
int main() { check_fenwick(); check_beats(); check_mode(); check_cartesian(); check_buckets(); }
