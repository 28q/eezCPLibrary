---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/HeavyHitters.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u983B\u51FA\u5019\u88DC\u3068\u983B\u5EA6\u306E\
      \u4E0A\u4E0B\u754C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentUnionFind.hpp
    title: "\u5B8C\u5168\u6C38\u7D9A Union-Find\uFF08\u5206\u5C90\u3067\u304D\u308B\
      \u9023\u7D50\u6027\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/RangeAddGcd.hpp
    title: "\u533A\u9593\u52A0\u7B97\u3068\u533A\u9593\u6700\u5927\u516C\u7D04\u6570"
  - icon: ':warning:'
    path: daily/data-structure/RectangleSparseTable.hpp
    title: "\u9759\u7684\u306A\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u5024\u30FB\u51AA\
      \u7B49\u96C6\u7D04"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/SparseSegmentTree.hpp
    title: "\u7B26\u53F7\u4ED8\u304D64\u30D3\u30C3\u30C8\u5168\u57DF\u306E\u758E\u306A\
      \u533A\u9593\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/HeavyHitters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/HeavyHitters.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Weighted Misra\u2013Gries sketch\
    \ with deterministic additive error bounds.\ntemplate<class Key, class Less =\
    \ std::less<Key>>\nclass HeavyHitters {\n    using U = std::uint64_t;\n    std::size_t\
    \ k_;\n    std::map<Key, U, Less> counters_;\n    U mass_ = 0, error_ = 0;\n\n\
    \    void insert(const Key& key, U weight) {\n        if (!weight) return;\n \
    \       auto hit = counters_.find(key);\n        if (hit != counters_.end()) {\
    \ hit->second += weight; return; }\n        if (counters_.size() == k_) {\n  \
    \          U cut = weight;\n            for (const auto& [_, v] : counters_) cut\
    \ = std::min(cut, v);\n            for (auto i = counters_.begin(); i != counters_.end();)\
    \ {\n                i->second -= cut;\n                if (!i->second) i = counters_.erase(i);\n\
    \                else ++i;\n            }\n            error_ += cut;\n      \
    \      weight -= cut;\n        }\n        if (weight) counters_.emplace(key, weight);\n\
    \    }\n    void check_mass(U b) const {\n        if (b > std::numeric_limits<U>::max()\
    \ - mass_) throw std::overflow_error(\"HeavyHitters total weight\");\n    }\n\n\
    public:\n    struct Bounds { U lower, upper; };\n    explicit HeavyHitters(std::size_t\
    \ counters, Less less = {})\n        : k_(counters), counters_(std::move(less))\
    \ {\n        if (!k_) throw std::invalid_argument(\"HeavyHitters needs a counter\"\
    );\n    }\n    std::size_t capacity() const { return k_; }\n    U total_weight()\
    \ const { return mass_; }\n    U additive_error_bound() const { return error_;\
    \ }\n    void add(const Key& key, U weight = 1) {\n        check_mass(weight);\n\
    \        insert(key, weight);\n        mass_ += weight;\n    }\n    Bounds bounds(const\
    \ Key& key) const {\n        auto p = counters_.find(key);\n        U lo = p ==\
    \ counters_.end() ? 0 : p->second;\n        return {lo, lo + std::min(error_,\
    \ mass_ - lo)};\n    }\n    std::vector<std::pair<Key, U>> candidates() const\
    \ {\n        return std::vector<std::pair<Key, U>>(counters_.begin(), counters_.end());\n\
    \    }\n    // Sketches must use the same capacity and comparison equivalence.\n\
    \    void merge(const HeavyHitters& b) {\n        if (k_ != b.k_) throw std::invalid_argument(\"\
    HeavyHitters capacity mismatch\");\n        check_mass(b.mass_);\n        if (this\
    \ == &b) {\n            auto copy = b;\n            merge(copy);\n           \
    \ return;\n        }\n        error_ += b.error_;\n        for (const auto& [x,\
    \ v] : b.counters_) insert(x, v);\n        mass_ += b.mass_;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/PersistentUnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/PersistentUnionFind.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass PersistentUnionFind {\n    using Index = std::uint32_t;\n    struct\
    \ Node { Index child[2]{}; int value = -1; };\n    std::vector<Node> nodes_{Node{}};\n\
    \    std::vector<Index> roots_{0};\n    int n_;\n\n    void vertex(int x) const\
    \ {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"PersistentUnionFind\
    \ vertex\");\n    }\n    int read(Index p, int x) const {\n        int l = 0,\
    \ r = n_;\n        while (p && r - l > 1) {\n            int m = l + (r - l) /\
    \ 2;\n            if (x < m) { p = nodes_[p].child[0]; r = m; }\n            else\
    \ { p = nodes_[p].child[1]; l = m; }\n        }\n        return nodes_[p].value;\n\
    \    }\n    Index write(Index p, int l, int r, int x, int value) {\n        if\
    \ (nodes_.size() > std::numeric_limits<Index>::max())\n            throw std::length_error(\"\
    PersistentUnionFind node index\");\n        Node next = nodes_[p];\n        if\
    \ (r - l == 1) next.value = value;\n        else {\n            int m = l + (r\
    \ - l) / 2;\n            if (x < m) next.child[0] = write(next.child[0], l, m,\
    \ x, value);\n            else next.child[1] = write(next.child[1], m, r, x, value);\n\
    \        }\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n \
    \           throw std::length_error(\"PersistentUnionFind node index\");\n   \
    \     nodes_.push_back(next);\n        return static_cast<Index>(nodes_.size()\
    \ - 1);\n    }\n    int root_in(Index p, int x) const {\n        int a;\n    \
    \    while ((a = read(p, x)) >= 0) x = a;\n        return x;\n    }\n\npublic:\n\
    \    using Version = std::size_t;\n    explicit PersistentUnionFind(int n) : n_(n)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"PersistentUnionFind size\"\
    );\n    }\n    int size() const { return n_; }\n    Version versions() const {\
    \ return roots_.size(); }\n    int leader(Version v, int x) const {\n        vertex(x);\n\
    \        return root_in(roots_.at(v), x);\n    }\n    bool same(Version v, int\
    \ x, int y) const { return leader(v, x) == leader(v, y); }\n    int component_size(Version\
    \ v, int x) const {\n        vertex(x);\n        auto p = roots_.at(v);\n    \
    \    return -read(p, root_in(p, x));\n    }\n    Version unite(Version v, int\
    \ x, int y) {\n        vertex(x); vertex(y);\n        auto p = roots_.at(v);\n\
    \        x = root_in(p, x); y = root_in(p, y);\n        if (x != y) {\n      \
    \      int sx = read(p, x), sy = read(p, y);\n            if (sx > sy) std::swap(x,\
    \ y);\n            p = write(p, 0, n_, x, sx + sy);\n            p = write(p,\
    \ 0, n_, y, x);\n        }\n        roots_.push_back(p);\n        return roots_.size()\
    \ - 1;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RangeAddGcd.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddGcd.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ segment_tree_detail {\ninline std::size_t leaves(std::size_t n) {\n    constexpr\
    \ auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max() / 2);\n\
    \    if (n > limit) throw std::length_error(\"segment tree size\");\n    return\
    \ std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S, class Op>\n\
    class SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\n    void pull(I\
    \ k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"segment\
    \ tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op op)\n\
    \        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 8 \"daily/data-structure/RangeAddGcd.hpp\"\n\
    #include <numeric>\n#line 11 \"daily/data-structure/RangeAddGcd.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Updated array elements (not their differences) must stay\
    \ in signed 64-bit range.\nclass RangeAddGcd {\n    using S = std::size_t;\n \
    \   using V = std::int64_t;\n    using U = std::uint64_t;\n    struct Gcd { U\
    \ operator()(U x, U y) const { return std::gcd(x, y); } };\n    FenwickTree<U>\
    \ delta_;\n    SegmentTree<U, Gcd> magnitudes_;\n    static constexpr U half =\
    \ U(1) << 63;\n    static U key(V x) { return U(x) ^ half; }\n    static U magnitude(V\
    \ x) { return x < 0 ? U(0) - U(x) : U(x); }\n    static U gap(U a, U b) { return\
    \ a < b ? b - a : a - b; }\n    static std::vector<U> deltas(const std::vector<V>&\
    \ a, bool abs) {\n        std::vector<U> v(a.size());\n        for (S i = 0; i\
    \ < a.size(); ++i) {\n            U x = key(a[i]), y = i ? key(a[i - 1]) : 0;\n\
    \            v[i] = abs ? (i ? gap(x, y) : 0) : x - y;\n        }\n        return\
    \ v;\n    }\n    void endpoint(S i, U x) {\n        if (i == size()) return;\n\
    \        delta_.add(i, x);\n    }\n\npublic:\n    explicit RangeAddGcd(const std::vector<V>&\
    \ a)\n        : delta_(deltas(a, false)), magnitudes_(deltas(a, true), U(0), Gcd{})\
    \ {}\n    S size() const { return delta_.size(); }\n    V get(S i) const {\n \
    \       if (i >= size()) throw std::out_of_range(\"RangeAddGcd point\");\n   \
    \     U x = delta_.prefix_sum(i + 1);\n        if (x >= half) return static_cast<V>(x\
    \ - half);\n        return std::numeric_limits<V>::min() + static_cast<V>(x);\n\
    \    }\n    void add(S l, S r, V value) {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"RangeAddGcd range\");\n        if (l == r) return;\n   \
    \     endpoint(l, U(value));\n        endpoint(r, U(0) - U(value));\n        if\
    \ (l) magnitudes_.set(l, gap(delta_.prefix_sum(l), delta_.prefix_sum(l + 1)));\n\
    \        if (r < size()) magnitudes_.set(r, gap(delta_.prefix_sum(r), delta_.prefix_sum(r\
    \ + 1)));\n    }\n    U gcd(S l, S r) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"RangeAddGcd range\");\n        return l == r ? U(0)\
    \ : std::gcd(magnitude(get(l)), magnitudes_.fold(l + 1, r));\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/RectangleSparseTable.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RectangleSparseTable.hpp.html\n\
    #line 5 \"daily/data-structure/RectangleSparseTable.hpp\"\n#include <optional>\n\
    #line 9 \"daily/data-structure/RectangleSparseTable.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Op is associative, commutative and idempotent.\ntemplate<class T, class\
    \ Op>\nclass RectangleSparseTable {\n    using S = std::size_t;\n    struct Layer\
    \ {\n        S width = 0;\n        std::vector<T> values;\n        T at(S y, S\
    \ x) const { return values[y * width + x]; }\n    };\n    S h_, w_, logs_w_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<Layer> layers_;\n    const\
    \ Layer& layer(S a, S b) const { return layers_[a * logs_w_ + b]; }\n\npublic:\n\
    \    explicit RectangleSparseTable(const std::vector<std::vector<T>>& grid, Op\
    \ op)\n        : h_(grid.size()), w_(h_ ? grid.front().size() : 0),\n        \
    \  logs_w_(std::bit_width(w_)), op_(std::move(op)) {\n        for (const auto&\
    \ row : grid)\n            if (row.size() != w_) throw std::invalid_argument(\"\
    RectangleSparseTable ragged grid\");\n        if (!w_) return;\n        const\
    \ S logs_h = std::bit_width(h_);\n        layers_.resize(logs_h * logs_w_);\n\
    \        for (S a = 0; a < logs_h; ++a) for (S b = 0; b < logs_w_; ++b) {\n  \
    \          const S rows = h_ - (S(1) << a) + 1, cols = w_ - (S(1) << b) + 1;\n\
    \            auto& cur = layers_[a * logs_w_ + b];\n            cur.width = cols;\n\
    \            if (rows > cur.values.max_size() / cols) throw std::length_error(\"\
    RectangleSparseTable dimensions\");\n            cur.values.reserve(rows * cols);\n\
    \            for (S y = 0; y < rows; ++y) for (S x = 0; x < cols; ++x) {\n   \
    \             if (b) {\n                    const auto& src = layer(a, b - 1);\n\
    \                    cur.values.push_back(op_(src.at(y, x), src.at(y, x + (S(1)\
    \ << (b - 1)))));\n                } else if (a) {\n                    const\
    \ auto& src = layer(a - 1, 0);\n                    cur.values.push_back(op_(src.at(y,\
    \ x), src.at(y + (S(1) << (a - 1)), x)));\n                } else cur.values.push_back(grid[y][x]);\n\
    \            }\n        }\n    }\n    S height() const { return h_; }\n    S width()\
    \ const { return w_; }\n    std::optional<T> fold(S y0, S x0, S y1, S x1) const\
    \ {\n        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_) throw std::out_of_range(\"\
    RectangleSparseTable range\");\n        if (y0 == y1 || x0 == x1) return std::nullopt;\n\
    \        S a = std::bit_width(y1 - y0) - 1, b = std::bit_width(x1 - x0) - 1;\n\
    \        const auto& s = layer(a, b);\n        const S y = y1 - (S(1) << a), x\
    \ = x1 - (S(1) << b);\n        return op_(op_(s.at(y0, x0), s.at(y0, x)), op_(s.at(y,\
    \ x0), s.at(y, x)));\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/SparseSegmentTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseSegmentTree.hpp.html\n\
    #line 10 \"daily/data-structure/SparseSegmentTree.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Op>\nclass SparseSegmentTree {\n    using S = std::size_t;\n\
    \    using X = std::int64_t;\n    struct Node { T value; S left = 0, right = 0;\
    \ };\n    static constexpr X lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<Node> nodes_;\n    std::vector<S>\
    \ free_;\n    S root_ = 0, live_ = 0;\n\n    S make(T value) {\n        ++live_;\n\
    \        if (free_.empty()) {\n            nodes_.push_back({std::move(value)});\n\
    \            return nodes_.size() - 1;\n        }\n        S p = free_.back();\n\
    \        free_.pop_back();\n        nodes_[p] = Node{std::move(value)};\n    \
    \    return p;\n    }\n    void drop(S p) {\n        free_.push_back(p);\n   \
    \     nodes_[p] = Node{nodes_[0].value};\n        --live_;\n    }\n    S update(S\
    \ p, X l, X r, X x, const T* value) {\n        if (!p && !value) return 0;\n \
    \       if (l == r) {\n            if (value) {\n                if (!p) return\
    \ make(*value);\n                nodes_[p].value = *value;\n                return\
    \ p;\n            }\n            drop(p);\n            return 0;\n        }\n\
    \        S a = nodes_[p].left, b = nodes_[p].right;\n        const X m = std::midpoint(l,\
    \ r);\n        if (x <= m) a = update(a, l, m, x, value);\n        else b = update(b,\
    \ m + 1, r, x, value);\n        if (!a && !b) { if (p) drop(p); return 0; }\n\
    \        T total = op_(nodes_[a].value, nodes_[b].value);\n        if (!p) p =\
    \ make(std::move(total));\n        else nodes_[p].value = std::move(total);\n\
    \        nodes_[p].left = a; nodes_[p].right = b;\n        return p;\n    }\n\
    \    T query(S p, X l, X r, X a, X b) const {\n        if (!p || r < a || b <\
    \ l) return nodes_[0].value;\n        if (a <= l && r <= b) return nodes_[p].value;\n\
    \        const X m = std::midpoint(l, r);\n        return op_(query(nodes_[p].left,\
    \ l, m, a, b), query(nodes_[p].right, m + 1, r, a, b));\n    }\n\npublic:\n  \
    \  explicit SparseSegmentTree(T identity, Op op) : op_(std::move(op)), nodes_{{std::move(identity)}}\
    \ {}\n    void set(X x, const T& value) { root_ = update(root_, lo, hi, x, &value);\
    \ }\n    void erase(X x) { root_ = update(root_, lo, hi, x, nullptr); }\n    T\
    \ get(X x) const { return fold_closed(x, x); }\n    T fold_closed(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree closed range\"\
    );\n        return query(root_, lo, hi, a, b);\n    }\n    T fold(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree range\");\n\
    \        if (a == b) return nodes_[0].value;\n        return fold_closed(a, b\
    \ - 1);\n    }\n    T all_fold() const { return nodes_[root_].value; }\n    S\
    \ live_nodes() const { return live_; }\n};\n\n} // namespace eez::daily\n#line\
    \ 7 \"tests/daily_sparse_persistent_statistics.cpp\"\n#include <cassert>\n#line\
    \ 11 \"tests/daily_sparse_persistent_statistics.cpp\"\n#include <random>\n#include\
    \ <string>\n#line 14 \"tests/daily_sparse_persistent_statistics.cpp\"\n\nusing\
    \ namespace eez::daily;\nusing X = std::int64_t;\nusing U = std::uint64_t;\nconstexpr\
    \ auto lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();\n\
    std::mt19937 rng(237921);\nint rnd(int n) { return static_cast<int>(rng() % static_cast<unsigned>(n));\
    \ }\n\nvoid persistent_dsu() {\n    for (int trial = 0; trial < 350; ++trial)\
    \ {\n        const int n = 1 + rnd(80);\n        std::vector<std::vector<int>>\
    \ states(1, std::vector<int>(n));\n        std::iota(states[0].begin(), states[0].end(),\
    \ 0);\n        PersistentUnionFind d(n);\n        for (int i = 0; i < 160; ++i)\
    \ {\n            int v = rnd(static_cast<int>(states.size())), x = rnd(n), y =\
    \ rnd(n);\n            auto s = states[v];\n            int from = s[x], to =\
    \ s[y];\n            for (auto& r : s) if (r == from) r = to;\n            auto\
    \ next = d.unite(v, x, y);\n            assert(next == states.size());\n     \
    \       states.push_back(std::move(s));\n            for (int j = 0; j < 5; ++j)\
    \ {\n                v = rnd(static_cast<int>(states.size())); x = rnd(n); y =\
    \ rnd(n);\n                assert(d.same(v, x, y) == (states[v][x] == states[v][y]));\n\
    \                assert(d.component_size(v, x) == std::count(states[v].begin(),\
    \ states[v].end(), states[v][x]));\n            }\n        }\n    }\n}\nvoid sparse()\
    \ {\n    auto concat = [](const std::string& a, const std::string& b) { return\
    \ a + b; };\n    SparseSegmentTree tree(std::string{},concat);\n    std::map<X,std::string>\
    \ oracle;\n    auto coord = []() -> X {\n        switch (rnd(4)) { case 0: return\
    \ lo + rnd(300); case 1: return hi - rnd(300); default: return rnd(1000)-500;\
    \ }\n    };\n    for (int i = 0; i < 22000; ++i) {\n        X x = coord(), a =\
    \ coord(), b = coord();\n        if (a > b) std::swap(a,b);\n        if (rnd(2))\
    \ {\n            auto s = std::to_string(rnd(60));\n            tree.set(x,s);\n\
    \            oracle[x]=s;\n        } else { tree.erase(x); oracle.erase(x); }\n\
    \        auto run = [&](bool closed) {\n            std::string out;\n       \
    \     auto end = closed ? oracle.upper_bound(b) : oracle.lower_bound(b);\n   \
    \         for (auto it = oracle.lower_bound(a); it != end; ++it) out += it->second;\n\
    \            return out;\n        };\n        assert(tree.fold(a,b)==run(false)\
    \ && tree.fold_closed(a,b)==run(true));\n    }\n    for (const auto& [x,s] : oracle)\
    \ { assert(tree.get(x)==s); tree.erase(x); }\n    assert(tree.live_nodes()==0\
    \ && tree.all_fold().empty());\n}\nvoid rectangle() {\n    auto op = [](int a,int\
    \ b){return a|b;};\n    for(int i=0;i<320;++i){\n        int h=1+rnd(25),w=1+rnd(30);\n\
    \        std::vector a(h,std::vector<int>(w));\n        for(auto& row:a)for(auto&\
    \ v:row)v=1<<rnd(30);\n        RectangleSparseTable table(a,op);\n        for(int\
    \ j=0;j<260;++j){\n            int y0=rnd(h+1),x0=rnd(w+1),y1=rnd(h+1),x1=rnd(w+1);\n\
    \            if(y0>y1)std::swap(y0,y1);\n            if(x0>x1)std::swap(x0,x1);\n\
    \            auto out=table.fold(y0,x0,y1,x1);\n            if(y0==y1||x0==x1){assert(!out);continue;}\n\
    \            int expected=0;\n            for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x)expected|=a[y][x];\n\
    \            assert(out==expected);\n        }\n    }\n    RectangleSparseTable\
    \ bits(std::vector<std::vector<bool>>{{false,true},{true,true}},\n           \
    \                   [](bool a,bool b){return a&&b;});\n    assert(bits.fold(0,0,2,2)==false\
    \ && bits.fold(0,1,2,2)==true);\n}\nU mag(X x) { return x<0 ? U(0)-U(x) : U(x);\
    \ }\nvoid range_gcd() {\n    RangeAddGcd extreme({lo,hi,hi,0});\n    assert(extreme.gcd(0,4)==1\
    \ && extreme.gcd(0,1)==U(1)<<63);\n    extreme.add(1,3,lo);\n    assert(extreme.get(1)==-1\
    \ && extreme.get(2)==-1 && extreme.gcd(0,4)==1);\n    extreme.add(0,1,hi);\n \
    \   assert(extreme.gcd(0,3)==1 && extreme.get(0)==-1);\n    for(int i=0;i<390;++i){\n\
    \        int n=rnd(95);\n        std::vector<X>a(n);\n        for(auto& v:a)v=rnd(2001)-1000;\n\
    \        RangeAddGcd g(a);\n        for(int j=0;j<200;++j){\n            int l=rnd(n+1),r=rnd(n+1);\n\
    \            if(l>r)std::swap(l,r);\n            if(rnd(2)){\n               \
    \ X x=rnd(101)-50;\n                g.add(l,r,x);\n                for(int k=l;k<r;++k)a[k]+=x;\n\
    \            }else{\n                U expected=0;\n                for(int k=l;k<r;++k)expected=std::gcd(expected,mag(a[k]));\n\
    \                assert(g.gcd(l,r)==expected);\n            }\n        }\n   \
    \ }\n}\nvoid heavy() {\n    for(int it=0;it<700;++it){\n        std::size_t k=1+rnd(24);\n\
    \        HeavyHitters<int> s(k), t(k), z(k);\n        std::map<int,U> counts;\n\
    \        U total=0;\n        for(int j=0;j<150;++j){\n            int x=rnd(45),weight=rnd(600);\n\
    \            counts[x]+=weight;total+=weight;\n            switch(rnd(3)){case\
    \ 0:s.add(x,weight);break;case 1:t.add(x,weight);break;default:z.add(x,weight);}\n\
    \        }\n        t.merge(z);\n        s.merge(t);\n        if(it%3==0){\n \
    \           s.merge(s);total*=2;\n            for(auto& [x,w]:counts)w*=2;\n \
    \       }\n        assert(s.total_weight()==total && s.candidates().size()<=k);\n\
    \        assert(s.additive_error_bound()<=total/(k+1));\n        for(int x=0;x<=45;++x){\n\
    \            auto b=s.bounds(x);assert(b.lower<=counts[x] && counts[x]<=b.upper);\n\
    \            if(counts[x]>total/(k+1))assert(b.lower>0);\n        }\n    }\n \
    \   HeavyHitters<int> edge(1);\n    const U mx=std::numeric_limits<U>::max();\n\
    \    edge.add(5,mx-1);edge.add(7);assert(edge.bounds(5).upper==mx-1&&edge.total_weight()==mx);\n\
    \    bool threw=false;try{edge.add(5);}catch(const std::overflow_error&){threw=true;}assert(threw);\n\
    }\nint main() { persistent_dsu(); sparse(); rectangle(); range_gcd(); heavy();\
    \ }\n"
  code: "#include \"../daily/data-structure/HeavyHitters.hpp\"\n#include \"../daily/data-structure/PersistentUnionFind.hpp\"\
    \n#include \"../daily/data-structure/RangeAddGcd.hpp\"\n#include \"../daily/data-structure/RectangleSparseTable.hpp\"\
    \n#include \"../daily/data-structure/SparseSegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\n#include <string>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using X = std::int64_t;\nusing U = std::uint64_t;\nconstexpr auto lo = std::numeric_limits<X>::min(),\
    \ hi = std::numeric_limits<X>::max();\nstd::mt19937 rng(237921);\nint rnd(int\
    \ n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); }\n\nvoid persistent_dsu()\
    \ {\n    for (int trial = 0; trial < 350; ++trial) {\n        const int n = 1\
    \ + rnd(80);\n        std::vector<std::vector<int>> states(1, std::vector<int>(n));\n\
    \        std::iota(states[0].begin(), states[0].end(), 0);\n        PersistentUnionFind\
    \ d(n);\n        for (int i = 0; i < 160; ++i) {\n            int v = rnd(static_cast<int>(states.size())),\
    \ x = rnd(n), y = rnd(n);\n            auto s = states[v];\n            int from\
    \ = s[x], to = s[y];\n            for (auto& r : s) if (r == from) r = to;\n \
    \           auto next = d.unite(v, x, y);\n            assert(next == states.size());\n\
    \            states.push_back(std::move(s));\n            for (int j = 0; j <\
    \ 5; ++j) {\n                v = rnd(static_cast<int>(states.size())); x = rnd(n);\
    \ y = rnd(n);\n                assert(d.same(v, x, y) == (states[v][x] == states[v][y]));\n\
    \                assert(d.component_size(v, x) == std::count(states[v].begin(),\
    \ states[v].end(), states[v][x]));\n            }\n        }\n    }\n}\nvoid sparse()\
    \ {\n    auto concat = [](const std::string& a, const std::string& b) { return\
    \ a + b; };\n    SparseSegmentTree tree(std::string{},concat);\n    std::map<X,std::string>\
    \ oracle;\n    auto coord = []() -> X {\n        switch (rnd(4)) { case 0: return\
    \ lo + rnd(300); case 1: return hi - rnd(300); default: return rnd(1000)-500;\
    \ }\n    };\n    for (int i = 0; i < 22000; ++i) {\n        X x = coord(), a =\
    \ coord(), b = coord();\n        if (a > b) std::swap(a,b);\n        if (rnd(2))\
    \ {\n            auto s = std::to_string(rnd(60));\n            tree.set(x,s);\n\
    \            oracle[x]=s;\n        } else { tree.erase(x); oracle.erase(x); }\n\
    \        auto run = [&](bool closed) {\n            std::string out;\n       \
    \     auto end = closed ? oracle.upper_bound(b) : oracle.lower_bound(b);\n   \
    \         for (auto it = oracle.lower_bound(a); it != end; ++it) out += it->second;\n\
    \            return out;\n        };\n        assert(tree.fold(a,b)==run(false)\
    \ && tree.fold_closed(a,b)==run(true));\n    }\n    for (const auto& [x,s] : oracle)\
    \ { assert(tree.get(x)==s); tree.erase(x); }\n    assert(tree.live_nodes()==0\
    \ && tree.all_fold().empty());\n}\nvoid rectangle() {\n    auto op = [](int a,int\
    \ b){return a|b;};\n    for(int i=0;i<320;++i){\n        int h=1+rnd(25),w=1+rnd(30);\n\
    \        std::vector a(h,std::vector<int>(w));\n        for(auto& row:a)for(auto&\
    \ v:row)v=1<<rnd(30);\n        RectangleSparseTable table(a,op);\n        for(int\
    \ j=0;j<260;++j){\n            int y0=rnd(h+1),x0=rnd(w+1),y1=rnd(h+1),x1=rnd(w+1);\n\
    \            if(y0>y1)std::swap(y0,y1);\n            if(x0>x1)std::swap(x0,x1);\n\
    \            auto out=table.fold(y0,x0,y1,x1);\n            if(y0==y1||x0==x1){assert(!out);continue;}\n\
    \            int expected=0;\n            for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x)expected|=a[y][x];\n\
    \            assert(out==expected);\n        }\n    }\n    RectangleSparseTable\
    \ bits(std::vector<std::vector<bool>>{{false,true},{true,true}},\n           \
    \                   [](bool a,bool b){return a&&b;});\n    assert(bits.fold(0,0,2,2)==false\
    \ && bits.fold(0,1,2,2)==true);\n}\nU mag(X x) { return x<0 ? U(0)-U(x) : U(x);\
    \ }\nvoid range_gcd() {\n    RangeAddGcd extreme({lo,hi,hi,0});\n    assert(extreme.gcd(0,4)==1\
    \ && extreme.gcd(0,1)==U(1)<<63);\n    extreme.add(1,3,lo);\n    assert(extreme.get(1)==-1\
    \ && extreme.get(2)==-1 && extreme.gcd(0,4)==1);\n    extreme.add(0,1,hi);\n \
    \   assert(extreme.gcd(0,3)==1 && extreme.get(0)==-1);\n    for(int i=0;i<390;++i){\n\
    \        int n=rnd(95);\n        std::vector<X>a(n);\n        for(auto& v:a)v=rnd(2001)-1000;\n\
    \        RangeAddGcd g(a);\n        for(int j=0;j<200;++j){\n            int l=rnd(n+1),r=rnd(n+1);\n\
    \            if(l>r)std::swap(l,r);\n            if(rnd(2)){\n               \
    \ X x=rnd(101)-50;\n                g.add(l,r,x);\n                for(int k=l;k<r;++k)a[k]+=x;\n\
    \            }else{\n                U expected=0;\n                for(int k=l;k<r;++k)expected=std::gcd(expected,mag(a[k]));\n\
    \                assert(g.gcd(l,r)==expected);\n            }\n        }\n   \
    \ }\n}\nvoid heavy() {\n    for(int it=0;it<700;++it){\n        std::size_t k=1+rnd(24);\n\
    \        HeavyHitters<int> s(k), t(k), z(k);\n        std::map<int,U> counts;\n\
    \        U total=0;\n        for(int j=0;j<150;++j){\n            int x=rnd(45),weight=rnd(600);\n\
    \            counts[x]+=weight;total+=weight;\n            switch(rnd(3)){case\
    \ 0:s.add(x,weight);break;case 1:t.add(x,weight);break;default:z.add(x,weight);}\n\
    \        }\n        t.merge(z);\n        s.merge(t);\n        if(it%3==0){\n \
    \           s.merge(s);total*=2;\n            for(auto& [x,w]:counts)w*=2;\n \
    \       }\n        assert(s.total_weight()==total && s.candidates().size()<=k);\n\
    \        assert(s.additive_error_bound()<=total/(k+1));\n        for(int x=0;x<=45;++x){\n\
    \            auto b=s.bounds(x);assert(b.lower<=counts[x] && counts[x]<=b.upper);\n\
    \            if(counts[x]>total/(k+1))assert(b.lower>0);\n        }\n    }\n \
    \   HeavyHitters<int> edge(1);\n    const U mx=std::numeric_limits<U>::max();\n\
    \    edge.add(5,mx-1);edge.add(7);assert(edge.bounds(5).upper==mx-1&&edge.total_weight()==mx);\n\
    \    bool threw=false;try{edge.add(5);}catch(const std::overflow_error&){threw=true;}assert(threw);\n\
    }\nint main() { persistent_dsu(); sparse(); rectangle(); range_gcd(); heavy();\
    \ }\n"
  dependsOn:
  - daily/data-structure/HeavyHitters.hpp
  - daily/data-structure/PersistentUnionFind.hpp
  - daily/data-structure/RangeAddGcd.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/data-structure/RectangleSparseTable.hpp
  - daily/data-structure/SparseSegmentTree.hpp
  isVerificationFile: false
  path: tests/daily_sparse_persistent_statistics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sparse_persistent_statistics.cpp
layout: document
redirect_from:
- /library/tests/daily_sparse_persistent_statistics.cpp
- /library/tests/daily_sparse_persistent_statistics.cpp.html
title: tests/daily_sparse_persistent_statistics.cpp
---
