---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AntennaRadiusCover.hpp
    title: "\u534A\u5F84\u3092\u5897\u3084\u3057\u3066\u6574\u6570\u70B9\u5217\u3092\
      \u8986\u3046\u6700\u5C0F\u8CBB\u7528\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CoverageDepthPruning.hpp
    title: "\u88AB\u8986\u91CD\u8907\u6570\u3092\u4E0A\u9650\u306B\u53CE\u3081\u308B\
      \u6700\u5C11\u533A\u9593\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
    title: "\u540C\u3058\u7D44\u306E\u4E8C\u533A\u9593\u306F\u4EA4\u5DEE\u3057\u7570\
      \u306A\u308B\u7D44\u306F\u4EA4\u5DEE\u3057\u306A\u3044\u6700\u5927\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoConsecutiveSkipStatistics.hpp
    title: "\u4EFB\u610F\u306E\u96A3\u63A5\u5BFE\u304B\u3089\u4E00\u65B9\u4EE5\u4E0A\
      \u3092\u9078\u3076\u90E8\u5206\u5217\u306E\u6700\u5927\u5E73\u5747\u30FB\u4E2D\
      \u592E\u5024"
  - icon: ':warning:'
    path: daily/algorithm/NoLossCyclicMovePlan.hpp
    title: "\u52DD\u3064\u304B\u3042\u3044\u3053\u3092\u4FDD\u3061\u540C\u3058\u624B\
      \u3092\u9023\u7D9A\u3055\u305B\u305A\u52DD\u6570\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SelectableIntervalSpread.hpp
    title: "\u6307\u5B9A\u533A\u9593\u3060\u3051\u3092\u4E00\u5EA6\u305A\u3064\u6E1B\
      \u3089\u3057\u3066\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u3092\
      \u5E83\u3052\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoEndReplacementSum.hpp
    title: "\u63A5\u982D\u8F9E\u3068\u63A5\u5C3E\u8F9E\u3092\u66F8\u304D\u63DB\u3048\
      \u3066\u5408\u8A08\u3092\u6700\u5C0F\u306B\u3059\u308B"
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
  bundledCode: "#line 2 \"daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<int, int>>\nisolated_intersecting_interval_pairs(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  int n = (int)a.size();\n  std::vector<std::tuple<int,\
    \ int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    auto [l, r] = a[i];\n\
    \    if (l > r) {\n      throw std::invalid_argument(\"reversed interval\");\n\
    \    }\n    ord.emplace_back(r, l, i);\n  }\n  std::sort(ord.begin(), ord.end());\n\
    \  std::vector<int> rights;\n  std::size_t cap = 1;\n  while (cap < a.size())\
    \ {\n    cap *= 2;\n  }\n  E none{std::numeric_limits<int>::min(), -1};\n  std::vector<E>\
    \ seg(2 * cap, none);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] =\
    \ ord[i];\n    (void)id;\n    rights.push_back(r);\n    seg[cap + i] = {l, i};\n\
    \  }\n  for (std::size_t p = cap; p-- > 1;) {\n    seg[p] = std::max(seg[2 * p],\
    \ seg[2 * p + 1]);\n  }\n  auto maxleft = [&](int lo, int hi) {\n    E best =\
    \ none;\n    for (std::size_t l = cap + lo, r = cap + hi; l < r; l /= 2, r /=\
    \ 2) {\n      if (l & 1) {\n        best = std::max(best, seg[l++]);\n      }\n\
    \      if (r & 1) {\n        best = std::max(best, seg[--r]);\n      }\n    }\n\
    \    return best;\n  };\n  std::vector<int> d(n + 1), from(n + 1), mate(n + 1,\
    \ -1);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] = ord[i];\n    (void)r;\n\
    \    (void)id;\n    int first = (int)(std::lower_bound(rights.begin(), rights.end(),\
    \ l) - rights.begin());\n    d[i + 1] = d[i];\n    from[i + 1] = i;\n    if (first\
    \ < i) {\n      auto [lx, j] = maxleft(first, i);\n      int k =\n          (int)(std::lower_bound(rights.begin(),\
    \ rights.end(), std::min(l, lx)) - rights.begin());\n      if (d[k] + 1 > d[i\
    \ + 1]) {\n        d[i + 1] = d[k] + 1;\n        from[i + 1] = k;\n        mate[i\
    \ + 1] = j;\n      }\n    }\n  }\n  std::vector<E> pairs;\n  for (int i = n; i;\
    \ i = from[i]) {\n    if (mate[i] >= 0) {\n      pairs.emplace_back(std::get<2>(ord[mate[i]]),\
    \ std::get<2>(ord[i - 1]));\n    }\n  }\n  std::reverse(pairs.begin(), pairs.end());\n\
    \  return pairs;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CoverageDepthPruning.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverageDepthPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoverageDepthPruning.hpp.html\n\
    #line 6 \"daily/algorithm/CoverageDepthPruning.hpp\"\n#include <iterator>\n#line\
    \ 8 \"daily/algorithm/CoverageDepthPruning.hpp\"\n#include <set>\n#line 13 \"\
    daily/algorithm/CoverageDepthPruning.hpp\"\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ coverage_depth_pruning(const std::vector<std::pair<int, int>> &a, int k) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n\
    \    throw std::invalid_argument(\"negative capacity\");\n  }\n  using E = std::pair<int,\
    \ int>;\n  std::vector<std::tuple<int, int, int>> ord;\n  for (int i = 0; i <\
    \ (int)a.size(); ++i) {\n    auto [l, r] = a[i];\n    if (l > r) {\n      throw\
    \ std::invalid_argument(\"reversed interval\");\n    }\n    ord.emplace_back(l,\
    \ r, i);\n  }\n  std::sort(ord.begin(), ord.end());\n  std::set<E> active;\n \
    \ std::vector<int> removed;\n  for (auto [l, r, i] : ord) {\n    while (!active.empty()\
    \ && active.begin()->first < l) {\n      active.erase(active.begin());\n    }\n\
    \    active.emplace(r, i);\n    if ((int)active.size() > k) {\n      auto last\
    \ = std::prev(active.end());\n      removed.push_back(last->second);\n      active.erase(last);\n\
    \    }\n  }\n  std::sort(removed.begin(), removed.end());\n  return removed;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SelectableIntervalSpread.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectableIntervalSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SelectableIntervalSpread.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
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
    }\n\n} // namespace eez::daily\n#line 7 \"daily/algorithm/SelectableIntervalSpread.hpp\"\
    \n#include <cstdint>\n#line 12 \"daily/algorithm/SelectableIntervalSpread.hpp\"\
    \n\nnamespace eez::daily {\nstruct IntervalSpreadPlan {\n  std::int64_t spread;\n\
    \  int low, high;\n  std::vector<int> selected;\n};\ninline IntervalSpreadPlan\n\
    selectable_interval_spread(const std::vector<int> &a,\n                      \
    \     const std::vector<std::pair<int, int>> &intervals) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  using E = std::pair<L, int>;\n  if (intervals.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many intervals\");\n  }\n  int n\
    \ = (int)a.size();\n  std::vector<std::vector<int>> start(n + 1), end(n + 1);\n\
    \  for (int j = 0; j < (int)intervals.size(); ++j) {\n    auto [l, r] = intervals[j];\n\
    \    if (l < 0 || l >= r || r > n) {\n      throw std::invalid_argument(\"invalid\
    \ interval\");\n    }\n    start[l].push_back(j);\n    end[r].push_back(j);\n\
    \  }\n  if (!n) {\n    return {0, -1, -1, {}};\n  }\n  E no{std::numeric_limits<L>::min(),\
    \ -1};\n  std::vector<E> leaves(n);\n  for (int i = 0; i < n; ++i) {\n    leaves[i]\
    \ = {a[i], i};\n  }\n  auto op = [](E x, E y) { return std::max(x, y); };\n  auto\
    \ map = [](int f, E x) {\n    if (x.second != -1) {\n      x.first += f;\n   \
    \ }\n    return x;\n  };\n  auto plus = [](int x, int y) { return x + y; };\n\
    \  auto tree = make_lazy_segment_tree<int>(std::move(leaves), no, op, map, plus);\n\
    \  IntervalSpreadPlan best{-1, -1, -1, {}};\n  int active = 0;\n  for (int i =\
    \ 0; i < n; ++i) {\n    for (int x : end[i]) {\n      auto [l, r] = intervals[x];\n\
    \      tree.apply(l, r, 1);\n      --active;\n    }\n    for (int x : start[i])\
    \ {\n      auto [l, r] = intervals[x];\n      tree.apply(l, r, -1);\n      ++active;\n\
    \    }\n    auto [hi, j] = tree.all_fold();\n    L v = hi - (L(a[i]) - active);\n\
    \    if (v > best.spread) {\n      best = {v, i, j, {}};\n    }\n  }\n  for (int\
    \ j = 0; j < (int)intervals.size(); ++j) {\n    auto [l, r] = intervals[j];\n\
    \    if (l <= best.low && best.low < r) {\n      best.selected.push_back(j);\n\
    \    }\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AntennaRadiusCover.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AntennaRadiusCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AntennaRadiusCover.hpp.html\n\
    #line 12 \"daily/algorithm/AntennaRadiusCover.hpp\"\n\nnamespace eez::daily {\n\
    struct AntennaCoverPlan {\n  int cost;\n  std::vector<int> radius;\n};\ninline\
    \ std::optional<AntennaCoverPlan>\nantenna_radius_cover(int m, const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (m <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (m >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  std::vector<int> rad;\n  for (auto [x, s] : a) {\n    if\
    \ (x < 0 || x >= m || s < 0) {\n      throw std::invalid_argument(\"invalid antenna\"\
    );\n    }\n    rad.push_back(s);\n  }\n  if (!m) {\n    return AntennaCoverPlan{0,\
    \ {}};\n  }\n  if (a.empty()) {\n    return std::nullopt;\n  }\n  constexpr int\
    \ inf = std::numeric_limits<int>::max();\n  std::vector<int> d(m + 1, inf), prev(m\
    \ + 1), which(m + 1), size(m + 1);\n  d[0] = 0;\n  for (int i = 0; i < m; ++i)\
    \ {\n    if (d[i] == inf) {\n      continue;\n    }\n    auto put = [&](int end,\
    \ int cost, int id, int z) {\n      if (cost < d[end]) {\n        d[end] = cost;\n\
    \        prev[end] = i;\n        which[end] = id;\n        size[end] = z;\n  \
    \    }\n    };\n    if (i) {\n      put(i + 1, d[i] + 1, -1, 0);\n    }\n    for\
    \ (int j = 0; j < (int)a.size(); ++j) {\n      auto [x, r] = a[j];\n      int\
    \ z = std::max(r, x > i ? x - i : i - x),\n          end = (int)std::min<std::int64_t>(m,\
    \ std::int64_t(x) + z + 1);\n      put(end, d[i] + (z - r), j, z);\n    }\n  }\n\
    \  std::vector<int> path;\n  for (int x = m; x; x = prev[x]) {\n    path.push_back(x);\n\
    \  }\n  int last = -1;\n  for (auto it = path.rbegin(); it != path.rend(); ++it)\
    \ {\n    int end = *it;\n    if (which[end] >= 0) {\n      last = which[end];\n\
    \      rad[last] = std::max(rad[last], size[end]);\n    } else {\n      rad[last]\
    \ = std::max(rad[last], end - 1 - a[last].first);\n    }\n  }\n  return AntennaCoverPlan{d[m],\
    \ rad};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NoConsecutiveSkipStatistics.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoConsecutiveSkipStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoConsecutiveSkipStatistics.hpp.html\n\
    #line 11 \"daily/algorithm/NoConsecutiveSkipStatistics.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NoSkipStatistics {\n  long double average;\n  int median;\n  std::vector<int>\
    \ average_indices, median_indices;\n};\ninline NoSkipStatistics no_consecutive_skip_statistics(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty sequence\");\n  }\n  int n = (int)a.size();\n\
    \  auto best = [&](auto weight, bool restore) {\n    using T = long double;\n\
    \    T take = 0, skip = -std::numeric_limits<T>::infinity();\n    std::vector<bool>\
    \ came;\n    if (restore) {\n      came.resize(n);\n    }\n    for (int i = 0;\
    \ i < n; ++i) {\n      bool from = take >= skip;\n      T next = (from ? take\
    \ : skip) + weight(a[i]);\n      if (restore) {\n        came[i] = from;\n   \
    \   }\n      skip = take;\n      take = next;\n    }\n    bool yes = n == 1 ||\
    \ take >= skip;\n    T value = yes ? take : skip;\n    std::vector<int> pick;\n\
    \    if (restore) {\n      for (int i = n; i-- > 0;) {\n        if (yes) {\n \
    \         pick.push_back(i);\n          yes = came[i];\n        } else {\n   \
    \       yes = true;\n        }\n      }\n      std::reverse(pick.begin(), pick.end());\n\
    \    }\n    return std::pair(value, std::move(pick));\n  };\n  auto [lo, hi] =\
    \ std::minmax_element(a.begin(), a.end());\n  long double lower = *lo, upper =\
    \ *hi;\n  for (int iter = 0; iter < 70; ++iter) {\n    long double m = (lower\
    \ + upper) / 2;\n    if (best([&](int x) { return x - m; }, false).first >= 0)\
    \ {\n      lower = m;\n    } else {\n      upper = m;\n    }\n  }\n  auto ap =\
    \ best([&](int x) { return x - lower; }, true).second;\n  std::int64_t sum = 0;\n\
    \  for (int i : ap) {\n    sum += a[i];\n  }\n  auto values = a;\n  std::sort(values.begin(),\
    \ values.end());\n  int l = 0, r = n;\n  while (r - l > 1) {\n    int m = l +\
    \ (r - l) / 2;\n    if (best([&](int x) { return x >= values[m] ? 1 : -1; }, false).first\
    \ > 0) {\n      l = m;\n    } else {\n      r = m;\n    }\n  }\n  int med = values[l];\n\
    \  auto mp = best([&](int x) { return x >= med ? 1 : -1; }, true).second;\n  return\
    \ {static_cast<long double>(sum) / ap.size(), med, std::move(ap), std::move(mp)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NoLossCyclicMovePlan.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoLossCyclicMovePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoLossCyclicMovePlan.hpp.html\n\
    #line 5 \"daily/algorithm/NoLossCyclicMovePlan.hpp\"\n#include <array>\n#line\
    \ 10 \"daily/algorithm/NoLossCyclicMovePlan.hpp\"\n\nnamespace eez::daily {\n\
    struct CyclicDuelPlan {\n  int wins;\n  std::vector<int> moves;\n};\ninline CyclicDuelPlan\
    \ no_loss_cyclic_move_plan(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0 || x > 2) {\n      throw std::invalid_argument(\"invalid\
    \ hand\");\n    }\n  }\n  int n = (int)a.size();\n  std::vector<std::array<int,\
    \ 4>> choice(n);\n  std::array<int, 4> next{}, curr{};\n  for (int i = n; i--\
    \ > 0;) {\n    int tie = a[i], win = (tie + 1) % 3;\n    for (int p = 0; p < 4;\
    \ ++p) {\n      int s = p == win ? tie : (p == tie || next[win] + 1 >= next[tie]\
    \ ? win : tie);\n      choice[i][p] = s;\n      curr[p] = next[s] + (s == win);\n\
    \    }\n    next = curr;\n  }\n  std::vector<int> moves;\n  int last = 3;\n  for\
    \ (int i = 0; i < n; ++i) {\n    last = choice[i][last];\n    moves.push_back(last);\n\
    \  }\n  return {next[3], moves};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoEndReplacementSum.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndReplacementSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndReplacementSum.hpp.html\n\
    #line 8 \"daily/algorithm/TwoEndReplacementSum.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/TwoEndReplacementSum.hpp\"\n\nnamespace eez::daily {\n\
    struct EndReplacementPlan {\n  std::int64_t sum;\n  int prefix_length, suffix_begin;\n\
    };\nnamespace two_end_replacement_detail {\ntemplate <class Left, class Right>\n\
    inline EndReplacementPlan optimize(const std::vector<int> &a, Left left, Right\
    \ right) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  L base = std::accumulate(a.begin(),\
    \ a.end(), L(0)), suffix = 0;\n  for (int i = 0; i < n; ++i) {\n    suffix +=\
    \ L(right(i)) - a[i];\n  }\n  L pre = 0, best_pre = 0;\n  int anchor = 0;\n  EndReplacementPlan\
    \ ans{base + suffix, 0, 0};\n  for (int r = 1; r <= n; ++r) {\n    int i = r -\
    \ 1;\n    pre += L(left(i)) - a[i];\n    suffix -= L(right(i)) - a[i];\n    if\
    \ (pre < best_pre) {\n      best_pre = pre;\n      anchor = r;\n    }\n    L c\
    \ = base + best_pre + suffix;\n    if (c < ans.sum) {\n      ans = {c, anchor,\
    \ r};\n    }\n  }\n  return ans;\n}\n} // namespace two_end_replacement_detail\n\
    inline EndReplacementPlan two_end_replacement_sum(const std::vector<int> &a,\n\
    \                                                  const std::vector<int> &l,\n\
    \                                                  const std::vector<int> &r)\
    \ {\n  if (l.size() != a.size() || r.size() != a.size()) {\n    throw std::invalid_argument(\"\
    length mismatch\");\n  }\n  return two_end_replacement_detail::optimize(\n   \
    \   a, [&](int i) { return l[i]; }, [&](int i) { return r[i]; });\n}\ninline EndReplacementPlan\
    \ two_end_replacement_sum(const std::vector<int> &a, int l, int r) {\n  return\
    \ two_end_replacement_detail::optimize(a, [&](int) { return l; }, [&](int) { return\
    \ r; });\n}\n} // namespace eez::daily\n#line 9 \"tests/sequence_transforms/range2_16.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <cmath>\n#include <iostream>\n\
    #line 14 \"tests/sequence_transforms/range2_16.cpp\"\n#include <random>\n#line\
    \ 16 \"tests/sequence_transforms/range2_16.cpp\"\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing E = std::pair<int,\
    \ int>;\nstatic bool pairs_ok(const std::vector<E> &ranges, int mask) {\n  for\
    \ (int j = 0; j < (int)ranges.size(); ++j) {\n    if (mask >> j & 1) {\n     \
    \ int intersect = 0;\n      for (int i = 0; i < (int)ranges.size(); ++i) {\n \
    \       if (i != j && (mask >> i & 1) &&\n            std::max(ranges[j].first,\
    \ ranges[i].first) <=\n                std::min(ranges[j].second, ranges[i].second))\
    \ {\n          ++intersect;\n        }\n      }\n      if (intersect != 1) {\n\
    \        return false;\n      }\n    }\n  }\n  return true;\n}\nstatic int antennas(int\
    \ m, const std::vector<E> &a) {\n  if (!m) {\n    return 0;\n  }\n  if (a.empty())\
    \ {\n    return INT_MAX;\n  }\n  int best = m;\n  auto rec = [&](auto &&self,\
    \ int k, unsigned covered, int cost) -> void {\n    if (cost >= best) {\n    \
    \  return;\n    }\n    if (k == (int)a.size()) {\n      if (covered == ((1u <<\
    \ m) - 1)) {\n        best = cost;\n      }\n      return;\n    }\n    auto [x,\
    \ s] = a[k];\n    for (int z = s; z <= std::max(s, m); ++z) {\n      auto mask\
    \ = covered;\n      for (int j = 0; j < m; ++j) {\n        if (std::abs(j - x)\
    \ <= z) {\n          mask |= 1u << j;\n        }\n      }\n      self(self, k\
    \ + 1, mask, cost + z - s);\n    }\n  };\n  rec(rec, 0, 0, 0);\n  return best;\n\
    }\nstatic int janken(const V &a, int i = 0, int last = -1) {\n  if (i == (int)a.size())\
    \ {\n    return 0;\n  }\n  int best = INT_MIN;\n  for (int s = 0; s < 3; ++s)\
    \ {\n    if (s != last) {\n      if (s == a[i]) {\n        best = std::max(best,\
    \ janken(a, i + 1, s));\n      } else if (s == (a[i] + 1) % 3) {\n        best\
    \ = std::max(best, 1 + janken(a, i + 1, s));\n      }\n    }\n  }\n  return best;\n\
    }\nint main() {\n  std::mt19937 gen(167521);\n  int cnt = 0;\n  for (int rep =\
    \ 0; rep < 510; ++rep) {\n    int n = gen() % 9, m = gen() % 8;\n    std::vector<E>\
    \ seg(n);\n    for (auto &[l, r] : seg) {\n      l = int(gen() % 9) - 4;\n   \
    \   r = int(gen() % 9) - 4;\n      if (l > r) {\n        std::swap(l, r);\n  \
    \    }\n    }\n    int pairs = 0, k = gen() % 5, prune = n;\n    for (int mask\
    \ = 0; mask < (1 << n); ++mask) {\n      int used = std::popcount((unsigned)mask);\n\
    \      if (pairs_ok(seg, mask)) {\n        pairs = std::max(pairs, used / 2);\n\
    \      }\n      bool ok = true;\n      for (int t = -4; t <= 4; ++t) {\n     \
    \   int height = 0;\n        for (int i = 0; i < n; ++i) {\n          if ((mask\
    \ >> i & 1) && seg[i].first <= t && t <= seg[i].second) {\n            ++height;\n\
    \          }\n        }\n        ok &= height <= k;\n      }\n      if (ok) {\n\
    \        prune = std::min(prune, n - used);\n      }\n    }\n    auto got = isolated_intersecting_interval_pairs(seg);\n\
    \    int chosen = 0;\n    for (auto [i, j] : got) {\n      assert(i != j && !(chosen\
    \ >> i & 1) && !(chosen >> j & 1));\n      assert(std::max(seg[i].first, seg[j].first)\
    \ <= std::min(seg[i].second, seg[j].second));\n      chosen |= (1 << i) | (1 <<\
    \ j);\n    }\n    assert((int)got.size() == pairs && pairs_ok(seg, chosen));\n\
    \    ++cnt;\n    auto dropped = coverage_depth_pruning(seg, k);\n    assert((int)dropped.size()\
    \ == prune);\n    for (int t = -4; t <= 4; ++t) {\n      int d = 0;\n      for\
    \ (int i = 0; i < n; ++i) {\n        if (!std::binary_search(dropped.begin(),\
    \ dropped.end(), i) && seg[i].first <= t &&\n            t <= seg[i].second) {\n\
    \          ++d;\n        }\n      }\n      assert(d <= k);\n    }\n    ++cnt;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(gen() % 17) - 8;\n    }\n\
    \    std::vector<E> edits;\n    if (n) {\n      for (int i = 0; i < m; ++i) {\n\
    \        int l = gen() % n, r = l + 1 + gen() % (n - l);\n        edits.emplace_back(l,\
    \ r);\n      }\n    }\n    L widest = 0;\n    for (int mask = 0; mask < (1 <<\
    \ (int)edits.size()); ++mask) {\n      V v = a;\n      for (int i = 0; i < (int)edits.size();\
    \ ++i) {\n        if (mask >> i & 1) {\n          auto [l, r] = edits[i];\n  \
    \        for (int j = l; j < r; ++j) {\n            --v[j];\n          }\n   \
    \     }\n      }\n      if (n) {\n        widest = std::max(widest, L(*std::max_element(v.begin(),\
    \ v.end())) -\n                                      *std::min_element(v.begin(),\
    \ v.end()));\n      }\n    }\n    auto spread = selectable_interval_spread(a,\
    \ edits);\n    assert(spread.spread == widest);\n    if (n) {\n      V v = a;\n\
    \      for (int i : spread.selected) {\n        for (int j = edits[i].first; j\
    \ < edits[i].second; ++j) {\n          --v[j];\n        }\n      }\n      assert(v[spread.high]\
    \ - v[spread.low] == widest);\n    }\n    ++cnt;\n    std::vector<E> ants;\n \
    \   if (m) {\n      for (int i = 0; i < n % 5; ++i) {\n        ants.emplace_back(gen()\
    \ % m, gen() % 4);\n      }\n    }\n    auto cover = antenna_radius_cover(m, ants);\n\
    \    auto cost = antennas(m, ants);\n    assert(bool(cover) == (cost != INT_MAX));\n\
    \    if (cover) {\n      int increase = 0;\n      for (int i = 0; i < (int)ants.size();\
    \ ++i) {\n        assert(cover->radius[i] >= ants[i].second);\n        increase\
    \ += cover->radius[i] - ants[i].second;\n      }\n      assert(cover->cost ==\
    \ cost && increase == cost);\n      for (int j = 0; j < m; ++j) {\n        bool\
    \ seen = false;\n        for (int i = 0; i < (int)ants.size(); ++i) {\n      \
    \    seen |= std::abs(j - ants[i].first) <= cover->radius[i];\n        }\n   \
    \     assert(seen);\n      }\n    }\n    ++cnt;\n    if (n) {\n      int med =\
    \ INT_MIN;\n      long double avg = -1e20L;\n      for (int mask = 1; mask < (1\
    \ << n); ++mask) {\n        bool ok = true;\n        for (int i = 1; i < n; ++i)\
    \ {\n          if (!(mask >> (i - 1) & 3)) {\n            ok = false;\n      \
    \    }\n        }\n        if (!ok) {\n          continue;\n        }\n      \
    \  V v;\n        for (int i = 0; i < n; ++i) {\n          if (mask >> i & 1) {\n\
    \            v.push_back(a[i]);\n          }\n        }\n        std::sort(v.begin(),\
    \ v.end());\n        med = std::max(med, v[(v.size() - 1) / 2]);\n        avg\
    \ = std::max(avg, static_cast<long double>(std::accumulate(v.begin(), v.end(),\
    \ L(0))) /\n                                v.size());\n      }\n      auto stats\
    \ = no_consecutive_skip_statistics(a);\n      assert(med == stats.median && std::abs(avg\
    \ - stats.average) < 1e-10L);\n      auto replay = [&](const V &ids) {\n     \
    \   assert(!ids.empty() && std::is_sorted(ids.begin(), ids.end()));\n        V\
    \ v;\n        int prior = -1;\n        for (int i : ids) {\n          assert(i\
    \ > prior && i <= prior + 2);\n          prior = i;\n          v.push_back(a[i]);\n\
    \        }\n        assert(prior >= n - 2);\n        return v;\n      };\n   \
    \   auto v = replay(stats.median_indices);\n      std::sort(v.begin(), v.end());\n\
    \      assert(v[(v.size() - 1) / 2] == med);\n      auto w = replay(stats.average_indices);\n\
    \      assert(std::abs((long double)std::accumulate(w.begin(), w.end(), L(0))\
    \ / w.size() - avg) <\n             1e-10L);\n      ++cnt;\n    }\n    V opp(n);\n\
    \    for (int &x : opp) {\n      x = gen() % 3;\n    }\n    auto game = no_loss_cyclic_move_plan(opp);\n\
    \    assert(game.wins == janken(opp));\n    int wins = 0, last = -1;\n    for\
    \ (int i = 0; i < n; ++i) {\n      int s = game.moves[i];\n      assert(s != last\
    \ && (s == opp[i] || s == (opp[i] + 1) % 3));\n      wins += s != opp[i];\n  \
    \    last = s;\n    }\n    assert(wins == game.wins);\n    ++cnt;\n    V left(n),\
    \ right(n);\n    for (int &x : left) {\n      x = int(gen() % 19) - 9;\n    }\n\
    \    for (int &x : right) {\n      x = int(gen() % 19) - 9;\n    }\n    for (int\
    \ variant = 0; variant < 2; ++variant) {\n      int v = int(gen() % 15) - 7, w\
    \ = int(gen() % 15) - 7;\n      if (variant) {\n        left.assign(n, v);\n \
    \       right.assign(n, w);\n      }\n      L best = LLONG_MAX;\n      for (int\
    \ f = 0; f <= n; ++f) {\n        for (int to = 0; to <= n; ++to) {\n         \
    \ V z = a;\n          for (int i = 0; i < f; ++i) {\n            z[i] = left[i];\n\
    \          }\n          for (int i = to; i < n; ++i) {\n            z[i] = right[i];\n\
    \          }\n          best = std::min(best, std::accumulate(z.begin(), z.end(),\
    \ L(0)));\n        }\n      }\n      auto ans =\n          variant ? two_end_replacement_sum(a,\
    \ v, w) : two_end_replacement_sum(a, left, right);\n      assert(ans.sum == best\
    \ && ans.prefix_length <= ans.suffix_begin);\n      L total = 0;\n      for (int\
    \ i = 0; i < n; ++i) {\n        total += i < ans.prefix_length ? left[i] : i >=\
    \ ans.suffix_begin ? right[i] : a[i];\n      }\n      assert(total == best);\n\
    \      ++cnt;\n    }\n  }\n  assert((antenna_radius_cover(5, {{1, 0}, {4, INT_MAX}})->cost\
    \ == 0));\n  assert(isolated_intersecting_interval_pairs({{INT_MIN, INT_MIN},\
    \ {INT_MIN, INT_MIN}}).size() ==\n         1);\n  assert(selectable_interval_spread({INT_MIN,\
    \ INT_MAX}, {{0, 1}}).spread == 4294967296LL);\n  cnt += 3;\n  /* ABC236E sample\
    \ 1 */ {\n    auto w = no_consecutive_skip_statistics({2, 1, 2, 1, 1, 10});\n\
    \    assert(w.median == 2 && std::abs(w.average - (4L)) < 1e-4L);\n  }\n  ++cnt;\n\
    \  /* ABC236E sample 2 */ {\n    auto w = no_consecutive_skip_statistics({3, 1,\
    \ 4, 1, 5, 9, 2});\n    assert(w.median == 4 && std::abs(w.average - (5.250000000L))\
    \ < 1e-4L);\n  }\n  ++cnt;\n  /* ABC365D sample 1 */ assert(no_loss_cyclic_move_plan({1,\
    \ 0, 2, 2, 0, 2}).wins == 5);\n  ++cnt;\n  /* ABC365D sample 2 */ assert(no_loss_cyclic_move_plan({2,\
    \ 2, 2, 2, 2, 2, 2, 2, 2, 2}).wins == 5);\n  ++cnt;\n  /* ABC365D sample 3 */\
    \ assert(no_loss_cyclic_move_plan({2, 1, 0, 1, 2, 0, 0, 0, 0, 0, 1, 1,\n     \
    \                                                     0, 1, 0, 1, 2, 2, 0, 2,\
    \ 1, 0, 2, 2})\n                                    .wins == 18);\n  ++cnt;\n\
    \  /* ABC263D sample 1 */ assert(two_end_replacement_sum({5, 5, 0, 6, 3}, 4, 3).sum\
    \ == 14);\n  ++cnt;\n  /* ABC263D sample 2 */ assert(two_end_replacement_sum({1,\
    \ 2, 3, 4}, 10, 10).sum == 10);\n  ++cnt;\n  /* ABC263D sample 3 */ assert(\n\
    \      two_end_replacement_sum({9, -6, 10, -1, 2, 10, -1, 7, -15, 5}, -5, -3).sum\
    \ == -58);\n  ++cnt;\n  std::cout << cnt << \" range edit 16 oracle comparisons\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\"\n#include\
    \ \"daily/algorithm/CoverageDepthPruning.hpp\"\n#include \"daily/algorithm/SelectableIntervalSpread.hpp\"\
    \n#include \"daily/algorithm/AntennaRadiusCover.hpp\"\n#include \"daily/algorithm/NoConsecutiveSkipStatistics.hpp\"\
    \n#include \"daily/algorithm/NoLossCyclicMovePlan.hpp\"\n#include \"daily/algorithm/TwoEndReplacementSum.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <cmath>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\nusing E =\
    \ std::pair<int, int>;\nstatic bool pairs_ok(const std::vector<E> &ranges, int\
    \ mask) {\n  for (int j = 0; j < (int)ranges.size(); ++j) {\n    if (mask >> j\
    \ & 1) {\n      int intersect = 0;\n      for (int i = 0; i < (int)ranges.size();\
    \ ++i) {\n        if (i != j && (mask >> i & 1) &&\n            std::max(ranges[j].first,\
    \ ranges[i].first) <=\n                std::min(ranges[j].second, ranges[i].second))\
    \ {\n          ++intersect;\n        }\n      }\n      if (intersect != 1) {\n\
    \        return false;\n      }\n    }\n  }\n  return true;\n}\nstatic int antennas(int\
    \ m, const std::vector<E> &a) {\n  if (!m) {\n    return 0;\n  }\n  if (a.empty())\
    \ {\n    return INT_MAX;\n  }\n  int best = m;\n  auto rec = [&](auto &&self,\
    \ int k, unsigned covered, int cost) -> void {\n    if (cost >= best) {\n    \
    \  return;\n    }\n    if (k == (int)a.size()) {\n      if (covered == ((1u <<\
    \ m) - 1)) {\n        best = cost;\n      }\n      return;\n    }\n    auto [x,\
    \ s] = a[k];\n    for (int z = s; z <= std::max(s, m); ++z) {\n      auto mask\
    \ = covered;\n      for (int j = 0; j < m; ++j) {\n        if (std::abs(j - x)\
    \ <= z) {\n          mask |= 1u << j;\n        }\n      }\n      self(self, k\
    \ + 1, mask, cost + z - s);\n    }\n  };\n  rec(rec, 0, 0, 0);\n  return best;\n\
    }\nstatic int janken(const V &a, int i = 0, int last = -1) {\n  if (i == (int)a.size())\
    \ {\n    return 0;\n  }\n  int best = INT_MIN;\n  for (int s = 0; s < 3; ++s)\
    \ {\n    if (s != last) {\n      if (s == a[i]) {\n        best = std::max(best,\
    \ janken(a, i + 1, s));\n      } else if (s == (a[i] + 1) % 3) {\n        best\
    \ = std::max(best, 1 + janken(a, i + 1, s));\n      }\n    }\n  }\n  return best;\n\
    }\nint main() {\n  std::mt19937 gen(167521);\n  int cnt = 0;\n  for (int rep =\
    \ 0; rep < 510; ++rep) {\n    int n = gen() % 9, m = gen() % 8;\n    std::vector<E>\
    \ seg(n);\n    for (auto &[l, r] : seg) {\n      l = int(gen() % 9) - 4;\n   \
    \   r = int(gen() % 9) - 4;\n      if (l > r) {\n        std::swap(l, r);\n  \
    \    }\n    }\n    int pairs = 0, k = gen() % 5, prune = n;\n    for (int mask\
    \ = 0; mask < (1 << n); ++mask) {\n      int used = std::popcount((unsigned)mask);\n\
    \      if (pairs_ok(seg, mask)) {\n        pairs = std::max(pairs, used / 2);\n\
    \      }\n      bool ok = true;\n      for (int t = -4; t <= 4; ++t) {\n     \
    \   int height = 0;\n        for (int i = 0; i < n; ++i) {\n          if ((mask\
    \ >> i & 1) && seg[i].first <= t && t <= seg[i].second) {\n            ++height;\n\
    \          }\n        }\n        ok &= height <= k;\n      }\n      if (ok) {\n\
    \        prune = std::min(prune, n - used);\n      }\n    }\n    auto got = isolated_intersecting_interval_pairs(seg);\n\
    \    int chosen = 0;\n    for (auto [i, j] : got) {\n      assert(i != j && !(chosen\
    \ >> i & 1) && !(chosen >> j & 1));\n      assert(std::max(seg[i].first, seg[j].first)\
    \ <= std::min(seg[i].second, seg[j].second));\n      chosen |= (1 << i) | (1 <<\
    \ j);\n    }\n    assert((int)got.size() == pairs && pairs_ok(seg, chosen));\n\
    \    ++cnt;\n    auto dropped = coverage_depth_pruning(seg, k);\n    assert((int)dropped.size()\
    \ == prune);\n    for (int t = -4; t <= 4; ++t) {\n      int d = 0;\n      for\
    \ (int i = 0; i < n; ++i) {\n        if (!std::binary_search(dropped.begin(),\
    \ dropped.end(), i) && seg[i].first <= t &&\n            t <= seg[i].second) {\n\
    \          ++d;\n        }\n      }\n      assert(d <= k);\n    }\n    ++cnt;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(gen() % 17) - 8;\n    }\n\
    \    std::vector<E> edits;\n    if (n) {\n      for (int i = 0; i < m; ++i) {\n\
    \        int l = gen() % n, r = l + 1 + gen() % (n - l);\n        edits.emplace_back(l,\
    \ r);\n      }\n    }\n    L widest = 0;\n    for (int mask = 0; mask < (1 <<\
    \ (int)edits.size()); ++mask) {\n      V v = a;\n      for (int i = 0; i < (int)edits.size();\
    \ ++i) {\n        if (mask >> i & 1) {\n          auto [l, r] = edits[i];\n  \
    \        for (int j = l; j < r; ++j) {\n            --v[j];\n          }\n   \
    \     }\n      }\n      if (n) {\n        widest = std::max(widest, L(*std::max_element(v.begin(),\
    \ v.end())) -\n                                      *std::min_element(v.begin(),\
    \ v.end()));\n      }\n    }\n    auto spread = selectable_interval_spread(a,\
    \ edits);\n    assert(spread.spread == widest);\n    if (n) {\n      V v = a;\n\
    \      for (int i : spread.selected) {\n        for (int j = edits[i].first; j\
    \ < edits[i].second; ++j) {\n          --v[j];\n        }\n      }\n      assert(v[spread.high]\
    \ - v[spread.low] == widest);\n    }\n    ++cnt;\n    std::vector<E> ants;\n \
    \   if (m) {\n      for (int i = 0; i < n % 5; ++i) {\n        ants.emplace_back(gen()\
    \ % m, gen() % 4);\n      }\n    }\n    auto cover = antenna_radius_cover(m, ants);\n\
    \    auto cost = antennas(m, ants);\n    assert(bool(cover) == (cost != INT_MAX));\n\
    \    if (cover) {\n      int increase = 0;\n      for (int i = 0; i < (int)ants.size();\
    \ ++i) {\n        assert(cover->radius[i] >= ants[i].second);\n        increase\
    \ += cover->radius[i] - ants[i].second;\n      }\n      assert(cover->cost ==\
    \ cost && increase == cost);\n      for (int j = 0; j < m; ++j) {\n        bool\
    \ seen = false;\n        for (int i = 0; i < (int)ants.size(); ++i) {\n      \
    \    seen |= std::abs(j - ants[i].first) <= cover->radius[i];\n        }\n   \
    \     assert(seen);\n      }\n    }\n    ++cnt;\n    if (n) {\n      int med =\
    \ INT_MIN;\n      long double avg = -1e20L;\n      for (int mask = 1; mask < (1\
    \ << n); ++mask) {\n        bool ok = true;\n        for (int i = 1; i < n; ++i)\
    \ {\n          if (!(mask >> (i - 1) & 3)) {\n            ok = false;\n      \
    \    }\n        }\n        if (!ok) {\n          continue;\n        }\n      \
    \  V v;\n        for (int i = 0; i < n; ++i) {\n          if (mask >> i & 1) {\n\
    \            v.push_back(a[i]);\n          }\n        }\n        std::sort(v.begin(),\
    \ v.end());\n        med = std::max(med, v[(v.size() - 1) / 2]);\n        avg\
    \ = std::max(avg, static_cast<long double>(std::accumulate(v.begin(), v.end(),\
    \ L(0))) /\n                                v.size());\n      }\n      auto stats\
    \ = no_consecutive_skip_statistics(a);\n      assert(med == stats.median && std::abs(avg\
    \ - stats.average) < 1e-10L);\n      auto replay = [&](const V &ids) {\n     \
    \   assert(!ids.empty() && std::is_sorted(ids.begin(), ids.end()));\n        V\
    \ v;\n        int prior = -1;\n        for (int i : ids) {\n          assert(i\
    \ > prior && i <= prior + 2);\n          prior = i;\n          v.push_back(a[i]);\n\
    \        }\n        assert(prior >= n - 2);\n        return v;\n      };\n   \
    \   auto v = replay(stats.median_indices);\n      std::sort(v.begin(), v.end());\n\
    \      assert(v[(v.size() - 1) / 2] == med);\n      auto w = replay(stats.average_indices);\n\
    \      assert(std::abs((long double)std::accumulate(w.begin(), w.end(), L(0))\
    \ / w.size() - avg) <\n             1e-10L);\n      ++cnt;\n    }\n    V opp(n);\n\
    \    for (int &x : opp) {\n      x = gen() % 3;\n    }\n    auto game = no_loss_cyclic_move_plan(opp);\n\
    \    assert(game.wins == janken(opp));\n    int wins = 0, last = -1;\n    for\
    \ (int i = 0; i < n; ++i) {\n      int s = game.moves[i];\n      assert(s != last\
    \ && (s == opp[i] || s == (opp[i] + 1) % 3));\n      wins += s != opp[i];\n  \
    \    last = s;\n    }\n    assert(wins == game.wins);\n    ++cnt;\n    V left(n),\
    \ right(n);\n    for (int &x : left) {\n      x = int(gen() % 19) - 9;\n    }\n\
    \    for (int &x : right) {\n      x = int(gen() % 19) - 9;\n    }\n    for (int\
    \ variant = 0; variant < 2; ++variant) {\n      int v = int(gen() % 15) - 7, w\
    \ = int(gen() % 15) - 7;\n      if (variant) {\n        left.assign(n, v);\n \
    \       right.assign(n, w);\n      }\n      L best = LLONG_MAX;\n      for (int\
    \ f = 0; f <= n; ++f) {\n        for (int to = 0; to <= n; ++to) {\n         \
    \ V z = a;\n          for (int i = 0; i < f; ++i) {\n            z[i] = left[i];\n\
    \          }\n          for (int i = to; i < n; ++i) {\n            z[i] = right[i];\n\
    \          }\n          best = std::min(best, std::accumulate(z.begin(), z.end(),\
    \ L(0)));\n        }\n      }\n      auto ans =\n          variant ? two_end_replacement_sum(a,\
    \ v, w) : two_end_replacement_sum(a, left, right);\n      assert(ans.sum == best\
    \ && ans.prefix_length <= ans.suffix_begin);\n      L total = 0;\n      for (int\
    \ i = 0; i < n; ++i) {\n        total += i < ans.prefix_length ? left[i] : i >=\
    \ ans.suffix_begin ? right[i] : a[i];\n      }\n      assert(total == best);\n\
    \      ++cnt;\n    }\n  }\n  assert((antenna_radius_cover(5, {{1, 0}, {4, INT_MAX}})->cost\
    \ == 0));\n  assert(isolated_intersecting_interval_pairs({{INT_MIN, INT_MIN},\
    \ {INT_MIN, INT_MIN}}).size() ==\n         1);\n  assert(selectable_interval_spread({INT_MIN,\
    \ INT_MAX}, {{0, 1}}).spread == 4294967296LL);\n  cnt += 3;\n  /* ABC236E sample\
    \ 1 */ {\n    auto w = no_consecutive_skip_statistics({2, 1, 2, 1, 1, 10});\n\
    \    assert(w.median == 2 && std::abs(w.average - (4L)) < 1e-4L);\n  }\n  ++cnt;\n\
    \  /* ABC236E sample 2 */ {\n    auto w = no_consecutive_skip_statistics({3, 1,\
    \ 4, 1, 5, 9, 2});\n    assert(w.median == 4 && std::abs(w.average - (5.250000000L))\
    \ < 1e-4L);\n  }\n  ++cnt;\n  /* ABC365D sample 1 */ assert(no_loss_cyclic_move_plan({1,\
    \ 0, 2, 2, 0, 2}).wins == 5);\n  ++cnt;\n  /* ABC365D sample 2 */ assert(no_loss_cyclic_move_plan({2,\
    \ 2, 2, 2, 2, 2, 2, 2, 2, 2}).wins == 5);\n  ++cnt;\n  /* ABC365D sample 3 */\
    \ assert(no_loss_cyclic_move_plan({2, 1, 0, 1, 2, 0, 0, 0, 0, 0, 1, 1,\n     \
    \                                                     0, 1, 0, 1, 2, 2, 0, 2,\
    \ 1, 0, 2, 2})\n                                    .wins == 18);\n  ++cnt;\n\
    \  /* ABC263D sample 1 */ assert(two_end_replacement_sum({5, 5, 0, 6, 3}, 4, 3).sum\
    \ == 14);\n  ++cnt;\n  /* ABC263D sample 2 */ assert(two_end_replacement_sum({1,\
    \ 2, 3, 4}, 10, 10).sum == 10);\n  ++cnt;\n  /* ABC263D sample 3 */ assert(\n\
    \      two_end_replacement_sum({9, -6, 10, -1, 2, 10, -1, 7, -15, 5}, -5, -3).sum\
    \ == -58);\n  ++cnt;\n  std::cout << cnt << \" range edit 16 oracle comparisons\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
  - daily/algorithm/CoverageDepthPruning.hpp
  - daily/algorithm/SelectableIntervalSpread.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/AntennaRadiusCover.hpp
  - daily/algorithm/NoConsecutiveSkipStatistics.hpp
  - daily/algorithm/NoLossCyclicMovePlan.hpp
  - daily/algorithm/TwoEndReplacementSum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_16.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_16.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_16.cpp
- /library/tests/sequence_transforms/range2_16.cpp.html
title: tests/sequence_transforms/range2_16.cpp
---
