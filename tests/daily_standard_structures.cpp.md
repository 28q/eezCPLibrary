---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DualSegmentTree.hpp
    title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\
      \u304D\u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PotentialUnionFind.hpp
    title: "\u91CD\u307F\u4ED8\u304D Union-Find\uFF08\u5DEE\u30FB\u76F8\u5BFE\u95A2\
      \u4FC2\u3068\u77DB\u76FE\u5224\u5B9A\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/RollbackUnionFind.hpp
    title: "\u5DFB\u304D\u623B\u3057\u4ED8\u304D Union-Find"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SlidingFoldQueue.hpp
    title: "\u30B9\u30E9\u30A4\u30C9\u533A\u9593\u306E\u9806\u5E8F\u4ED8\u304D\u96C6\
      \u7D04\uFF08SWAG\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DualSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DualSegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// Range actions without an\
    \ aggregate; compose(newer, older) means newer after older.\ntemplate<class S,\
    \ class F, class Mapping, class Compose>\nclass DualSegmentTree {\n    using I\
    \ = std::size_t;\n    I base_;\n    std::vector<S> values_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<std::optional<F>>\
    \ tags_;\n\n    void cover(I k, const F& f) {\n        if (tags_[k]) tags_[k]\
    \ = compose_(f, *tags_[k]);\n        else tags_[k] = f;\n    }\n    void push(I\
    \ k) {\n        if (!tags_[k]) return;\n        cover(2 * k, *tags_[k]);\n   \
    \     cover(2 * k + 1, *tags_[k]);\n        tags_[k].reset();\n    }\n    void\
    \ edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b <= l) return;\n\
    \        if (l <= a && b <= r) { cover(k, f); return; }\n        push(k);\n  \
    \      const I m = a + (b - a) / 2;\n        edit(2 * k, a, m, l, r, f);\n   \
    \     edit(2 * k + 1, m, b, l, r, f);\n    }\n\npublic:\n    DualSegmentTree(std::vector<S>\
    \ a, Mapping mapping, Compose compose)\n        : base_(segment_tree_detail::leaves(a.size())),\
    \ values_(std::move(a)),\n          map_(std::move(mapping)), compose_(std::move(compose)),\
    \ tags_(2 * base_) {}\n\n    I size() const noexcept { return values_.size();\
    \ }\n    void apply(I l, I r, const F& f) {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"dual segment tree range\");\n        if (l != r) edit(1,\
    \ 0, base_, l, r, f);\n    }\n    S get(I i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"dual segment tree index\");\n        S value = values_[i];\n\
    \        for (I k = base_ + i; k; k >>= 1)\n            if (tags_[k]) value =\
    \ map_(*tags_[k], value);\n        return value;\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= size()) throw std::out_of_range(\"dual segment tree index\"\
    );\n        const I k = base_ + i;\n        for (auto depth = std::bit_width(base_)\
    \ - 1; depth; --depth) push(k >> depth);\n        tags_[k].reset();\n        values_[i]\
    \ = std::move(value);\n    }\n};\n\n\ntemplate<class F, class S, class Mapping,\
    \ class Compose>\nauto make_dual_segment_tree(std::vector<S> a, Mapping mapping,\
    \ Compose compose) {\n    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a),\
    \ std::move(mapping), std::move(compose));\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 5 \"daily/data-structure/LazySegmentTree.hpp\"\n\nnamespace eez::daily {\n\
    \n// compose(newer, older) applies older first, then newer.\ntemplate<class S,\
    \ class F, class Op, class Mapping, class Compose>\nclass LazySegmentTree {\n\
    \    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Mapping map_;\n    [[no_unique_address]]\
    \ Compose compose_;\n    std::vector<S> tree_;\n    std::vector<std::optional<F>>\
    \ lazy_;\n\n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]);\
    \ }\n    void cover(I k, const F& f) {\n        tree_[k] = map_(f, tree_[k]);\n\
    \        if (k < base_) {\n            if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n\
    \            else lazy_[k] = f;\n        }\n    }\n    void push(I k) {\n    \
    \    if (!lazy_[k]) return;\n        cover(2 * k, *lazy_[k]);\n        cover(2\
    \ * k + 1, *lazy_[k]);\n        lazy_[k].reset();\n    }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"lazy segment\
    \ tree range\");\n    }\n    void edit(I k, I a, I b, I l, I r, const F& f) {\n\
    \        if (r <= a || b <= l) return;\n        if (l <= a && b <= r) { cover(k,\
    \ f); return; }\n        push(k);\n        const I m = a + (b - a) / 2;\n    \
    \    edit(2 * k, a, m, l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n  \
    \      pull(k);\n    }\n    S query(I k, I a, I b, I l, I r) {\n        if (r\
    \ <= a || b <= l) return identity_;\n        if (l <= a && b <= r) return tree_[k];\n\
    \        push(k);\n        const I m = a + (b - a) / 2;\n        S left = query(2\
    \ * k, a, m, l, r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n\
    \    }\n    I leaf(I i) {\n        for (I k = 1, a = 0, b = base_; k < base_;)\
    \ {\n            push(k);\n            const I m = a + (b - a) / 2;\n        \
    \    if (i < m) { k *= 2; b = m; }\n            else { k = 2 * k + 1; a = m; }\n\
    \        }\n        return base_ + i;\n    }\n    template<bool Forward, class\
    \ Pred>\n    std::optional<I> search(I k, I a, I b, I cut, S& acc, const Pred&\
    \ ok) {\n        if constexpr (Forward) { if (b <= cut || a >= n_) return std::nullopt;\
    \ }\n        else { if (a >= cut) return std::nullopt; }\n        if ((Forward\
    \ && cut <= a && b <= n_) || (!Forward && b <= cut)) {\n            S next = Forward\
    \ ? op_(acc, tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc\
    \ = std::move(next); return std::nullopt; }\n            if (b - a == 1) return\
    \ Forward ? a : b;\n        }\n        push(k);\n        const I m = a + (b -\
    \ a) / 2;\n        if constexpr (Forward) {\n            if (auto z = search<true>(2\
    \ * k, a, m, cut, acc, ok)) return z;\n            return search<true>(2 * k +\
    \ 1, m, b, cut, acc, ok);\n        } else {\n            if (auto z = search<false>(2\
    \ * k + 1, m, b, cut, acc, ok)) return z;\n            return search<false>(2\
    \ * k, a, m, cut, acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I\
    \ n, S identity, Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/PotentialUnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html\n\
    #line 4 \"daily/data-structure/PotentialUnionFind.hpp\"\n#include <functional>\n\
    #line 9 \"daily/data-structure/PotentialUnionFind.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// An accepted constraint impose(u,v,x) means A_u = A_v * x.\ntemplate<class\
    \ T, class Op, class Inv, class Eq = std::equal_to<T>>\nclass PotentialUnionFind\
    \ {\n    std::vector<int> parent_;\n    std::vector<T> link_; // inverse(A_parent[v])\
    \ * A_v\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]] Inv inv_;\n\
    \    [[no_unique_address]] Eq eq_;\n    int components_;\n\n    static std::size_t\
    \ checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"negative\
    \ potential DSU size\");\n        return std::size_t(n);\n    }\n\npublic:\n \
    \   PotentialUnionFind(int n, T identity, Op op, Inv inverse, Eq equal = {})\n\
    \        : parent_(checked(n), -1), link_(parent_.size(), identity),\n       \
    \   op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)), components_(n)\
    \ {}\n\n    int leader(int v) {\n        const int p = parent_.at(v);\n      \
    \  if (p < 0) return v;\n        const int root = leader(p);\n        link_[v]\
    \ = op_(link_[p], link_[v]);\n        return parent_[v] = root;\n    }\n    bool\
    \ same(int u, int v) { return leader(u) == leader(v); }\n    int size(int v) {\
    \ return -parent_[leader(v)]; }\n    int component_count() const noexcept { return\
    \ components_; }\n\n    std::optional<T> relation(int u, int v) {\n        if\
    \ (!same(u, v)) return std::nullopt;\n        return op_(inv_(link_[v]), link_[u]);\n\
    \    }\n\n    // Return false and do not retain the new constraint if it contradicts\
    \ the old ones.\n    bool impose(int u, int v, const T& x) {\n        int ru =\
    \ leader(u), rv = leader(v);\n        if (ru == rv) return eq_(link_[u], op_(link_[v],\
    \ x));\n        T shift = op_(op_(link_[v], x), inv_(link_[u]));\n        if (parent_[rv]\
    \ > parent_[ru]) {\n            std::swap(ru, rv);\n            shift = inv_(shift);\n\
    \        }\n        parent_[rv] += parent_[ru];\n        parent_[ru] = rv;\n \
    \       link_[ru] = std::move(shift);\n        --components_;\n        return\
    \ true;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RollbackUnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html\n\
    #line 7 \"daily/data-structure/RollbackUnionFind.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass RollbackUnionFind {\n    struct Change { int a, b, size_a, size_b;\
    \ };\n    std::vector<int> parent_;\n    std::vector<Change> history_;\n    int\
    \ components_;\n\n    static std::size_t checked(int n) {\n        if (n < 0)\
    \ throw std::invalid_argument(\"negative rollback DSU size\");\n        return\
    \ std::size_t(n);\n    }\n\npublic:\n    explicit RollbackUnionFind(int n) : parent_(checked(n),\
    \ -1), components_(n) {}\n    int leader(int v) const {\n        while (parent_.at(v)\
    \ >= 0) v = parent_[v];\n        return v;\n    }\n    bool same(int a, int b)\
    \ const { return leader(a) == leader(b); }\n    int size(int v) const { return\
    \ -parent_[leader(v)]; }\n    int component_count() const noexcept { return components_;\
    \ }\n\n    bool merge(int a, int b) {\n        a = leader(a); b = leader(b);\n\
    \        if (a == b) return false;\n        if (parent_[a] > parent_[b]) std::swap(a,\
    \ b);\n        history_.push_back({a, b, parent_[a], parent_[b]});\n        parent_[a]\
    \ += parent_[b];\n        parent_[b] = a;\n        --components_;\n        return\
    \ true;\n    }\n    std::size_t snapshot() const noexcept { return history_.size();\
    \ }\n    bool undo() {\n        if (history_.empty()) return false;\n        const\
    \ auto [a, b, pa, pb] = history_.back();\n        history_.pop_back();\n     \
    \   parent_[a] = pa; parent_[b] = pb;\n        ++components_;\n        return\
    \ true;\n    }\n    void rollback(std::size_t token) {\n        if (token > snapshot())\
    \ throw std::out_of_range(\"rollback DSU depth\");\n        while (snapshot()\
    \ > token) undo();\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/SlidingFoldQueue.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html\n\
    #line 7 \"daily/data-structure/SlidingFoldQueue.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Queue aggregation in front-to-back order, including noncommutative operations.\n\
    template<class T, class Op>\nclass SlidingFoldQueue {\n    T identity_;\n    [[no_unique_address]]\
    \ Op op_;\n    std::vector<std::pair<T, T>> in_, out_;\n\n    void transfer()\
    \ {\n        if (!out_.empty()) return;\n        while (!in_.empty()) {\n    \
    \        T value = std::move(in_.back().first);\n            T suffix = out_.empty()\
    \ ? value : op_(value, out_.back().second);\n            out_.emplace_back(std::move(value),\
    \ std::move(suffix));\n            in_.pop_back();\n        }\n    }\n\npublic:\n\
    \    SlidingFoldQueue(T identity, Op op) : identity_(std::move(identity)), op_(std::move(op))\
    \ {}\n    bool empty() const noexcept { return in_.empty() && out_.empty(); }\n\
    \    std::size_t size() const noexcept { return in_.size() + out_.size(); }\n\
    \    void push(T value) {\n        T prefix = in_.empty() ? value : op_(in_.back().second,\
    \ value);\n        in_.emplace_back(std::move(value), std::move(prefix));\n  \
    \  }\n    const T& front() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        return out_.back().first;\n\
    \    }\n    void pop() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        out_.pop_back();\n    }\n\
    \    T fold() const {\n        if (out_.empty()) return in_.empty() ? identity_\
    \ : in_.back().second;\n        if (in_.empty()) return out_.back().second;\n\
    \        return op_(out_.back().second, in_.back().second);\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 4 \"daily/data-structure/UnionFind.hpp\"\n#include <cstdint>\n#line 9 \"\
    daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 9 \"tests/daily_standard_structures.cpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <deque>\n\
    #line 14 \"tests/daily_standard_structures.cpp\"\n#include <numeric>\n#include\
    \ <random>\n#include <string>\n\nusing namespace eez::daily;\nstd::mt19937 rng(998244353);\n\
    int pick(int n) { assert(n > 0); return static_cast<int>(rng() % static_cast<unsigned>(n));\
    \ }\n\ntemplate<class F> bool out_of_range(F f) {\n    try { f(); return false;\
    \ } catch (const std::out_of_range&) { return true; }\n}\nstd::string join(const\
    \ std::vector<std::string>& a, int l, int r) {\n    return std::accumulate(a.begin()\
    \ + l, a.begin() + r, std::string{});\n}\nvoid test_fenwick() {\n    RangeFenwickTree<long\
    \ long> singleton(1);\n    singleton.add(0, 1, std::numeric_limits<long long>::min());\n\
    \    assert(singleton.get(0) == std::numeric_limits<long long>::min());\n    for\
    \ (int n : {0, 1, 2, 7, 16, 27, 64, 79}) {\n        std::vector<long long> a(n);\n\
    \        for (auto& x : a) x = pick(5);\n        auto b = a;\n        FenwickTree\
    \ bit(a);\n        RangeFenwickTree range(b);\n        for (int q = 0; q < 1200;\
    \ ++q) {\n            int l = pick(n + 1), r = pick(n + 1);\n            if (l\
    \ > r) std::swap(l, r);\n            const int y = pick(23) - 11;\n          \
    \  if (n && q % 3 == 0) {\n                const int i = pick(n);\n          \
    \      if (q & 1) { const int delta = pick(8); bit.add(i, delta); a[i] += delta;\
    \ }\n                else { bit.set(i, y + 11); a[i] = y + 11; }\n           \
    \ }\n            range.add(l, r, y);\n            for (int i = l; i < r; ++i)\
    \ b[i] += y;\n            assert(bit.sum(l, r) == std::accumulate(a.begin()+l,\
    \ a.begin()+r, 0LL));\n            assert(range.sum(l, r) == std::accumulate(b.begin()+l,\
    \ b.begin()+r, 0LL));\n            assert(range.prefix_sum(r) == std::accumulate(b.begin(),\
    \ b.begin()+r, 0LL));\n            const long long total = std::accumulate(a.begin(),\
    \ a.end(), 0LL);\n            const long long target = pick(static_cast<int>(total)\
    \ + 3) - 1;\n            int want = 0;\n            for (long long prefix=0; want<n\
    \ && prefix+a[want]<target; ++want) prefix+=a[want];\n            assert(bit.lower_bound(target)\
    \ == std::size_t(want));\n        }\n        assert(out_of_range([&] { bit.get(n);\
    \ }));\n        assert(out_of_range([&] { range.add(0, n + 1, 0); }));\n    }\n\
    }\nvoid test_segment() {\n    auto cat = [](const std::string& l, const std::string&\
    \ r) { return l + r; };\n    auto put = [](char c, const std::string& s) { return\
    \ std::string(s.size(), c); };\n    auto newer = [](char f, char) { return f;\
    \ };\n    for (int n : {0, 1, 2, 5, 8, 19, 33}) {\n        std::vector<std::string>\
    \ a(n, \"a\"), b=a;\n        SegmentTree seg(a, std::string{}, cat);\n       \
    \ auto lazy = make_lazy_segment_tree<char>(b, std::string{}, cat, put, newer);\n\
    \        for (int q = 0; q < 1100; ++q) {\n            const int p = pick(n +\
    \ 1), r = pick(n + 1);\n            const auto l = std::min(p,r), u=std::max(p,r);\n\
    \            const char c = \"abcdef\"[pick(6)];\n            lazy.apply(l,u,c);\n\
    \            std::fill(b.begin()+l,b.begin()+u,std::string(1,c));\n          \
    \  if (n) {\n                int i=pick(n);\n                a[i]=std::string(1,c);\n\
    \                seg.set(i,a[i]);\n                if (q % 2) { lazy.set(i, \"\
    z\"); b[i]=\"z\"; }\n                else { lazy.apply(i, c); b[i]=std::string(1,c);\
    \ }\n                assert(seg.get(i)==a[i] && lazy.get(i)==b[i]);\n        \
    \    }\n            assert(seg.fold(l,u)==join(a,l,u));\n            assert(lazy.fold(l,u)==join(b,l,u));\n\
    \            assert(seg.all_fold()==join(a,0,n) && lazy.all_fold()==join(b,0,n));\n\
    \            for (bool left : {false,true}) {\n                for (int which=0;\
    \ which<2; ++which) {\n                    const auto& v = which ? b : a;\n  \
    \                  const auto goal = join(v,l,u);\n                    const auto\
    \ ok = [&](const std::string& x) {\n                        return left ? goal.ends_with(x)\
    \ : goal.starts_with(x);\n                    };\n                    const auto\
    \ got = which\n                        ? (left ? lazy.min_left(u,ok) : lazy.max_right(l,ok))\n\
    \                        : (left ? seg.min_left(u,ok) : seg.max_right(l,ok));\n\
    \                    assert(got == std::size_t(left ? l : u));\n             \
    \   }\n            }\n        }\n        assert(out_of_range([&] { seg.get(n);\
    \ }));\n        assert(out_of_range([&] { lazy.apply(n,'x'); }));\n    }\n}\n\
    void test_dual_and_lazy_affine() {\n    constexpr long long P = 998244353;\n \
    \   struct F { long long a,b; };\n    struct S { long long sum, len; };\n    auto\
    \ map = [](F f,long long x){ return (f.a*x+f.b)%P; };\n    auto map_sum=[](F f,S\
    \ s){ return S{(f.a*s.sum+f.b*s.len)%P,s.len}; };\n    auto composition=[](F f,F\
    \ g){ return F{f.a*g.a%P, (f.a*g.b+f.b)%P}; };\n    auto sum=[](S x,S y){ return\
    \ S{(x.sum+y.sum)%P,x.len+y.len}; };\n    for (int n : {0, 1, 2, 5, 16, 61}) {\n\
    \        std::vector<long long> a(n);\n        for (auto& x:a) x=pick(P);\n  \
    \      std::vector<S> orig;\n        for (auto x:a) orig.push_back({x,1});\n \
    \       auto dual=make_dual_segment_tree<F>(a,map,composition);\n        auto\
    \ lazy=make_lazy_segment_tree<F>(orig,S{},sum,map_sum,composition);\n        for\
    \ (int q=0;q<2000;++q) {\n            auto l=pick(n+1), r=pick(n+1);\n       \
    \     if (l>r) std::swap(l,r);\n            if (q%7 != 0) {\n                F\
    \ f{pick(11),pick(P)};\n                dual.apply(l,r,f); lazy.apply(l,r,f);\n\
    \                for (int i=l;i<r;++i) a[i]=map(f,a[i]);\n            } else if\
    \ (n) {\n                const int i=pick(n);\n                a[i]=pick(P);\n\
    \                dual.set(i,a[i]); lazy.set(i,{a[i],1});\n            }\n    \
    \        if (n) assert(dual.get(q%n)==a[q%n] && lazy.get(q%n).sum==a[q%n]);\n\
    \            assert(lazy.fold(l,r).sum==std::accumulate(a.begin()+l,a.begin()+r,0LL)%P);\n\
    \        }\n    }\n}\nvoid test_dsu() {\n    constexpr int n=22;\n    for(int\
    \ trial=0;trial<130;++trial) {\n        UnionFind dsu(n);\n        RollbackUnionFind\
    \ rollback(n);\n        std::vector<int> labels(n);\n        std::iota(labels.begin(),labels.end(),0);\n\
    \        std::vector<std::vector<int>> before;\n        for(int q=0;q<300;++q)\
    \ {\n            if (q % 5 == 0 && !before.empty()) {\n                const auto\
    \ s=pick(static_cast<int>(before.size()));\n                labels=before[s];\
    \ before.resize(s); rollback.rollback(s);\n                dsu=UnionFind(n);\n\
    \                for(int i=0;i<n;++i) for(int j=0;j<i;++j)\n                 \
    \   if(labels[i]==labels[j]) dsu.merge(i,j);\n            } else if (q % 7==0\
    \ && !before.empty()) {\n                assert(rollback.undo()); labels=before.back();\
    \ before.pop_back();\n                dsu=UnionFind(n);\n                for(int\
    \ i=0;i<n;++i) for(int j=0;j<i;++j)\n                    if(labels[i]==labels[j])\
    \ dsu.merge(i,j);\n            } else {\n                const int u=pick(n),v=pick(n);\n\
    \                const bool merge=labels[u]!=labels[v];\n                assert(dsu.merge(u,v)==merge\
    \ && rollback.merge(u,v)==merge);\n                if (merge) {\n            \
    \        before.push_back(labels);\n                    const int old=labels[u],\
    \ replacement=labels[v];\n                    std::replace(labels.begin(),labels.end(),old,replacement);\n\
    \                }\n            }\n            const auto groups=dsu.groups();\n\
    \            assert(rollback.snapshot()==before.size());\n            assert(groups.size()==dsu.component_count()\
    \ && groups.size()==std::size_t(rollback.component_count()));\n            for(const\
    \ auto& g:groups) for(int u:g) {\n                assert(dsu.size(u)==int(g.size())\
    \ && rollback.size(u)==int(g.size()));\n                for (int v=0;v<n;++v)\
    \ {\n                    assert(dsu.same(u,v)==(labels[u]==labels[v]));\n    \
    \                assert(rollback.same(u,v)==(labels[u]==labels[v]));\n       \
    \         }\n            }\n        }\n    }\n    RollbackUnionFind empty(0);\n\
    \    assert(!empty.undo() && out_of_range([&] { empty.rollback(1); }));\n}\nvoid\
    \ test_noncomm_potential() {\n    using Perm=std::array<int,3>;\n    const Perm\
    \ identity{0,1,2};\n    auto op=[](Perm a,Perm b){ return Perm{a[b[0]],a[b[1]],a[b[2]]};\
    \ };\n    auto inverse=[](Perm a) { Perm inv{}; for(int i=0;i<3;++i) inv[a[i]]=i;\
    \ return inv; };\n    std::vector<Perm> perms{identity};\n    for(Perm a=identity;\
    \ std::next_permutation(a.begin(),a.end()); ) perms.push_back(a);\n    constexpr\
    \ int n=18;\n    for (int trial=0; trial<130; ++trial) {\n        PotentialUnionFind\
    \ tree(n,identity,op,inverse);\n        std::vector<std::vector<std::pair<int,Perm>>>\
    \ graph(n);\n        auto ref=[&](int u,int v)->std::optional<Perm>{\n       \
    \     std::vector<std::optional<Perm>> seen(n);\n            std::deque<int> q{v};\
    \ seen[v]=identity;\n            while(!q.empty()) {\n                int from=q.front();\
    \ q.pop_front();\n                for(auto [to,w]:graph[from]) if(!seen[to]) {\n\
    \                    seen[to]=op(*seen[from],w); q.push_back(to);\n          \
    \      }\n            }\n            return seen[u];\n        };\n        for(int\
    \ q=0;q<350;++q) {\n            int u=pick(n),v=pick(n);\n            const Perm\
    \ x=perms[pick(6)];\n            auto rel=ref(u,v);\n            assert(tree.relation(u,v)==rel);\n\
    \            assert(tree.impose(u,v,x)==(!rel||*rel==x));\n            if(!rel){graph[v].push_back({u,x});graph[u].push_back({v,inverse(x)});}\n\
    \            u=pick(n); v=pick(n);\n            assert(tree.relation(u,v)==ref(u,v));\n\
    \        }\n    }\n}\nvoid test_queue() {\n    auto cat=[](const std::string&\
    \ a,const std::string& b){return a+b;};\n    SlidingFoldQueue q(std::string{},cat);\n\
    \    std::deque<std::string> ref;\n    for (int step=0;step<9000;++step) {\n \
    \       if(ref.empty() || (ref.size()<53 && pick(2))) {\n            auto x=std::to_string(pick(10))+\"\
    !\";\n            ref.push_back(x); q.push(x);\n        } else {\n           \
    \ assert(q.front()==ref.front());\n            q.pop(); ref.pop_front();\n   \
    \     }\n        assert(q.size()==ref.size() && q.empty()==ref.empty());\n   \
    \     assert(q.fold()==std::accumulate(ref.begin(),ref.end(),std::string{}));\n\
    \    }\n    while(!q.empty()) q.pop();\n    assert(out_of_range([&]{ q.pop();\
    \ }) && q.fold().empty());\n}\nint main() {\n    test_fenwick(); test_segment();\
    \ test_dual_and_lazy_affine();\n    test_dsu(); test_noncomm_potential(); test_queue();\n\
    }\n"
  code: "#include \"../daily/data-structure/DualSegmentTree.hpp\"\n#include \"../daily/data-structure/FenwickTree.hpp\"\
    \n#include \"../daily/data-structure/LazySegmentTree.hpp\"\n#include \"../daily/data-structure/PotentialUnionFind.hpp\"\
    \n#include \"../daily/data-structure/RollbackUnionFind.hpp\"\n#include \"../daily/data-structure/SegmentTree.hpp\"\
    \n#include \"../daily/data-structure/SlidingFoldQueue.hpp\"\n#include \"../daily/data-structure/UnionFind.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <deque>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <string>\n\n\
    using namespace eez::daily;\nstd::mt19937 rng(998244353);\nint pick(int n) { assert(n\
    \ > 0); return static_cast<int>(rng() % static_cast<unsigned>(n)); }\n\ntemplate<class\
    \ F> bool out_of_range(F f) {\n    try { f(); return false; } catch (const std::out_of_range&)\
    \ { return true; }\n}\nstd::string join(const std::vector<std::string>& a, int\
    \ l, int r) {\n    return std::accumulate(a.begin() + l, a.begin() + r, std::string{});\n\
    }\nvoid test_fenwick() {\n    RangeFenwickTree<long long> singleton(1);\n    singleton.add(0,\
    \ 1, std::numeric_limits<long long>::min());\n    assert(singleton.get(0) == std::numeric_limits<long\
    \ long>::min());\n    for (int n : {0, 1, 2, 7, 16, 27, 64, 79}) {\n        std::vector<long\
    \ long> a(n);\n        for (auto& x : a) x = pick(5);\n        auto b = a;\n \
    \       FenwickTree bit(a);\n        RangeFenwickTree range(b);\n        for (int\
    \ q = 0; q < 1200; ++q) {\n            int l = pick(n + 1), r = pick(n + 1);\n\
    \            if (l > r) std::swap(l, r);\n            const int y = pick(23) -\
    \ 11;\n            if (n && q % 3 == 0) {\n                const int i = pick(n);\n\
    \                if (q & 1) { const int delta = pick(8); bit.add(i, delta); a[i]\
    \ += delta; }\n                else { bit.set(i, y + 11); a[i] = y + 11; }\n \
    \           }\n            range.add(l, r, y);\n            for (int i = l; i\
    \ < r; ++i) b[i] += y;\n            assert(bit.sum(l, r) == std::accumulate(a.begin()+l,\
    \ a.begin()+r, 0LL));\n            assert(range.sum(l, r) == std::accumulate(b.begin()+l,\
    \ b.begin()+r, 0LL));\n            assert(range.prefix_sum(r) == std::accumulate(b.begin(),\
    \ b.begin()+r, 0LL));\n            const long long total = std::accumulate(a.begin(),\
    \ a.end(), 0LL);\n            const long long target = pick(static_cast<int>(total)\
    \ + 3) - 1;\n            int want = 0;\n            for (long long prefix=0; want<n\
    \ && prefix+a[want]<target; ++want) prefix+=a[want];\n            assert(bit.lower_bound(target)\
    \ == std::size_t(want));\n        }\n        assert(out_of_range([&] { bit.get(n);\
    \ }));\n        assert(out_of_range([&] { range.add(0, n + 1, 0); }));\n    }\n\
    }\nvoid test_segment() {\n    auto cat = [](const std::string& l, const std::string&\
    \ r) { return l + r; };\n    auto put = [](char c, const std::string& s) { return\
    \ std::string(s.size(), c); };\n    auto newer = [](char f, char) { return f;\
    \ };\n    for (int n : {0, 1, 2, 5, 8, 19, 33}) {\n        std::vector<std::string>\
    \ a(n, \"a\"), b=a;\n        SegmentTree seg(a, std::string{}, cat);\n       \
    \ auto lazy = make_lazy_segment_tree<char>(b, std::string{}, cat, put, newer);\n\
    \        for (int q = 0; q < 1100; ++q) {\n            const int p = pick(n +\
    \ 1), r = pick(n + 1);\n            const auto l = std::min(p,r), u=std::max(p,r);\n\
    \            const char c = \"abcdef\"[pick(6)];\n            lazy.apply(l,u,c);\n\
    \            std::fill(b.begin()+l,b.begin()+u,std::string(1,c));\n          \
    \  if (n) {\n                int i=pick(n);\n                a[i]=std::string(1,c);\n\
    \                seg.set(i,a[i]);\n                if (q % 2) { lazy.set(i, \"\
    z\"); b[i]=\"z\"; }\n                else { lazy.apply(i, c); b[i]=std::string(1,c);\
    \ }\n                assert(seg.get(i)==a[i] && lazy.get(i)==b[i]);\n        \
    \    }\n            assert(seg.fold(l,u)==join(a,l,u));\n            assert(lazy.fold(l,u)==join(b,l,u));\n\
    \            assert(seg.all_fold()==join(a,0,n) && lazy.all_fold()==join(b,0,n));\n\
    \            for (bool left : {false,true}) {\n                for (int which=0;\
    \ which<2; ++which) {\n                    const auto& v = which ? b : a;\n  \
    \                  const auto goal = join(v,l,u);\n                    const auto\
    \ ok = [&](const std::string& x) {\n                        return left ? goal.ends_with(x)\
    \ : goal.starts_with(x);\n                    };\n                    const auto\
    \ got = which\n                        ? (left ? lazy.min_left(u,ok) : lazy.max_right(l,ok))\n\
    \                        : (left ? seg.min_left(u,ok) : seg.max_right(l,ok));\n\
    \                    assert(got == std::size_t(left ? l : u));\n             \
    \   }\n            }\n        }\n        assert(out_of_range([&] { seg.get(n);\
    \ }));\n        assert(out_of_range([&] { lazy.apply(n,'x'); }));\n    }\n}\n\
    void test_dual_and_lazy_affine() {\n    constexpr long long P = 998244353;\n \
    \   struct F { long long a,b; };\n    struct S { long long sum, len; };\n    auto\
    \ map = [](F f,long long x){ return (f.a*x+f.b)%P; };\n    auto map_sum=[](F f,S\
    \ s){ return S{(f.a*s.sum+f.b*s.len)%P,s.len}; };\n    auto composition=[](F f,F\
    \ g){ return F{f.a*g.a%P, (f.a*g.b+f.b)%P}; };\n    auto sum=[](S x,S y){ return\
    \ S{(x.sum+y.sum)%P,x.len+y.len}; };\n    for (int n : {0, 1, 2, 5, 16, 61}) {\n\
    \        std::vector<long long> a(n);\n        for (auto& x:a) x=pick(P);\n  \
    \      std::vector<S> orig;\n        for (auto x:a) orig.push_back({x,1});\n \
    \       auto dual=make_dual_segment_tree<F>(a,map,composition);\n        auto\
    \ lazy=make_lazy_segment_tree<F>(orig,S{},sum,map_sum,composition);\n        for\
    \ (int q=0;q<2000;++q) {\n            auto l=pick(n+1), r=pick(n+1);\n       \
    \     if (l>r) std::swap(l,r);\n            if (q%7 != 0) {\n                F\
    \ f{pick(11),pick(P)};\n                dual.apply(l,r,f); lazy.apply(l,r,f);\n\
    \                for (int i=l;i<r;++i) a[i]=map(f,a[i]);\n            } else if\
    \ (n) {\n                const int i=pick(n);\n                a[i]=pick(P);\n\
    \                dual.set(i,a[i]); lazy.set(i,{a[i],1});\n            }\n    \
    \        if (n) assert(dual.get(q%n)==a[q%n] && lazy.get(q%n).sum==a[q%n]);\n\
    \            assert(lazy.fold(l,r).sum==std::accumulate(a.begin()+l,a.begin()+r,0LL)%P);\n\
    \        }\n    }\n}\nvoid test_dsu() {\n    constexpr int n=22;\n    for(int\
    \ trial=0;trial<130;++trial) {\n        UnionFind dsu(n);\n        RollbackUnionFind\
    \ rollback(n);\n        std::vector<int> labels(n);\n        std::iota(labels.begin(),labels.end(),0);\n\
    \        std::vector<std::vector<int>> before;\n        for(int q=0;q<300;++q)\
    \ {\n            if (q % 5 == 0 && !before.empty()) {\n                const auto\
    \ s=pick(static_cast<int>(before.size()));\n                labels=before[s];\
    \ before.resize(s); rollback.rollback(s);\n                dsu=UnionFind(n);\n\
    \                for(int i=0;i<n;++i) for(int j=0;j<i;++j)\n                 \
    \   if(labels[i]==labels[j]) dsu.merge(i,j);\n            } else if (q % 7==0\
    \ && !before.empty()) {\n                assert(rollback.undo()); labels=before.back();\
    \ before.pop_back();\n                dsu=UnionFind(n);\n                for(int\
    \ i=0;i<n;++i) for(int j=0;j<i;++j)\n                    if(labels[i]==labels[j])\
    \ dsu.merge(i,j);\n            } else {\n                const int u=pick(n),v=pick(n);\n\
    \                const bool merge=labels[u]!=labels[v];\n                assert(dsu.merge(u,v)==merge\
    \ && rollback.merge(u,v)==merge);\n                if (merge) {\n            \
    \        before.push_back(labels);\n                    const int old=labels[u],\
    \ replacement=labels[v];\n                    std::replace(labels.begin(),labels.end(),old,replacement);\n\
    \                }\n            }\n            const auto groups=dsu.groups();\n\
    \            assert(rollback.snapshot()==before.size());\n            assert(groups.size()==dsu.component_count()\
    \ && groups.size()==std::size_t(rollback.component_count()));\n            for(const\
    \ auto& g:groups) for(int u:g) {\n                assert(dsu.size(u)==int(g.size())\
    \ && rollback.size(u)==int(g.size()));\n                for (int v=0;v<n;++v)\
    \ {\n                    assert(dsu.same(u,v)==(labels[u]==labels[v]));\n    \
    \                assert(rollback.same(u,v)==(labels[u]==labels[v]));\n       \
    \         }\n            }\n        }\n    }\n    RollbackUnionFind empty(0);\n\
    \    assert(!empty.undo() && out_of_range([&] { empty.rollback(1); }));\n}\nvoid\
    \ test_noncomm_potential() {\n    using Perm=std::array<int,3>;\n    const Perm\
    \ identity{0,1,2};\n    auto op=[](Perm a,Perm b){ return Perm{a[b[0]],a[b[1]],a[b[2]]};\
    \ };\n    auto inverse=[](Perm a) { Perm inv{}; for(int i=0;i<3;++i) inv[a[i]]=i;\
    \ return inv; };\n    std::vector<Perm> perms{identity};\n    for(Perm a=identity;\
    \ std::next_permutation(a.begin(),a.end()); ) perms.push_back(a);\n    constexpr\
    \ int n=18;\n    for (int trial=0; trial<130; ++trial) {\n        PotentialUnionFind\
    \ tree(n,identity,op,inverse);\n        std::vector<std::vector<std::pair<int,Perm>>>\
    \ graph(n);\n        auto ref=[&](int u,int v)->std::optional<Perm>{\n       \
    \     std::vector<std::optional<Perm>> seen(n);\n            std::deque<int> q{v};\
    \ seen[v]=identity;\n            while(!q.empty()) {\n                int from=q.front();\
    \ q.pop_front();\n                for(auto [to,w]:graph[from]) if(!seen[to]) {\n\
    \                    seen[to]=op(*seen[from],w); q.push_back(to);\n          \
    \      }\n            }\n            return seen[u];\n        };\n        for(int\
    \ q=0;q<350;++q) {\n            int u=pick(n),v=pick(n);\n            const Perm\
    \ x=perms[pick(6)];\n            auto rel=ref(u,v);\n            assert(tree.relation(u,v)==rel);\n\
    \            assert(tree.impose(u,v,x)==(!rel||*rel==x));\n            if(!rel){graph[v].push_back({u,x});graph[u].push_back({v,inverse(x)});}\n\
    \            u=pick(n); v=pick(n);\n            assert(tree.relation(u,v)==ref(u,v));\n\
    \        }\n    }\n}\nvoid test_queue() {\n    auto cat=[](const std::string&\
    \ a,const std::string& b){return a+b;};\n    SlidingFoldQueue q(std::string{},cat);\n\
    \    std::deque<std::string> ref;\n    for (int step=0;step<9000;++step) {\n \
    \       if(ref.empty() || (ref.size()<53 && pick(2))) {\n            auto x=std::to_string(pick(10))+\"\
    !\";\n            ref.push_back(x); q.push(x);\n        } else {\n           \
    \ assert(q.front()==ref.front());\n            q.pop(); ref.pop_front();\n   \
    \     }\n        assert(q.size()==ref.size() && q.empty()==ref.empty());\n   \
    \     assert(q.fold()==std::accumulate(ref.begin(),ref.end(),std::string{}));\n\
    \    }\n    while(!q.empty()) q.pop();\n    assert(out_of_range([&]{ q.pop();\
    \ }) && q.fold().empty());\n}\nint main() {\n    test_fenwick(); test_segment();\
    \ test_dual_and_lazy_affine();\n    test_dsu(); test_noncomm_potential(); test_queue();\n\
    }\n"
  dependsOn:
  - daily/data-structure/DualSegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/PotentialUnionFind.hpp
  - daily/data-structure/RollbackUnionFind.hpp
  - daily/data-structure/SlidingFoldQueue.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily_standard_structures.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_standard_structures.cpp
layout: document
redirect_from:
- /library/tests/daily_standard_structures.cpp
- /library/tests/daily_standard_structures.cpp.html
title: tests/daily_standard_structures.cpp
---
