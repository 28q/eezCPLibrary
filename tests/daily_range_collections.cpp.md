---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/BucketMultiset.hpp
    title: "\u672A\u767B\u9332\u306E\u30AD\u30FC\u3092\u6271\u3046\u9806\u4F4D\u4ED8\
      \u304D\u591A\u91CD\u96C6\u5408"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/CartesianTree.hpp
    title: "Cartesian \u6728\uFF08\u6DFB\u5B57\u9806\u3068\u6700\u5C0F\u5024\u306E\
      \u30D2\u30FC\u30D7\u9806\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/FenwickTree2D.hpp
    title: "2\u6B21\u5143 Fenwick \u6728\uFF08\u5BC6\u306A\u683C\u5B50\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeModeIndex.hpp
    title: "\u9759\u7684\u533A\u9593\u6700\u983B\u5024\uFF08\u7167\u4F1A\u306E\u4E8B\
      \u524D\u767B\u9332\u4E0D\u8981\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTreeBeats.hpp
    title: "\u533A\u9593 min\u30FBmax\u30FB\u52A0\u7B97\u66F4\u65B0\u3068\u533A\u9593\
      \u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/BucketMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BucketMultiset.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass BucketMultiset {\n\
    \    using S = std::size_t;\n    Less less_;\n    S n_ = 0, base_ = 0, width_\
    \ = 1;\n    std::vector<std::vector<T>> buckets_;\n\n    bool eq(const T& a, const\
    \ T& b) const { return !less_(a, b) && !less_(b, a); }\n\n    void reset(std::vector<T>\
    \ sorted) {\n        base_ = n_;\n        width_ = 1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(n_)));\n        buckets_.clear();\n        for (S i = 0; i < n_;) {\n\
    \            S end = i + std::min(width_, n_ - i);\n            auto& b = buckets_.emplace_back();\n\
    \            b.reserve(end - i);\n            for (; i < end; ++i) b.push_back(std::move(sorted[i]));\n\
    \        }\n    }\n    void rebuild() {\n        std::vector<T> sorted;\n    \
    \    sorted.reserve(n_);\n        for (auto& b : buckets_)\n            for (auto&&\
    \ x : b) sorted.push_back(std::move(x));\n        reset(std::move(sorted));\n\
    \    }\n    S location(const T& x) const {\n        for (S i = 0; i < buckets_.size();\
    \ ++i)\n            if (!less_(buckets_[i].back(), x)) return i;\n        return\
    \ buckets_.empty() ? 0 : buckets_.size() - 1;\n    }\n\npublic:\n    explicit\
    \ BucketMultiset(Less less = {}) : less_(std::move(less)) {}\n    explicit BucketMultiset(std::vector<T>\
    \ a, Less less = {})\n        : less_(std::move(less)), n_(a.size()) {\n     \
    \   std::stable_sort(a.begin(), a.end(), less_);\n        reset(std::move(a));\n\
    \    }\n    S size() const { return n_; }\n    bool empty() const { return n_\
    \ == 0; }\n    void insert(T x) {\n        if (buckets_.empty()) buckets_.emplace_back();\n\
    \        // Find the first possible bucket, or the last bucket when the key exceeds\
    \ them all.\n        S i = buckets_.front().empty() ? 0 : location(x);\n     \
    \   auto& b = buckets_[i];\n        b.insert(std::lower_bound(b.begin(), b.end(),\
    \ x, less_), std::move(x));\n        ++n_;\n        if (!base_ || n_ - std::min(base_,\
    \ n_) > base_ || b.size() / 4 >= width_) rebuild();\n    }\n    bool erase_one(const\
    \ T& x) {\n        if (empty()) return false;\n        auto i = location(x);\n\
    \        auto& b = buckets_[i];\n        auto it = std::lower_bound(b.begin(),\
    \ b.end(), x, less_);\n        if (it == b.end() || !eq(*it, x)) return false;\n\
    \        b.erase(it);\n        --n_;\n        if (b.empty()) buckets_.erase(buckets_.begin()\
    \ + i);\n        if (n_ < base_ / 2) rebuild();\n        return true;\n    }\n\
    \    S rank(const T& x) const {\n        S out = 0;\n        for (const auto&\
    \ b : buckets_) {\n            if (!less_(b.back(), x))\n                return\
    \ out + static_cast<S>(std::lower_bound(b.begin(), b.end(), x, less_) - b.begin());\n\
    \            out += b.size();\n        }\n        return out;\n    }\n    S upper_rank(const\
    \ T& x) const {\n        S out = 0;\n        for (const auto& b : buckets_) {\n\
    \            if (less_(x, b.back()))\n                return out + static_cast<S>(std::upper_bound(b.begin(),\
    \ b.end(), x, less_) - b.begin());\n            out += b.size();\n        }\n\
    \        return out;\n    }\n    S count(const T& x) const { return upper_rank(x)\
    \ - rank(x); }\n    std::optional<T> kth(S k) const {\n        for (const auto&\
    \ b : buckets_) {\n            if (k < b.size()) return b[k];\n            k -=\
    \ b.size();\n        }\n        return std::nullopt;\n    }\n    std::optional<T>\
    \ lower_bound(const T& x) const { return kth(rank(x)); }\n    std::optional<T>\
    \ upper_bound(const T& x) const { return kth(upper_rank(x)); }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/data-structure/CartesianTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html\n\
    #line 6 \"daily/data-structure/CartesianTree.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct CartesianTree {\n    // The index n represents an absent node, including\
    \ root for an empty input.\n    std::size_t root;\n    std::vector<std::size_t>\
    \ parent, left, right;\n};\n\ntemplate<class Seq, class Less = std::less<>>\n\
    CartesianTree cartesian_tree(const Seq& a, Less less = {}) {\n    const std::size_t\
    \ n = a.size();\n    CartesianTree out{n, std::vector<std::size_t>(n, n),\n  \
    \                       std::vector<std::size_t>(n, n), std::vector<std::size_t>(n,\
    \ n)};\n    std::vector<std::size_t> spine;\n    for (std::size_t i = 0; i < n;\
    \ ++i) {\n        auto last = n;\n        while (!spine.empty() && less(a[i],\
    \ a[spine.back()])) {\n            last = spine.back();\n            spine.pop_back();\n\
    \        }\n        if (!spine.empty()) {\n            out.parent[i] = spine.back();\n\
    \            out.right[spine.back()] = i;\n        } else out.root = i;\n    \
    \    if (last != n) {\n            out.left[i] = last;\n            out.parent[last]\
    \ = i;\n        }\n        spine.push_back(i);\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree2D.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree2D.hpp.html\n\
    #line 4 \"daily/data-structure/FenwickTree2D.hpp\"\n#include <stdexcept>\n#line\
    \ 6 \"daily/data-structure/FenwickTree2D.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass FenwickTree2D {\n    using S = std::size_t;\n    S h_, w_;\n    std::vector<T>\
    \ a_;\n\n    static S lowbit(S i) { return i & (S(0) - i); }\n    T& cell(S y,\
    \ S x) { return a_[(y - 1) * w_ + x - 1]; }\n    const T& cell(S y, S x) const\
    \ { return a_[(y - 1) * w_ + x - 1]; }\n\npublic:\n    FenwickTree2D(S height,\
    \ S width) : h_(height), w_(width) {\n        if (w_ && h_ > a_.max_size() / w_)\
    \ throw std::length_error(\"FenwickTree2D dimensions\");\n        a_.resize(h_\
    \ * w_);\n    }\n    explicit FenwickTree2D(const std::vector<std::vector<T>>&\
    \ grid)\n        : FenwickTree2D(grid.size(), grid.empty() ? 0 : grid.front().size())\
    \ {\n        for (S y = 0; y < h_; ++y) {\n            if (grid[y].size() != w_)\
    \ throw std::invalid_argument(\"FenwickTree2D ragged input\");\n            for\
    \ (S x = 0; x < w_; ++x) cell(y + 1, x + 1) = grid[y][x];\n        }\n       \
    \ if (a_.empty()) return;\n        for (S x = 1; x <= w_; ++x)\n            if\
    \ (lowbit(x) <= w_ - x)\n                for (S y = 1; y <= h_; ++y) cell(y, x\
    \ + lowbit(x)) += cell(y, x);\n        for (S y = 1; y <= h_; ++y)\n         \
    \   if (lowbit(y) <= h_ - y)\n                for (S x = 1; x <= w_; ++x) cell(y\
    \ + lowbit(y), x) += cell(y, x);\n    }\n    S height() const { return h_; }\n\
    \    S width() const { return w_; }\n    void add(S y, S x, const T& delta) {\n\
    \        if (y >= h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\"\
    );\n        for (S i = y + 1;; i += lowbit(i)) {\n            for (S j = x + 1;;\
    \ j += lowbit(j)) {\n                cell(i, j) += delta;\n                if\
    \ (lowbit(j) > w_ - j) break;\n            }\n            if (lowbit(i) > h_ -\
    \ i) break;\n        }\n    }\n    T prefix_sum(S y, S x) const {\n        if\
    \ (y > h_ || x > w_) throw std::out_of_range(\"FenwickTree2D prefix\");\n    \
    \    T out{};\n        if (!x) return out;\n        for (S i = y; i; i -= lowbit(i))\n\
    \            for (S j = x; j; j -= lowbit(j)) out += cell(i, j);\n        return\
    \ out;\n    }\n    T sum(S y0, S x0, S y1, S x1) const {\n        if (y0 > y1\
    \ || x0 > x1) throw std::out_of_range(\"FenwickTree2D rectangle\");\n        return\
    \ (prefix_sum(y1, x1) - prefix_sum(y0, x1))\n             - (prefix_sum(y1, x0)\
    \ - prefix_sum(y0, x0));\n    }\n    T get(S y, S x) const {\n        if (y >=\
    \ h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\");\n        return\
    \ sum(y, x, y + 1, x + 1);\n    }\n    void set(S y, S x, const T& value) { add(y,\
    \ x, value - get(y, x)); }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RangeModeIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html\n\
    #line 11 \"daily/data-structure/RangeModeIndex.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class T, class Less = std::less<T>>\nclass RangeModeIndex {\n    using\
    \ S = std::size_t;\n    Less less_;\n    S width_, blocks_;\n    std::vector<T>\
    \ keys_;\n    std::vector<S> ids_, occurrence_, mode_;\n    std::vector<std::vector<S>>\
    \ positions_;\n\npublic:\n    struct Result { T value; S frequency; };\n\n   \
    \ explicit RangeModeIndex(const std::vector<T>& a, Less less = {})\n        :\
    \ less_(std::move(less)), width_(1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(a.size())))),\n          blocks_(a.size() / width_), keys_(a), ids_(a.size()),\
    \ occurrence_(a.size()) {\n        std::stable_sort(keys_.begin(), keys_.end(),\
    \ less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\n     \
    \       [&](const T& a, const T& b) { return !less_(a, b) && !less_(b, a); }),\
    \ keys_.end());\n        positions_.resize(keys_.size());\n        for (S i =\
    \ 0; i < a.size(); ++i) {\n            ids_[i] = static_cast<S>(std::lower_bound(keys_.begin(),\
    \ keys_.end(), a[i], less_) - keys_.begin());\n            occurrence_[i] = positions_[ids_[i]].size();\n\
    \            positions_[ids_[i]].push_back(i);\n        }\n        if (blocks_\
    \ && blocks_ > mode_.max_size() / blocks_) throw std::length_error(\"RangeModeIndex\"\
    );\n        mode_.resize(blocks_ * blocks_);\n        for (S i = 0; i < blocks_;\
    \ ++i) {\n            std::vector<S> counts(keys_.size());\n            S best\
    \ = ids_[i * width_];\n            for (S j = i * width_; j < blocks_ * width_;\
    \ ++j) {\n                S k = ids_[j];\n                ++counts[k];\n     \
    \           if (counts[k] > counts[best] || (counts[k] == counts[best] && k <\
    \ best)) best = k;\n                if (j % width_ == width_ - 1) mode_[i * blocks_\
    \ + j / width_] = best;\n            }\n        }\n    }\n    S size() const {\
    \ return ids_.size(); }\n    std::optional<Result> mode(S l, S r) const {\n  \
    \      if (l > r || r > size()) throw std::out_of_range(\"RangeModeIndex range\"\
    );\n        if (l == r) return std::nullopt;\n        S best = ids_[l], count\
    \ = 0;\n        const auto lo = l / width_ + (l % width_ != 0), hi = r / width_;\n\
    \        if (lo < hi) {\n            best = mode_[lo * blocks_ + hi - 1];\n  \
    \          const auto& p = positions_[best];\n            count = static_cast<S>(std::lower_bound(p.begin(),\
    \ p.end(), r)\n                                  - std::lower_bound(p.begin(),\
    \ p.end(), l));\n        }\n        auto consider = [&](S i, bool from_left) {\n\
    \            const S k = ids_[i], rank = occurrence_[i];\n            const auto&\
    \ p = positions_[k];\n            if (from_left ? (rank && p[rank - 1] >= l)\n\
    \                          : (rank + 1 < p.size() && p[rank + 1] < r)) return;\n\
    \            const S available = from_left ? p.size() - rank : rank + 1;\n   \
    \         auto exists = [&](S offset) {\n                return offset < available\
    \ && (from_left ? p[rank + offset] < r : p[rank - offset] >= l);\n           \
    \ };\n            if (count && !exists(count - 1)) return;\n            S f =\
    \ count;\n            while (exists(f)) ++f;\n            if (f > count || (f\
    \ == count && k < best)) { best = k; count = f; }\n        };\n        if (lo\
    \ < hi) {\n            for (S i = l; i < lo * width_; ++i) consider(i, true);\n\
    \            for (S i = r; i > hi * width_;) consider(--i, false);\n        }\
    \ else {\n            for (S i = l; i < r; ++i) consider(i, true);\n        }\n\
    \        return Result{keys_[best], count};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/SegmentTreeBeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html\n\
    #line 5 \"daily/data-structure/SegmentTreeBeats.hpp\"\n#include <limits>\n#line\
    \ 9 \"daily/data-structure/SegmentTreeBeats.hpp\"\n\nnamespace eez::daily {\n\n\
    // All signed arithmetic intermediates, including lazy propagation, must fit long\
    \ long.\nclass SegmentTreeBeats {\n    using V = long long;\n    using S = std::size_t;\n\
    \    struct Node {\n        V sum = 0, lo = 0, hi = 0, lazy = 0;\n        std::optional<V>\
    \ lo2, hi2;\n        S nlo = 0, nhi = 0;\n    };\n    S n_;\n    std::vector<Node>\
    \ t_;\n    static std::optional<V> next_min(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::min(*a, *b));\n\
    \    }\n    static std::optional<V> next_max(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::max(*a, *b));\n\
    \    }\n    void pull(S p) {\n        const auto& a = t_[p * 2];\n        const\
    \ auto& b = t_[p * 2 + 1];\n        auto& c = t_[p];\n        c.sum = a.sum +\
    \ b.sum;\n        c.lo = std::min(a.lo, b.lo);\n        c.hi = std::max(a.hi,\
    \ b.hi);\n        c.nlo = (a.lo == c.lo ? a.nlo : 0) + (b.lo == c.lo ? b.nlo :\
    \ 0);\n        c.nhi = (a.hi == c.hi ? a.nhi : 0) + (b.hi == c.hi ? b.nhi : 0);\n\
    \        c.lo2 = next_min(a.lo == c.lo ? a.lo2 : std::optional<V>(a.lo),\n   \
    \                      b.lo == c.lo ? b.lo2 : std::optional<V>(b.lo));\n     \
    \   c.hi2 = next_max(a.hi == c.hi ? a.hi2 : std::optional<V>(a.hi),\n        \
    \                 b.hi == c.hi ? b.hi2 : std::optional<V>(b.hi));\n    }\n   \
    \ void build(S p, S l, S r, const std::vector<V>& a) {\n        if (r - l == 1)\
    \ {\n            auto& b = t_[p];\n            b.sum = b.lo = b.hi = a[l];\n \
    \           b.nlo = b.nhi = 1;\n        } else {\n            S m = l + (r - l)\
    \ / 2;\n            build(p * 2, l, m, a);\n            build(p * 2 + 1, m, r,\
    \ a);\n            pull(p);\n        }\n    }\n    void add_node(S p, S n, V x)\
    \ {\n        auto& b = t_[p];\n        b.sum += static_cast<V>(n) * x;\n     \
    \   b.lo += x; b.hi += x;\n        if (b.lo2) *b.lo2 += x;\n        if (b.hi2)\
    \ *b.hi2 += x;\n        if (n > 1) b.lazy += x;\n    }\n    void cap_node(S p,\
    \ V x) {\n        auto& b = t_[p];\n        if (b.hi <= x) return;\n        b.sum\
    \ += (x - b.hi) * static_cast<V>(b.nhi);\n        if (b.lo == b.hi) b.lo = x;\n\
    \        else if (b.lo2 && *b.lo2 == b.hi) b.lo2 = x;\n        b.hi = x;\n   \
    \ }\n    void floor_node(S p, V x) {\n        auto& b = t_[p];\n        if (x\
    \ <= b.lo) return;\n        b.sum += (x - b.lo) * static_cast<V>(b.nlo);\n   \
    \     if (b.hi == b.lo) b.hi = x;\n        else if (b.hi2 && *b.hi2 == b.lo) b.hi2\
    \ = x;\n        b.lo = x;\n    }\n    void push(S p, S l, S m, S r) {\n      \
    \  auto& b = t_[p];\n        if (b.lazy) {\n            add_node(p * 2, m - l,\
    \ b.lazy);\n            add_node(p * 2 + 1, r - m, b.lazy);\n            b.lazy\
    \ = 0;\n        }\n        cap_node(p * 2, b.hi); cap_node(p * 2 + 1, b.hi);\n\
    \        floor_node(p * 2, b.lo); floor_node(p * 2 + 1, b.lo);\n    }\n    enum\
    \ class Op { add, chmin, chmax };\n    void update(S p, S l, S r, S a, S b, V\
    \ x, Op op) {\n        if (r <= a || b <= l) return;\n        const auto& u =\
    \ t_[p];\n        if (op == Op::chmin && u.hi <= x) return;\n        if (op ==\
    \ Op::chmax && x <= u.lo) return;\n        if (a <= l && r <= b) {\n         \
    \   if (op == Op::add) return add_node(p, r - l, x);\n            if (op == Op::chmin\
    \ && (!u.hi2 || *u.hi2 < x)) return cap_node(p, x);\n            if (op == Op::chmax\
    \ && (!u.lo2 || x < *u.lo2)) return floor_node(p, x);\n        }\n        S m\
    \ = l + (r - l) / 2;\n        push(p, l, m, r);\n        update(p * 2, l, m, a,\
    \ b, x, op);\n        update(p * 2 + 1, m, r, a, b, x, op);\n        pull(p);\n\
    \    }\n\npublic:\n    struct Summary { V sum = 0; std::optional<V> min, max;\
    \ };\n\nprivate:\n    Summary query(S p, S l, S r, S a, S b) {\n        if (r\
    \ <= a || b <= l) return {};\n        if (a <= l && r <= b) return {t_[p].sum,\
    \ t_[p].lo, t_[p].hi};\n        S m = l + (r - l) / 2;\n        push(p, l, m,\
    \ r);\n        auto x = query(p * 2, l, m, a, b), y = query(p * 2 + 1, m, r, a,\
    \ b);\n        return {x.sum + y.sum, next_min(x.min, y.min), next_max(x.max,\
    \ y.max)};\n    }\n    void check(S l, S r) const { if (l > r || r > n_) throw\
    \ std::out_of_range(\"SegmentTreeBeats range\"); }\n    void apply(S l, S r, V\
    \ x, Op op) {\n        check(l, r);\n        if (l < r) update(1, 0, n_, l, r,\
    \ x, op);\n    }\n\npublic:\n    explicit SegmentTreeBeats(const std::vector<V>&\
    \ a) : n_(a.size()) {\n        if (n_ > t_.max_size() / 4 || n_ > static_cast<S>(std::numeric_limits<V>::max()))\n\
    \            throw std::length_error(\"SegmentTreeBeats size\");\n        t_.resize(4\
    \ * n_);\n        if (n_) build(1, 0, n_, a);\n    }\n    S size() const { return\
    \ n_; }\n    void add(S l, S r, V x) { apply(l, r, x, Op::add); }\n    void chmin(S\
    \ l, S r, V x) { apply(l, r, x, Op::chmin); }\n    void chmax(S l, S r, V x) {\
    \ apply(l, r, x, Op::chmax); }\n    Summary fold(S l, S r) {\n        check(l,\
    \ r);\n        return l < r ? query(1, 0, n_, l, r) : Summary{};\n    }\n};\n\n\
    } // namespace eez::daily\n#line 7 \"tests/daily_range_collections.cpp\"\n#include\
    \ <cassert>\n#line 10 \"tests/daily_range_collections.cpp\"\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <string>\n#line 15 \"tests/daily_range_collections.cpp\"\
    \n\nusing namespace eez::daily;\nstd::mt19937 rng(548921);\nint rnd(int n) { return\
    \ static_cast<int>(rng() % static_cast<unsigned>(n)); }\n\nvoid check_fenwick()\
    \ {\n    for (int k = 0; k < 320; ++k) {\n        int h = rnd(24), w = rnd(24);\n\
    \        std::vector a(h, std::vector<long long>(w));\n        for (auto& row\
    \ : a) for (auto& x : row) x = rnd(201) - 100;\n        FenwickTree2D<long long>\
    \ built(a), t(h, w);\n        for (int y = 0; y < h; ++y) for (int x = 0; x <\
    \ w; ++x) {\n            assert(built.get(y, x) == a[y][x]);\n            t.add(y,\
    \ x, a[y][x]);\n        }\n        for (int j = 0; j < 160; ++j) {\n         \
    \   int y = rnd(h + 1), x = rnd(w + 1), Y = rnd(h + 1), X = rnd(w + 1);\n    \
    \        if (j % 4 == 0 && y < h && x < w) {\n                auto v = rnd(201)\
    \ - 100;\n                if (j % 8) { t.add(y, x, v); a[y][x] += v; }\n     \
    \           else { t.set(y, x, v); a[y][x] = v; }\n            }\n           \
    \ if (y > Y) std::swap(y, Y);\n            if (x > X) std::swap(x, X);\n     \
    \       long long expected = 0;\n            for (int i = y; i < Y; ++i) for (int\
    \ c = x; c < X; ++c) expected += a[i][c];\n            assert(t.sum(y, x, Y, X)\
    \ == expected);\n        }\n    }\n    FenwickTree2D<int> empty(std::numeric_limits<std::size_t>::max(),\
    \ 0);\n    assert(empty.prefix_sum(empty.height(), 0) == 0);\n    bool thrown\
    \ = false;\n    try { FenwickTree2D<int> oversized(empty.height(), 2); } catch\
    \ (const std::length_error&) { thrown = true; }\n    assert(thrown);\n}\nvoid\
    \ check_beats() {\n    using V = long long;\n    for (int it = 0; it < 550; ++it)\
    \ {\n        int n = rnd(110);\n        std::vector<V> a(n);\n        for (auto&\
    \ x : a) x = rnd(201) - 100;\n        SegmentTreeBeats s(a);\n        for (int\
    \ j = 0; j < 330; ++j) {\n            int l = rnd(n + 1), r = rnd(n + 1);\n  \
    \          if (l > r) std::swap(l, r);\n            V x = rnd(501) - 250;\n  \
    \          int op = rnd(5);\n            if (op == 0) { s.add(l, r, x); for (int\
    \ k = l; k < r; ++k) a[k] += x; }\n            if (op == 1) { s.chmin(l, r, x);\
    \ for (int k = l; k < r; ++k) a[k] = std::min(a[k], x); }\n            if (op\
    \ == 2) { s.chmax(l, r, x); for (int k = l; k < r; ++k) a[k] = std::max(a[k],\
    \ x); }\n            if (op >= 3 || j % 15 == 0) {\n                auto out =\
    \ s.fold(l, r);\n                assert(out.sum == std::accumulate(a.begin() +\
    \ l, a.begin() + r, V{}));\n                assert(out.min.has_value() == (l <\
    \ r) && out.max.has_value() == (l < r));\n                if (l < r) {\n     \
    \               assert(out.min == *std::min_element(a.begin() + l, a.begin() +\
    \ r));\n                    assert(out.max == *std::max_element(a.begin() + l,\
    \ a.begin() + r));\n                }\n            }\n        }\n    }\n    const\
    \ V lo = std::numeric_limits<V>::min(), hi = std::numeric_limits<V>::max();\n\
    \    SegmentTreeBeats extremos({lo, hi});\n    assert(extremos.fold(0, 2).sum\
    \ == -1);\n    extremos.chmax(0, 1, lo + 5);\n    extremos.chmin(1, 2, hi - 7);\n\
    \    assert(extremos.fold(0, 2).sum == -3);\n}\nvoid check_mode() {\n    for (int\
    \ it = 0; it < 480; ++it) {\n        int n = rnd(230), kinds = 1 + rnd(250);\n\
    \        std::vector<int> a(n);\n        for (auto& x : a) x = rnd(kinds) - 90;\n\
    \        RangeModeIndex<int> up(a);\n        RangeModeIndex<int, std::greater<int>>\
    \ down(a);\n        for (int j = 0; j < 220; ++j) {\n            int l = rnd(n\
    \ + 1), r = rnd(n + 1);\n            if (l > r) std::swap(l, r);\n           \
    \ auto x = up.mode(l, r);\n            auto y = down.mode(l, r);\n           \
    \ if (l == r) { assert(!x && !y); continue; }\n            std::map<int, std::size_t>\
    \ c;\n            for (int k = l; k < r; ++k) ++c[a[k]];\n            std::size_t\
    \ count = 0;\n            int min = 0, max = 0;\n            for (auto [k, v]\
    \ : c) {\n                if (v > count) { min = max = k; count = v; }\n     \
    \           else if (v == count) max = k;\n            }\n            assert(x\
    \ && x->value == min && x->frequency == count);\n            assert(y && y->value\
    \ == max && y->frequency == count);\n        }\n    }\n}\nvoid check_cartesian()\
    \ {\n    for (int it = 0; it < 1200; ++it) {\n        int n = rnd(300);\n    \
    \    std::vector<int> a(n);\n        for (auto& x : a) x = rnd(17);\n        auto\
    \ less = [&](int x, int y) { return (it % 2) ? x < y : x > y; };\n        const\
    \ auto t = cartesian_tree(a, less);\n        auto dfs = [&](auto&& self, std::size_t\
    \ l, std::size_t r, std::size_t p, std::size_t v) -> void {\n            if (l\
    \ == r) { assert(v == a.size()); return; }\n            auto m = static_cast<std::size_t>(std::min_element(a.begin()\
    \ + l, a.begin() + r, less) - a.begin());\n            assert(m == v && t.parent[v]\
    \ == p);\n            self(self, l, m, v, t.left[v]); self(self, m + 1, r, v,\
    \ t.right[v]);\n        };\n        dfs(dfs, 0, a.size(), a.size(), t.root);\n\
    \    }\n    std::vector<int> same(250000, 1);\n    auto t = cartesian_tree(same);\n\
    \    assert(t.root == 0 && t.parent.back() == same.size() - 2);\n}\nvoid check_buckets()\
    \ {\n    auto cmp = std::greater<std::string>{};\n    BucketMultiset<std::string,\
    \ decltype(cmp)> b(cmp);\n    std::vector<std::string> a;\n    for (int i = 0;\
    \ i < 65000; ++i) {\n        auto s = std::to_string(rnd(3000));\n        auto\
    \ it = std::lower_bound(a.begin(), a.end(), s, cmp);\n        if ((i / 4000) %\
    \ 2 ? rnd(3) == 0 : rnd(3) != 0) {\n            b.insert(s); a.insert(it, s);\n\
    \        } else {\n            bool exists = it != a.end() && *it == s;\n    \
    \        assert(b.erase_one(s) == exists);\n            if (exists) a.erase(it);\n\
    \        }\n        auto q = std::to_string(rnd(3000));\n        auto l = std::lower_bound(a.begin(),\
    \ a.end(), q, cmp);\n        auto r = std::upper_bound(a.begin(), a.end(), q,\
    \ cmp);\n        std::size_t k = rng() % (a.size() + 1);\n        assert(b.size()\
    \ == a.size() && b.rank(q) == static_cast<std::size_t>(l - a.begin()));\n    \
    \    assert(b.upper_rank(q) == static_cast<std::size_t>(r - a.begin()));\n   \
    \     assert(b.count(q) == static_cast<std::size_t>(r - l));\n        assert(b.kth(k)\
    \ == (k == a.size() ? std::optional<std::string>{} : a[k]));\n    }\n    BucketMultiset<bool>\
    \ bits(std::vector<bool>{true,false,true});\n    bits.insert(false);\n    assert(bits.kth(1)\
    \ == false && bits.erase_one(true) && bits.count(true) == 1);\n}\nint main() {\
    \ check_fenwick(); check_beats(); check_mode(); check_cartesian(); check_buckets();\
    \ }\n"
  code: "#include \"../daily/data-structure/BucketMultiset.hpp\"\n#include \"../daily/data-structure/CartesianTree.hpp\"\
    \n#include \"../daily/data-structure/FenwickTree2D.hpp\"\n#include \"../daily/data-structure/RangeModeIndex.hpp\"\
    \n#include \"../daily/data-structure/SegmentTreeBeats.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <string>\n#include <vector>\n\n\
    using namespace eez::daily;\nstd::mt19937 rng(548921);\nint rnd(int n) { return\
    \ static_cast<int>(rng() % static_cast<unsigned>(n)); }\n\nvoid check_fenwick()\
    \ {\n    for (int k = 0; k < 320; ++k) {\n        int h = rnd(24), w = rnd(24);\n\
    \        std::vector a(h, std::vector<long long>(w));\n        for (auto& row\
    \ : a) for (auto& x : row) x = rnd(201) - 100;\n        FenwickTree2D<long long>\
    \ built(a), t(h, w);\n        for (int y = 0; y < h; ++y) for (int x = 0; x <\
    \ w; ++x) {\n            assert(built.get(y, x) == a[y][x]);\n            t.add(y,\
    \ x, a[y][x]);\n        }\n        for (int j = 0; j < 160; ++j) {\n         \
    \   int y = rnd(h + 1), x = rnd(w + 1), Y = rnd(h + 1), X = rnd(w + 1);\n    \
    \        if (j % 4 == 0 && y < h && x < w) {\n                auto v = rnd(201)\
    \ - 100;\n                if (j % 8) { t.add(y, x, v); a[y][x] += v; }\n     \
    \           else { t.set(y, x, v); a[y][x] = v; }\n            }\n           \
    \ if (y > Y) std::swap(y, Y);\n            if (x > X) std::swap(x, X);\n     \
    \       long long expected = 0;\n            for (int i = y; i < Y; ++i) for (int\
    \ c = x; c < X; ++c) expected += a[i][c];\n            assert(t.sum(y, x, Y, X)\
    \ == expected);\n        }\n    }\n    FenwickTree2D<int> empty(std::numeric_limits<std::size_t>::max(),\
    \ 0);\n    assert(empty.prefix_sum(empty.height(), 0) == 0);\n    bool thrown\
    \ = false;\n    try { FenwickTree2D<int> oversized(empty.height(), 2); } catch\
    \ (const std::length_error&) { thrown = true; }\n    assert(thrown);\n}\nvoid\
    \ check_beats() {\n    using V = long long;\n    for (int it = 0; it < 550; ++it)\
    \ {\n        int n = rnd(110);\n        std::vector<V> a(n);\n        for (auto&\
    \ x : a) x = rnd(201) - 100;\n        SegmentTreeBeats s(a);\n        for (int\
    \ j = 0; j < 330; ++j) {\n            int l = rnd(n + 1), r = rnd(n + 1);\n  \
    \          if (l > r) std::swap(l, r);\n            V x = rnd(501) - 250;\n  \
    \          int op = rnd(5);\n            if (op == 0) { s.add(l, r, x); for (int\
    \ k = l; k < r; ++k) a[k] += x; }\n            if (op == 1) { s.chmin(l, r, x);\
    \ for (int k = l; k < r; ++k) a[k] = std::min(a[k], x); }\n            if (op\
    \ == 2) { s.chmax(l, r, x); for (int k = l; k < r; ++k) a[k] = std::max(a[k],\
    \ x); }\n            if (op >= 3 || j % 15 == 0) {\n                auto out =\
    \ s.fold(l, r);\n                assert(out.sum == std::accumulate(a.begin() +\
    \ l, a.begin() + r, V{}));\n                assert(out.min.has_value() == (l <\
    \ r) && out.max.has_value() == (l < r));\n                if (l < r) {\n     \
    \               assert(out.min == *std::min_element(a.begin() + l, a.begin() +\
    \ r));\n                    assert(out.max == *std::max_element(a.begin() + l,\
    \ a.begin() + r));\n                }\n            }\n        }\n    }\n    const\
    \ V lo = std::numeric_limits<V>::min(), hi = std::numeric_limits<V>::max();\n\
    \    SegmentTreeBeats extremos({lo, hi});\n    assert(extremos.fold(0, 2).sum\
    \ == -1);\n    extremos.chmax(0, 1, lo + 5);\n    extremos.chmin(1, 2, hi - 7);\n\
    \    assert(extremos.fold(0, 2).sum == -3);\n}\nvoid check_mode() {\n    for (int\
    \ it = 0; it < 480; ++it) {\n        int n = rnd(230), kinds = 1 + rnd(250);\n\
    \        std::vector<int> a(n);\n        for (auto& x : a) x = rnd(kinds) - 90;\n\
    \        RangeModeIndex<int> up(a);\n        RangeModeIndex<int, std::greater<int>>\
    \ down(a);\n        for (int j = 0; j < 220; ++j) {\n            int l = rnd(n\
    \ + 1), r = rnd(n + 1);\n            if (l > r) std::swap(l, r);\n           \
    \ auto x = up.mode(l, r);\n            auto y = down.mode(l, r);\n           \
    \ if (l == r) { assert(!x && !y); continue; }\n            std::map<int, std::size_t>\
    \ c;\n            for (int k = l; k < r; ++k) ++c[a[k]];\n            std::size_t\
    \ count = 0;\n            int min = 0, max = 0;\n            for (auto [k, v]\
    \ : c) {\n                if (v > count) { min = max = k; count = v; }\n     \
    \           else if (v == count) max = k;\n            }\n            assert(x\
    \ && x->value == min && x->frequency == count);\n            assert(y && y->value\
    \ == max && y->frequency == count);\n        }\n    }\n}\nvoid check_cartesian()\
    \ {\n    for (int it = 0; it < 1200; ++it) {\n        int n = rnd(300);\n    \
    \    std::vector<int> a(n);\n        for (auto& x : a) x = rnd(17);\n        auto\
    \ less = [&](int x, int y) { return (it % 2) ? x < y : x > y; };\n        const\
    \ auto t = cartesian_tree(a, less);\n        auto dfs = [&](auto&& self, std::size_t\
    \ l, std::size_t r, std::size_t p, std::size_t v) -> void {\n            if (l\
    \ == r) { assert(v == a.size()); return; }\n            auto m = static_cast<std::size_t>(std::min_element(a.begin()\
    \ + l, a.begin() + r, less) - a.begin());\n            assert(m == v && t.parent[v]\
    \ == p);\n            self(self, l, m, v, t.left[v]); self(self, m + 1, r, v,\
    \ t.right[v]);\n        };\n        dfs(dfs, 0, a.size(), a.size(), t.root);\n\
    \    }\n    std::vector<int> same(250000, 1);\n    auto t = cartesian_tree(same);\n\
    \    assert(t.root == 0 && t.parent.back() == same.size() - 2);\n}\nvoid check_buckets()\
    \ {\n    auto cmp = std::greater<std::string>{};\n    BucketMultiset<std::string,\
    \ decltype(cmp)> b(cmp);\n    std::vector<std::string> a;\n    for (int i = 0;\
    \ i < 65000; ++i) {\n        auto s = std::to_string(rnd(3000));\n        auto\
    \ it = std::lower_bound(a.begin(), a.end(), s, cmp);\n        if ((i / 4000) %\
    \ 2 ? rnd(3) == 0 : rnd(3) != 0) {\n            b.insert(s); a.insert(it, s);\n\
    \        } else {\n            bool exists = it != a.end() && *it == s;\n    \
    \        assert(b.erase_one(s) == exists);\n            if (exists) a.erase(it);\n\
    \        }\n        auto q = std::to_string(rnd(3000));\n        auto l = std::lower_bound(a.begin(),\
    \ a.end(), q, cmp);\n        auto r = std::upper_bound(a.begin(), a.end(), q,\
    \ cmp);\n        std::size_t k = rng() % (a.size() + 1);\n        assert(b.size()\
    \ == a.size() && b.rank(q) == static_cast<std::size_t>(l - a.begin()));\n    \
    \    assert(b.upper_rank(q) == static_cast<std::size_t>(r - a.begin()));\n   \
    \     assert(b.count(q) == static_cast<std::size_t>(r - l));\n        assert(b.kth(k)\
    \ == (k == a.size() ? std::optional<std::string>{} : a[k]));\n    }\n    BucketMultiset<bool>\
    \ bits(std::vector<bool>{true,false,true});\n    bits.insert(false);\n    assert(bits.kth(1)\
    \ == false && bits.erase_one(true) && bits.count(true) == 1);\n}\nint main() {\
    \ check_fenwick(); check_beats(); check_mode(); check_cartesian(); check_buckets();\
    \ }\n"
  dependsOn:
  - daily/data-structure/BucketMultiset.hpp
  - daily/data-structure/CartesianTree.hpp
  - daily/data-structure/FenwickTree2D.hpp
  - daily/data-structure/RangeModeIndex.hpp
  - daily/data-structure/SegmentTreeBeats.hpp
  isVerificationFile: false
  path: tests/daily_range_collections.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_range_collections.cpp
layout: document
redirect_from:
- /library/tests/daily_range_collections.cpp
- /library/tests/daily_range_collections.cpp.html
title: tests/daily_range_collections.cpp
---
