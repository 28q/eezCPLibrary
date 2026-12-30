---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllIntervalsSingletonRepairs.hpp
    title: "\u5168\u533A\u9593\u306B\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024\
      \u3092\u4F5C\u308B\u6700\u5C11\u70B9\u7F6E\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/ChargedNeighborPainting.hpp
    title: "\u70B9\u3054\u3068\u306E\u96A3\u63A5\u6709\u52B9\u5316\u56DE\u6570\u4E0A\
      \u9650\u4ED8\u304D\u3067\u5168\u70B9\u3092\u6709\u52B9\u5316\u3059\u308B\u6700\
      \u5C0F\u521D\u671F\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/DecliningTrackRewardIndex.hpp
    title: "\u63A5\u982D\u7D2F\u7A4D\u9577\u306B\u5BFE\u3059\u308B\u7B49\u5DEE\u6570\
      \u5217\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B\u533A\u9593\u53F3\u7AEF"
  - icon: ':warning:'
    path: daily/algorithm/FlattenedSubarraySumRows.hpp
    title: "\u5168\u533A\u9593\u548C\u3092\u958B\u59CB\u4F4D\u7F6E\u9806\u306B\u4E26\
      \u3079\u305F\u4EEE\u60F3\u5217\u306E\u7BC4\u56F2\u548C"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicRankErasureSurvivor.hpp
    title: "\u9806\u4F4D\u306E\u500D\u6570\u3092\u4F55\u5EA6\u3082\u540C\u6642\u6D88\
      \u53BB\u3057\u305F\u5F8C\u306E\u5143\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/PrefixMaximumAgreementTotal.hpp
    title: "\u533A\u9593\u3054\u3068\u306E\u63A5\u982D\u6700\u5927\u3092\u4FDD\u3063\
      \u3066\u5225\u5217\u3068\u306E\u4E00\u81F4\u6570\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnitStepSubarraySumBands.hpp
    title: "\u4E00\u4F8B\u5916\u3092\u9664\u304D\u6B63\u8CA0\u4E00\u306E\u5217\u3067\
      \u53D6\u308A\u5F97\u308B\u533A\u9593\u548C\u3092\u5727\u7E2E\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllIntervalsSingletonRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AllIntervalsSingletonRepairs.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// compose(newer, older) applies\
    \ older first, then newer.\ntemplate<class S, class F, class Op, class Mapping,\
    \ class Compose>\nclass LazySegmentTree {\n    using I = std::size_t;\n    I n_,\
    \ base_;\n    S identity_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<S>\
    \ tree_;\n    std::vector<std::optional<F>> lazy_;\n\n    void pull(I k) { tree_[k]\
    \ = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void cover(I k, const F& f) {\n\
    \        tree_[k] = map_(f, tree_[k]);\n        if (k < base_) {\n           \
    \ if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n            else lazy_[k]\
    \ = f;\n        }\n    }\n    void push(I k) {\n        if (!lazy_[k]) return;\n\
    \        cover(2 * k, *lazy_[k]);\n        cover(2 * k + 1, *lazy_[k]);\n    \
    \    lazy_[k].reset();\n    }\n    void check(I l, I r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"lazy segment tree range\");\n    }\n\
    \    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b\
    \ <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n    \
    \    push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a, m,\
    \ l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n        pull(k);\n    }\n\
    \    S query(I k, I a, I b, I l, I r) {\n        if (r <= a || b <= l) return\
    \ identity_;\n        if (l <= a && b <= r) return tree_[k];\n        push(k);\n\
    \        const I m = a + (b - a) / 2;\n        S left = query(2 * k, a, m, l,\
    \ r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n    }\n    I leaf(I\
    \ i) {\n        for (I k = 1, a = 0, b = base_; k < base_;) {\n            push(k);\n\
    \            const I m = a + (b - a) / 2;\n            if (i < m) { k *= 2; b\
    \ = m; }\n            else { k = 2 * k + 1; a = m; }\n        }\n        return\
    \ base_ + i;\n    }\n    template<bool Forward, class Pred>\n    std::optional<I>\
    \ search(I k, I a, I b, I cut, S& acc, const Pred& ok) {\n        if constexpr\
    \ (Forward) { if (b <= cut || a >= n_) return std::nullopt; }\n        else {\
    \ if (a >= cut) return std::nullopt; }\n        if ((Forward && cut <= a && b\
    \ <= n_) || (!Forward && b <= cut)) {\n            S next = Forward ? op_(acc,\
    \ tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc = std::move(next);\
    \ return std::nullopt; }\n            if (b - a == 1) return Forward ? a : b;\n\
    \        }\n        push(k);\n        const I m = a + (b - a) / 2;\n        if\
    \ constexpr (Forward) {\n            if (auto z = search<true>(2 * k, a, m, cut,\
    \ acc, ok)) return z;\n            return search<true>(2 * k + 1, m, b, cut, acc,\
    \ ok);\n        } else {\n            if (auto z = search<false>(2 * k + 1, m,\
    \ b, cut, acc, ok)) return z;\n            return search<false>(2 * k, a, m, cut,\
    \ acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I n, S identity,\
    \ Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\
    \n#include <map>\n#line 13 \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> all_intervals_singleton_repairs(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  const int inf = std::numeric_limits<int>::max();\n\
    \  auto tree = make_lazy_segment_tree<int>(\n      std::vector<int>(n, 0), inf,\
    \ [](int u, int v) { return std::min(u, v); },\n      [](int f, int x) { return\
    \ x == inf ? inf : x + f; }, [](int u, int v) { return u + v; });\n  std::map<int,\
    \ std::pair<int, int>> last;\n  std::vector<int> out;\n  int start = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    auto &v = last.try_emplace(a[i], -1, -1).first->second;\n\
    \    auto [p, q] = v;\n    tree.apply(q + 1, p + 1, -1);\n    tree.apply(p + 1,\
    \ i + 1, 1);\n    v = {i, p};\n    if (tree.fold(start, i + 1) == 0) {\n     \
    \ out.push_back(i);\n      start = i + 1;\n    }\n  }\n  return out;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ChargedNeighborPainting.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChargedNeighborPainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChargedNeighborPainting.hpp.html\n\
    #line 5 \"daily/algorithm/ChargedNeighborPainting.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/algorithm/ChargedNeighborPainting.hpp\"\n#include <queue>\n#line 13\
    \ \"daily/algorithm/ChargedNeighborPainting.hpp\"\n\nnamespace eez::daily {\n\
    struct ChargedPaintingPlan {\n  std::vector<int> seeds;\n  std::vector<std::pair<int,\
    \ int>> spread;\n};\ninline ChargedPaintingPlan charged_neighbor_painting(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  const int\
    \ n = static_cast<int>(a.size()), inf = n + 1;\n  std::array<int, 3> dp{0, inf,\
    \ inf};\n  std::vector<std::array<int, 3>> parent(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"negative charges\"\
    );\n    }\n    std::array<int, 3> nxt{inf, inf, inf};\n    for (int z = 0; z <\
    \ 3; ++z) {\n      for (int w = 0; w < (i + 1 == n ? 1 : 3); ++w) {\n        int\
    \ incoming = (z == 1) + (w == 2);\n        int outgoing = (z == 2) + (w == 1);\n\
    \        if (incoming > 1 || outgoing > a[i]) {\n          continue;\n       \
    \ }\n        int v = dp[z] + (incoming == 0);\n        if (v < nxt[w]) {\n   \
    \       nxt[w] = v;\n          parent[i][w] = z;\n        }\n      }\n    }\n\
    \    dp = nxt;\n  }\n  std::vector<int> edge(n + 1, 0);\n  for (int i = n - 1;\
    \ i >= 0; --i) {\n    edge[i] = parent[i][edge[i + 1]];\n  }\n  ChargedPaintingPlan\
    \ result;\n  std::queue<int> q;\n  for (int i = 0; i < n; ++i) {\n    if (edge[i]\
    \ != 1 && edge[i + 1] != 2) {\n      q.push(i);\n      result.seeds.push_back(i);\n\
    \    }\n  }\n  while (!q.empty()) {\n    int i = q.front();\n    q.pop();\n  \
    \  if (edge[i] == 2) {\n      result.spread.emplace_back(i, i - 1);\n      q.push(i\
    \ - 1);\n    }\n    if (edge[i + 1] == 1) {\n      result.spread.emplace_back(i,\
    \ i + 1);\n      q.push(i + 1);\n    }\n  }\n  return result;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/PeriodicRankErasureSurvivor.hpp\"\n  \
    \           // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicRankErasureSurvivor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicRankErasureSurvivor.hpp.html\n\
    #line 11 \"daily/algorithm/PeriodicRankErasureSurvivor.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> periodic_rank_erasure_survivor(std::uint64_t\
    \ n,\n                                                                   std::uint64_t\
    \ divisor,\n                                                                 \
    \  std::uint64_t rounds,\n                                                   \
    \                std::uint64_t rank) {\n  if (divisor == 0) {\n    throw std::invalid_argument(\"\
    zero divisor\");\n  }\n  if (rank >= n || (divisor == 1 && rounds > 0)) {\n  \
    \  return std::nullopt;\n  }\n  if (!rounds) {\n    return rank;\n  }\n  const\
    \ auto base = divisor - 1;\n  while (rounds) {\n    const auto q = rank / base;\n\
    \    if (!q) {\n      break;\n    }\n    const auto gap = base - rank % base;\n\
    \    const auto t = std::min(rounds, 1 + (gap - 1) / q);\n    if (t > (n - 1 -\
    \ rank) / q) {\n      return std::nullopt;\n    }\n    rank += t * q;\n    rounds\
    \ -= t;\n  }\n  return rank;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FlattenedSubarraySumRows.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlattenedSubarraySumRows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FlattenedSubarraySumRows.hpp.html\n\
    #line 10 \"daily/algorithm/FlattenedSubarraySumRows.hpp\"\n\nnamespace eez::daily\
    \ {\nclass FlattenedSubarraySumRows {\n  using I = std::int64_t;\n  int n_;\n\
    \  std::vector<I> s_, h_, full_;\n  I start(I l) const { return l * n_ - l * (l\
    \ - 1) / 2; }\n  I prefix(I k) const {\n    int lo = 0, hi = n_ + 1;\n    while\
    \ (hi - lo > 1) {\n      int m = lo + (hi - lo) / 2;\n      if (start(m) <= k)\
    \ {\n        lo = m;\n      } else {\n        hi = m;\n      }\n    }\n    if\
    \ (lo == n_) {\n      return full_.back();\n    }\n    int q = static_cast<int>(k\
    \ - start(lo));\n    return full_[lo] + h_[lo + q] - h_[lo] - static_cast<I>(q)\
    \ * s_[lo];\n  }\n\npublic:\n  explicit FlattenedSubarraySumRows(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    I abs_bound = 0, limit = std::numeric_limits<I>::max()\
    \ / 4;\n    s_.assign(n_ + 1, 0);\n    h_ = full_ = s_;\n    for (int i = 0; i\
    \ < n_; ++i) {\n      I v = a[i], c = static_cast<I>(i + 1) * (n_ - i), mag =\
    \ v < 0 ? -v : v;\n      if (mag && c > (limit - abs_bound) / mag) {\n       \
    \ throw std::overflow_error(\"absolute contribution bound\");\n      }\n     \
    \ abs_bound += c * mag;\n      s_[i + 1] = s_[i] + v;\n      h_[i + 1] = h_[i]\
    \ + s_[i + 1];\n    }\n    I row = 0;\n    for (int i = n_ - 1; i >= 0; --i) {\n\
    \      row += static_cast<I>(n_ - i) * a[i];\n      full_[i + 1] = row;\n    }\n\
    \    for (int i = 0; i < n_; ++i) {\n      full_[i + 1] += full_[i];\n    }\n\
    \  }\n  I size() const { return start(n_); }\n  I sum(I l, I r) const {\n    if\
    \ (l < 0 || r < l || r > size()) {\n      throw std::out_of_range(\"flattened\
    \ range\");\n    }\n    return prefix(r) - prefix(l);\n  }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/UnitStepSubarraySumBands.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitStepSubarraySumBands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitStepSubarraySumBands.hpp.html\n\
    #line 11 \"daily/algorithm/UnitStepSubarraySumBands.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::int64_t, std::int64_t>>\nunit_step_subarray_sum_bands(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<I, I>;\n  const int n = static_cast<int>(a.size());\n\
    \  int k = n;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] != 1 && a[i] != -1)\
    \ {\n      if (k != n) {\n        throw std::invalid_argument(\"multiple non-unit\
    \ steps\");\n      }\n      k = i;\n    }\n  }\n  I mn = 0, mx = 0;\n  auto block\
    \ = [&](int l, int r) {\n    I lo = 0, hi = 0;\n    for (int i = l; i < r; ++i)\
    \ {\n      lo = std::min<I>(0, lo + a[i]);\n      hi = std::max<I>(0, hi + a[i]);\n\
    \      mn = std::min(mn, lo);\n      mx = std::max(mx, hi);\n    }\n    return\
    \ P{lo, hi};\n  };\n  auto left = block(0, k);\n  if (k == n) {\n    return {{mn,\
    \ mx}};\n  }\n  block(k + 1, n);\n  I p = 0, lo = 0, hi = 0;\n  for (int i = k\
    \ + 1; i < n; ++i) {\n    p += a[i];\n    lo = std::min(lo, p);\n    hi = std::max(hi,\
    \ p);\n  }\n  P x{mn, mx}, y{left.first + a[k] + lo, left.second + a[k] + hi};\n\
    \  if (x.first > y.first) {\n    std::swap(x, y);\n  }\n  if (y.first <= x.second\
    \ + 1) {\n    return {{x.first, std::max(x.second, y.second)}};\n  }\n  return\
    \ {x, y};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DecliningTrackRewardIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecliningTrackRewardIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecliningTrackRewardIndex.hpp.html\n\
    #line 11 \"daily/algorithm/DecliningTrackRewardIndex.hpp\"\n\nnamespace eez::daily\
    \ {\nclass DecliningTrackRewardIndex {\n  using I = std::int64_t;\n  std::vector<I>\
    \ p_;\n\npublic:\n  explicit DecliningTrackRewardIndex(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    p_.push_back(0);\n\
    \    for (int x : a) {\n      if (x <= 0) {\n        throw std::invalid_argument(\"\
    nonpositive track\");\n      }\n      p_.push_back(p_.back() + x);\n    }\n  }\n\
    \  std::pair<int, I> finish(int start, int u) const {\n    int n = static_cast<int>(p_.size())\
    \ - 1;\n    if (start < 0 || start >= n) {\n      throw std::out_of_range(\"starting\
    \ track\");\n    }\n    auto begin = p_.begin() + start + 1;\n    auto it = std::lower_bound(begin,\
    \ p_.end(), p_[start] + static_cast<I>(u) + 1);\n    auto score = [&](I end) {\n\
    \      I d = 2 * (end - p_[start]) - (2 * static_cast<I>(u) + 1);\n      return\
    \ d < 0 ? -d : d;\n    };\n    if (it == p_.end() || (it != begin && score(*(it\
    \ - 1)) <= score(*it))) {\n      --it;\n    }\n    return {static_cast<int>(it\
    \ - p_.begin()) - 1, *it - p_[start]};\n  }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/PrefixMaximumAgreementTotal.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMaximumAgreementTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMaximumAgreementTotal.hpp.html\n\
    #line 10 \"daily/algorithm/PrefixMaximumAgreementTotal.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PrefixMaximumAgreement {\n  std::int64_t total = 0;\n  std::vector<std::int64_t>\
    \ contribution;\n};\ninline PrefixMaximumAgreement prefix_maximum_agreement_total(const\
    \ std::vector<int> &a,\n                                                     \
    \        const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n  }\n\
    \  const int n = static_cast<int>(a.size());\n  std::vector<int> st;\n  PrefixMaximumAgreement\
    \ result;\n  for (int i = 0; i < n; ++i) {\n    int starts = i + 1;\n    if (a[i]\
    \ != b[i]) {\n      int target = std::max(a[i], b[i]);\n      auto it = std::partition_point(st.begin(),\
    \ st.end(), [&](int j) { return a[j] >= target; });\n      starts = it == st.begin()\
    \ ? 0 : *(it - 1) + 1;\n    }\n    auto c = static_cast<std::int64_t>(starts)\
    \ * (n - i);\n    if (c > std::numeric_limits<std::int64_t>::max() - result.total)\
    \ {\n      throw std::overflow_error(\"agreement total\");\n    }\n    result.total\
    \ += c;\n    result.contribution.push_back(c);\n    while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n      st.pop_back();\n    }\n    st.push_back(i);\n  }\n  return\
    \ result;\n}\n} // namespace eez::daily\n#line 9 \"tests/sequence_transforms/range2_19.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing U = std::uint64_t;\nstatic bool good(const V &a)\
    \ {\n  for (int l = 0; l < (int)a.size(); ++l) {\n    std::map<int, int> ct;\n\
    \    for (int r = l; r < (int)a.size(); ++r) {\n      ++ct[a[r]];\n      if (std::none_of(ct.begin(),\
    \ ct.end(), [](const auto &e) { return e.second == 1; })) {\n        return false;\n\
    \      }\n    }\n  }\n  return true;\n}\nstatic int paint_brute(V a) {\n  int\
    \ n = a.size(), best = n;\n  auto rec = [&](auto &&self, int mask, int cost) ->\
    \ void {\n    if (cost >= best) {\n      return;\n    }\n    if (mask == (1 <<\
    \ n) - 1) {\n      best = cost;\n      return;\n    }\n    for (int x = 0; x <\
    \ n; ++x) {\n      if (!(mask >> x & 1)) {\n        for (int y : {x - 1, x + 1})\
    \ {\n          if (0 <= y && y < n && (mask >> y & 1) && a[y]) {\n           \
    \ --a[y];\n            self(self, mask | (1 << x), cost);\n            ++a[y];\n\
    \          }\n        }\n        self(self, mask | (1 << x), cost + 1);\n    \
    \  }\n    }\n  };\n  rec(rec, 0, 0);\n  return best;\n}\nstatic std::set<L> sums(const\
    \ V &a) {\n  std::set<L> out{0};\n  for (int i = 0; i < (int)a.size(); ++i) {\n\
    \    L s = 0;\n    for (int j = i; j < (int)a.size(); ++j) {\n      s += a[j];\n\
    \      out.insert(s);\n    }\n  }\n  return out;\n}\nstatic std::set<L> expand(const\
    \ V &a) {\n  std::set<L> out;\n  auto bands = unit_step_subarray_sum_bands(a);\n\
    \  assert(bands.size() <= 2);\n  for (auto [l, r] : bands) {\n    assert(l <=\
    \ r);\n    for (L x = l; x <= r; ++x) {\n      assert(out.insert(x).second);\n\
    \    }\n  }\n  return out;\n}\nstatic int match(const V &a, const V &b, int l,\
    \ int r) {\n  int best = -1;\n  auto rec = [&](auto &&self, int i, int mx, int\
    \ count) -> void {\n    if (i == r) {\n      best = std::max(best, count);\n \
    \     return;\n    }\n    int m = *std::max_element(a.begin() + l, a.begin() +\
    \ i + 1);\n    for (int x = -2; x <= 2; ++x) {\n      if (std::max(mx, x) == m)\
    \ {\n        self(self, i + 1, m, count + (x == b.at(i)));\n      }\n    }\n \
    \ };\n  rec(rec, l, INT_MIN, 0);\n  return best;\n}\nint main() {\n  std::mt19937\
    \ rng(121910);\n  long long checks = 0;\n  for (int t = 0; t < 820; ++t) {\n \
    \   int n = rng() % 9;\n    V a(n);\n    for (int &x : a) {\n      x = rng() %\
    \ 4;\n    }\n    auto v = all_intervals_singleton_repairs(a);\n    V f = a;\n\
    \    for (int x : v) {\n      f.at(x) = 10 + x;\n    }\n    assert(good(f));\n\
    \    int best = n;\n    for (int m = 0; m < (1 << n); ++m) {\n      V b = a;\n\
    \      int used = 0;\n      for (int i = 0; i < n; ++i) {\n        if (m >> i\
    \ & 1) {\n          b[i] = 10 + i;\n          ++used;\n        }\n      }\n  \
    \    if (used < best && good(b)) {\n        best = used;\n      }\n    }\n   \
    \ assert((int)v.size() == best);\n    ++checks;\n  }\n  for (int t = 0; t < 530;\
    \ ++t) {\n    int n = rng() % 7;\n    V a(n);\n    for (auto &x : a) {\n     \
    \ x = rng() % 4;\n    }\n    auto q = charged_neighbor_painting(a);\n    assert((int)q.seeds.size()\
    \ == paint_brute(a));\n    V covered(n);\n    for (int x : q.seeds) {\n      assert(!covered.at(x)++);\n\
    \    }\n    for (auto [s, d] : q.spread) {\n      assert((s + 1 == d || d + 1\
    \ == s) && covered.at(s) && !covered.at(d) && a.at(s) > 0);\n      --a[s];\n \
    \     covered[d] = 1;\n    }\n    assert(std::all_of(covered.begin(), covered.end(),\
    \ [](int x) { return x == 1; }));\n    ++checks;\n  }\n  for (int n = 0; n < 42;\
    \ ++n) {\n    for (int d = 1; d <= n + 2; ++d) {\n      V a(n);\n      std::iota(a.begin(),\
    \ a.end(), 0);\n      for (int rounds = 0; rounds <= 8; ++rounds) {\n        for\
    \ (int k = 0; k <= n; ++k) {\n          auto got = periodic_rank_erasure_survivor(n,\
    \ d, rounds, k);\n          if (k < (int)a.size()) {\n            assert(got ==\
    \ static_cast<U>(a[k]));\n          } else {\n            assert(!got);\n    \
    \      }\n          ++checks;\n        }\n        V b;\n        for (int i = 0;\
    \ i < (int)a.size(); ++i) {\n          if ((i + 1) % d) {\n            b.push_back(a[i]);\n\
    \          }\n        }\n        a = b;\n      }\n    }\n  }\n  for (int t = 0;\
    \ t < 500; ++t) {\n    int n = rng() % 9;\n    V a(n);\n    for (int &x : a) {\n\
    \      x = (int)(rng() % 17) - 8;\n    }\n    FlattenedSubarraySumRows z(a);\n\
    \    std::vector<L> p{0};\n    for (int l = 0; l < n; ++l) {\n      L sum = 0;\n\
    \      for (int r = l; r < n; ++r) {\n        sum += a[r];\n        p.push_back(p.back()\
    \ + sum);\n      }\n    }\n    assert(z.size() == (L)p.size() - 1);\n    for (int\
    \ l = 0; l < (int)p.size(); ++l) {\n      for (int r = l; r < (int)p.size(); ++r)\
    \ {\n        assert(z.sum(l, r) == p[r] - p[l]);\n        ++checks;\n      }\n\
    \    }\n    for (int &x : a) {\n      x = rng() % 2 ? 1 : -1;\n    }\n    if (n)\
    \ {\n      a[rng() % n] = (int)(rng() % 21) - 10;\n    }\n    assert(expand(a)\
    \ == sums(a));\n    ++checks;\n    for (int &x : a) {\n      x = 1 + rng() % 7;\n\
    \    }\n    DecliningTrackRewardIndex idx(a);\n    for (int l = 0; l < n; ++l)\
    \ {\n      for (int u = -3; u <= 20; ++u) {\n        int where = -1;\n       \
    \ L score = LLONG_MIN, s = 0, d = 0, g = 0;\n        for (int r = l; r < n; ++r)\
    \ {\n          for (int j = 0; j < a[r]; ++j) {\n            g += u - s++;\n \
    \         }\n          if (g > score) {\n            score = g;\n            where\
    \ = r;\n            d = s;\n          }\n        }\n        const auto q = idx.finish(l,\
    \ u);\n        assert(q.first == where && q.second == d);\n        ++checks;\n\
    \      }\n    }\n    if (n <= 5) {\n      V b(n);\n      for (int i = 0; i < n;\
    \ ++i) {\n        a[i] = (int)(rng() % 5) - 2;\n        b[i] = (int)(rng() % 5)\
    \ - 2;\n      }\n      int total = 0;\n      for (int l = 0; l < n; ++l) {\n \
    \       for (int r = l + 1; r <= n; ++r) {\n          total += match(a, b, l,\
    \ r);\n        }\n      }\n      auto got = prefix_maximum_agreement_total(a,\
    \ b);\n      assert(got.total == total &&\n             std::accumulate(got.contribution.begin(),\
    \ got.contribution.end(), L(0)) == total);\n      ++checks;\n    }\n  }\n  assert(periodic_rank_erasure_survivor(UINT64_MAX,\
    \ UINT64_MAX, UINT64_MAX, UINT64_MAX - 2) ==\n         UINT64_MAX - 2);\n  assert(!periodic_rank_erasure_survivor(UINT64_MAX,\
    \ 2, UINT64_MAX, 1));\n  bool over = false;\n  try {\n    FlattenedSubarraySumRows\
    \ bad(V(10000, INT_MAX));\n  } catch (const std::overflow_error &) {\n    over\
    \ = true;\n  }\n  assert(over);\n  // Official CF1969E, CF1849D, CF2169D2 and\
    \ CF2137F fixtures; adapters use zero-based positions.\n  for (const auto &[v,\
    \ k] : std::vector<std::pair<V, int>>{\n           {{2, 1, 2}, 0}, {{4, 4, 4,\
    \ 4}, 2}, {{3, 1, 2, 1, 2}, 1}, {{1, 3, 2, 1, 2}, 0}}) {\n    assert((int)all_intervals_singleton_repairs(v).size()\
    \ == k);\n    ++checks;\n  }\n  for (const auto &[v, k] : std::vector<std::pair<V,\
    \ int>>{\n           {{0, 2, 0}, 1}, {{0, 0, 1, 1}, 2}, {{0, 1, 0, 0, 1, 0, 2},\
    \ 4}}) {\n    assert((int)charged_neighbor_painting(v).seeds.size() == k);\n \
    \   ++checks;\n  }\n  for (auto [r, d, k, v] :\n       std::vector<std::array<U,\
    \ 4>>{{2, 3, 5, 10},\n                                     {2, 5, 1, 1},\n   \
    \                                  {20, 2, 1000000000000, 0},\n              \
    \                       {175, 10, 28, 2339030304},\n                         \
    \            {1000000000, 998244353, 1999999999, 4672518823},\n              \
    \                       {1, 1, 1, 0}}) {\n    auto z = periodic_rank_erasure_survivor(1000000000000,\
    \ d, r, k - 1);\n    assert(z ? *z + 1 == v : v == 0);\n    ++checks;\n  }\n \
    \ std::vector<V> as{{5, 3, 1}, {1, 2, 3, 4, 5},    {7, 1, 12, 10, 5, 8},\n   \
    \                 {1},       {5, 1, 2, 6, 3, 4}, {2, 2}};\n  std::vector<V> bs{{4,\
    \ 2, 1}, {1, 2, 3, 4, 5},    {9, 2, 4, 3, 6, 5},\n                    {2},   \
    \    {3, 1, 6, 5, 2, 4}, {1, 1}};\n  V ans{5, 35, 26, 0, 24, 1};\n  for (int j\
    \ = 0; j < 6; ++j) {\n    assert(prefix_maximum_agreement_total(as[j], bs[j]).total\
    \ == ans[j]);\n    ++checks;\n  }\n  std::cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/AllIntervalsSingletonRepairs.hpp\"\n#include \"\
    daily/algorithm/ChargedNeighborPainting.hpp\"\n#include \"daily/algorithm/PeriodicRankErasureSurvivor.hpp\"\
    \n#include \"daily/algorithm/FlattenedSubarraySumRows.hpp\"\n#include \"daily/algorithm/UnitStepSubarraySumBands.hpp\"\
    \n#include \"daily/algorithm/DecliningTrackRewardIndex.hpp\"\n#include \"daily/algorithm/PrefixMaximumAgreementTotal.hpp\"\
    \n#include <array>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing U = std::uint64_t;\n\
    static bool good(const V &a) {\n  for (int l = 0; l < (int)a.size(); ++l) {\n\
    \    std::map<int, int> ct;\n    for (int r = l; r < (int)a.size(); ++r) {\n \
    \     ++ct[a[r]];\n      if (std::none_of(ct.begin(), ct.end(), [](const auto\
    \ &e) { return e.second == 1; })) {\n        return false;\n      }\n    }\n \
    \ }\n  return true;\n}\nstatic int paint_brute(V a) {\n  int n = a.size(), best\
    \ = n;\n  auto rec = [&](auto &&self, int mask, int cost) -> void {\n    if (cost\
    \ >= best) {\n      return;\n    }\n    if (mask == (1 << n) - 1) {\n      best\
    \ = cost;\n      return;\n    }\n    for (int x = 0; x < n; ++x) {\n      if (!(mask\
    \ >> x & 1)) {\n        for (int y : {x - 1, x + 1}) {\n          if (0 <= y &&\
    \ y < n && (mask >> y & 1) && a[y]) {\n            --a[y];\n            self(self,\
    \ mask | (1 << x), cost);\n            ++a[y];\n          }\n        }\n     \
    \   self(self, mask | (1 << x), cost + 1);\n      }\n    }\n  };\n  rec(rec, 0,\
    \ 0);\n  return best;\n}\nstatic std::set<L> sums(const V &a) {\n  std::set<L>\
    \ out{0};\n  for (int i = 0; i < (int)a.size(); ++i) {\n    L s = 0;\n    for\
    \ (int j = i; j < (int)a.size(); ++j) {\n      s += a[j];\n      out.insert(s);\n\
    \    }\n  }\n  return out;\n}\nstatic std::set<L> expand(const V &a) {\n  std::set<L>\
    \ out;\n  auto bands = unit_step_subarray_sum_bands(a);\n  assert(bands.size()\
    \ <= 2);\n  for (auto [l, r] : bands) {\n    assert(l <= r);\n    for (L x = l;\
    \ x <= r; ++x) {\n      assert(out.insert(x).second);\n    }\n  }\n  return out;\n\
    }\nstatic int match(const V &a, const V &b, int l, int r) {\n  int best = -1;\n\
    \  auto rec = [&](auto &&self, int i, int mx, int count) -> void {\n    if (i\
    \ == r) {\n      best = std::max(best, count);\n      return;\n    }\n    int\
    \ m = *std::max_element(a.begin() + l, a.begin() + i + 1);\n    for (int x = -2;\
    \ x <= 2; ++x) {\n      if (std::max(mx, x) == m) {\n        self(self, i + 1,\
    \ m, count + (x == b.at(i)));\n      }\n    }\n  };\n  rec(rec, l, INT_MIN, 0);\n\
    \  return best;\n}\nint main() {\n  std::mt19937 rng(121910);\n  long long checks\
    \ = 0;\n  for (int t = 0; t < 820; ++t) {\n    int n = rng() % 9;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = rng() % 4;\n    }\n    auto v = all_intervals_singleton_repairs(a);\n\
    \    V f = a;\n    for (int x : v) {\n      f.at(x) = 10 + x;\n    }\n    assert(good(f));\n\
    \    int best = n;\n    for (int m = 0; m < (1 << n); ++m) {\n      V b = a;\n\
    \      int used = 0;\n      for (int i = 0; i < n; ++i) {\n        if (m >> i\
    \ & 1) {\n          b[i] = 10 + i;\n          ++used;\n        }\n      }\n  \
    \    if (used < best && good(b)) {\n        best = used;\n      }\n    }\n   \
    \ assert((int)v.size() == best);\n    ++checks;\n  }\n  for (int t = 0; t < 530;\
    \ ++t) {\n    int n = rng() % 7;\n    V a(n);\n    for (auto &x : a) {\n     \
    \ x = rng() % 4;\n    }\n    auto q = charged_neighbor_painting(a);\n    assert((int)q.seeds.size()\
    \ == paint_brute(a));\n    V covered(n);\n    for (int x : q.seeds) {\n      assert(!covered.at(x)++);\n\
    \    }\n    for (auto [s, d] : q.spread) {\n      assert((s + 1 == d || d + 1\
    \ == s) && covered.at(s) && !covered.at(d) && a.at(s) > 0);\n      --a[s];\n \
    \     covered[d] = 1;\n    }\n    assert(std::all_of(covered.begin(), covered.end(),\
    \ [](int x) { return x == 1; }));\n    ++checks;\n  }\n  for (int n = 0; n < 42;\
    \ ++n) {\n    for (int d = 1; d <= n + 2; ++d) {\n      V a(n);\n      std::iota(a.begin(),\
    \ a.end(), 0);\n      for (int rounds = 0; rounds <= 8; ++rounds) {\n        for\
    \ (int k = 0; k <= n; ++k) {\n          auto got = periodic_rank_erasure_survivor(n,\
    \ d, rounds, k);\n          if (k < (int)a.size()) {\n            assert(got ==\
    \ static_cast<U>(a[k]));\n          } else {\n            assert(!got);\n    \
    \      }\n          ++checks;\n        }\n        V b;\n        for (int i = 0;\
    \ i < (int)a.size(); ++i) {\n          if ((i + 1) % d) {\n            b.push_back(a[i]);\n\
    \          }\n        }\n        a = b;\n      }\n    }\n  }\n  for (int t = 0;\
    \ t < 500; ++t) {\n    int n = rng() % 9;\n    V a(n);\n    for (int &x : a) {\n\
    \      x = (int)(rng() % 17) - 8;\n    }\n    FlattenedSubarraySumRows z(a);\n\
    \    std::vector<L> p{0};\n    for (int l = 0; l < n; ++l) {\n      L sum = 0;\n\
    \      for (int r = l; r < n; ++r) {\n        sum += a[r];\n        p.push_back(p.back()\
    \ + sum);\n      }\n    }\n    assert(z.size() == (L)p.size() - 1);\n    for (int\
    \ l = 0; l < (int)p.size(); ++l) {\n      for (int r = l; r < (int)p.size(); ++r)\
    \ {\n        assert(z.sum(l, r) == p[r] - p[l]);\n        ++checks;\n      }\n\
    \    }\n    for (int &x : a) {\n      x = rng() % 2 ? 1 : -1;\n    }\n    if (n)\
    \ {\n      a[rng() % n] = (int)(rng() % 21) - 10;\n    }\n    assert(expand(a)\
    \ == sums(a));\n    ++checks;\n    for (int &x : a) {\n      x = 1 + rng() % 7;\n\
    \    }\n    DecliningTrackRewardIndex idx(a);\n    for (int l = 0; l < n; ++l)\
    \ {\n      for (int u = -3; u <= 20; ++u) {\n        int where = -1;\n       \
    \ L score = LLONG_MIN, s = 0, d = 0, g = 0;\n        for (int r = l; r < n; ++r)\
    \ {\n          for (int j = 0; j < a[r]; ++j) {\n            g += u - s++;\n \
    \         }\n          if (g > score) {\n            score = g;\n            where\
    \ = r;\n            d = s;\n          }\n        }\n        const auto q = idx.finish(l,\
    \ u);\n        assert(q.first == where && q.second == d);\n        ++checks;\n\
    \      }\n    }\n    if (n <= 5) {\n      V b(n);\n      for (int i = 0; i < n;\
    \ ++i) {\n        a[i] = (int)(rng() % 5) - 2;\n        b[i] = (int)(rng() % 5)\
    \ - 2;\n      }\n      int total = 0;\n      for (int l = 0; l < n; ++l) {\n \
    \       for (int r = l + 1; r <= n; ++r) {\n          total += match(a, b, l,\
    \ r);\n        }\n      }\n      auto got = prefix_maximum_agreement_total(a,\
    \ b);\n      assert(got.total == total &&\n             std::accumulate(got.contribution.begin(),\
    \ got.contribution.end(), L(0)) == total);\n      ++checks;\n    }\n  }\n  assert(periodic_rank_erasure_survivor(UINT64_MAX,\
    \ UINT64_MAX, UINT64_MAX, UINT64_MAX - 2) ==\n         UINT64_MAX - 2);\n  assert(!periodic_rank_erasure_survivor(UINT64_MAX,\
    \ 2, UINT64_MAX, 1));\n  bool over = false;\n  try {\n    FlattenedSubarraySumRows\
    \ bad(V(10000, INT_MAX));\n  } catch (const std::overflow_error &) {\n    over\
    \ = true;\n  }\n  assert(over);\n  // Official CF1969E, CF1849D, CF2169D2 and\
    \ CF2137F fixtures; adapters use zero-based positions.\n  for (const auto &[v,\
    \ k] : std::vector<std::pair<V, int>>{\n           {{2, 1, 2}, 0}, {{4, 4, 4,\
    \ 4}, 2}, {{3, 1, 2, 1, 2}, 1}, {{1, 3, 2, 1, 2}, 0}}) {\n    assert((int)all_intervals_singleton_repairs(v).size()\
    \ == k);\n    ++checks;\n  }\n  for (const auto &[v, k] : std::vector<std::pair<V,\
    \ int>>{\n           {{0, 2, 0}, 1}, {{0, 0, 1, 1}, 2}, {{0, 1, 0, 0, 1, 0, 2},\
    \ 4}}) {\n    assert((int)charged_neighbor_painting(v).seeds.size() == k);\n \
    \   ++checks;\n  }\n  for (auto [r, d, k, v] :\n       std::vector<std::array<U,\
    \ 4>>{{2, 3, 5, 10},\n                                     {2, 5, 1, 1},\n   \
    \                                  {20, 2, 1000000000000, 0},\n              \
    \                       {175, 10, 28, 2339030304},\n                         \
    \            {1000000000, 998244353, 1999999999, 4672518823},\n              \
    \                       {1, 1, 1, 0}}) {\n    auto z = periodic_rank_erasure_survivor(1000000000000,\
    \ d, r, k - 1);\n    assert(z ? *z + 1 == v : v == 0);\n    ++checks;\n  }\n \
    \ std::vector<V> as{{5, 3, 1}, {1, 2, 3, 4, 5},    {7, 1, 12, 10, 5, 8},\n   \
    \                 {1},       {5, 1, 2, 6, 3, 4}, {2, 2}};\n  std::vector<V> bs{{4,\
    \ 2, 1}, {1, 2, 3, 4, 5},    {9, 2, 4, 3, 6, 5},\n                    {2},   \
    \    {3, 1, 6, 5, 2, 4}, {1, 1}};\n  V ans{5, 35, 26, 0, 24, 1};\n  for (int j\
    \ = 0; j < 6; ++j) {\n    assert(prefix_maximum_agreement_total(as[j], bs[j]).total\
    \ == ans[j]);\n    ++checks;\n  }\n  std::cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AllIntervalsSingletonRepairs.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/ChargedNeighborPainting.hpp
  - daily/algorithm/PeriodicRankErasureSurvivor.hpp
  - daily/algorithm/FlattenedSubarraySumRows.hpp
  - daily/algorithm/UnitStepSubarraySumBands.hpp
  - daily/algorithm/DecliningTrackRewardIndex.hpp
  - daily/algorithm/PrefixMaximumAgreementTotal.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_19.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_19.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_19.cpp
- /library/tests/sequence_transforms/range2_19.cpp.html
title: tests/sequence_transforms/range2_19.cpp
---
