---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/string/AdjacentSwapStringDistance.hpp
    title: "\u91CD\u8907\u8981\u7D20\u304C\u3042\u308B\u5217\u306E\u96A3\u63A5\u4EA4\
      \u63DB\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/InversionOnlyAdjacentSwaps.hpp
    title: "\u9006\u8EE2\u3057\u305F\u96A3\u63A5\u5BFE\u3060\u3051\u3092\u4EA4\u63DB\
      \u3059\u308B\u5217\u5909\u63DB\uFF08\u6700\u77ED\u624B\u9806\u30FB\u53CD\u8A3C\
      \uFF09"
  - icon: ':warning:'
    path: tests/daily_fixed_stride_swap_plan.cpp
    title: tests/daily_fixed_stride_swap_plan.cpp
  - icon: ':warning:'
    path: tests/daily_inversion_only_adjacent_swaps.cpp
    title: tests/daily_inversion_only_adjacent_swaps.cpp
  - icon: ':warning:'
    path: tests/daily_palindrome_swap_composition.cpp
    title: tests/daily_palindrome_swap_composition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedStrideSwapPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #line 4 \"daily/algorithm/InversionCount.hpp\"\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#line 8 \"daily/algorithm/InversionCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct InversionProfile {\n    std::uint64_t total = 0;\n  \
    \  std::vector<std::size_t> greater_before, smaller_after;\n};\nnamespace inversion_detail\
    \ {\ntemplate<bool profile, class Seq, class Less>\nInversionProfile solve(const\
    \ Seq& a, Less less) {\n    const std::size_t n = a.size();\n    std::vector<std::size_t>\
    \ id(n), tmp(n);\n    std::iota(id.begin(), id.end(), std::size_t{0});\n    InversionProfile\
    \ out;\n    if constexpr (profile) { out.greater_before.resize(n); out.smaller_after.resize(n);\
    \ }\n    auto sort = [&](auto&& self, std::size_t l, std::size_t r) -> void {\n\
    \        if (r-l < 2) return;\n        auto m = l+(r-l)/2;\n        self(self,l,m);\
    \ self(self,m,r);\n        auto i=l, j=m;\n        for (auto k=l; k<r; ++k) {\n\
    \            if (j<r && (i==m || less(a[id[j]],a[id[i]]))) {\n               \
    \ out.total += m-i;\n                if constexpr (profile) out.greater_before[id[j]]\
    \ += m-i;\n                tmp[k] = id[j++];\n            } else {\n         \
    \       if constexpr (profile) out.smaller_after[id[i]] += j-m;\n            \
    \    tmp[k] = id[i++];\n            }\n        }\n        for (auto k=l; k<r;\
    \ ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return out;\n}\n} // namespace\
    \ inversion_detail\n\ntemplate<class Seq, class Less = std::less<>>\nstd::uint64_t\
    \ inversion_count(const Seq& a, Less less = {}) {\n    return inversion_detail::solve<false>(a,less).total;\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nInversionProfile inversion_profile(const\
    \ Seq& a, Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n\
    }\n\n} // namespace eez::daily\n#line 4 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <array>\n#include <concepts>\n#line 8 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#line\
    \ 13 \"daily/string/AdjacentSwapStringDistance.hpp\"\n#include <string_view>\n\
    #include <type_traits>\n#line 17 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct AdjacentSwapStringDistance {\n    std::uint64_t\
    \ swaps;\n    // For each target position, the matched original source index.\n\
    \    std::vector<std::size_t> source_indices;\n};\n\nnamespace adjacent_swap_string_detail\
    \ {\nstruct Positions { std::vector<std::size_t> indices; std::size_t used = 0;\
    \ };\n\ntemplate<class Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t\
    \ n, Lookup lookup) {\n    using U = std::uint64_t;\n    constexpr auto max =\
    \ std::numeric_limits<U>::max();\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (n > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2\
    \ ? (n - 1) / 2 : n - 1;\n        if (a > max / b) throw std::length_error(\"\
    possible adjacent swap count exceeds uint64_t\");\n    }\n    std::vector<std::size_t>\
    \ order;\n    order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n \
    \       auto* p = lookup(i);\n        if (!p || p->used == p->indices.size())\
    \ return std::nullopt;\n        order.push_back(p->indices[p->used++]);\n    }\n\
    \    return AdjacentSwapStringDistance{inversion_count(order), std::move(order)};\n\
    }\n} // namespace adjacent_swap_string_detail\n\ninline std::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::string_view from,\n                            \
    \                                             std::string_view to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::array<adjacent_swap_string_detail::Positions,\
    \ 256> positions;\n    for (std::size_t i = 0; i < from.size(); ++i)\n       \
    \ positions[static_cast<unsigned char>(from[i])].indices.push_back(i);\n    return\
    \ adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i) {\n     \
    \   return &positions[static_cast<unsigned char>(to[i])];\n    });\n}\n\ntemplate<std::integral\
    \ A, std::integral B, std::size_t E, std::size_t F>\n    requires std::same_as<std::remove_cv_t<A>,\
    \ std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::span<A,\
    \ E> from,\n                                                                 \
    \ std::span<B, F> to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions> positions;\n\
    \    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 5 \"\
    daily/algorithm/FixedStrideSwapPlan.hpp\"\n#include <algorithm>\n#line 15 \"daily/algorithm/FixedStrideSwapPlan.hpp\"\
    \n\nnamespace eez::daily {\n\n// A move exchanges i and i+stride. Nonzero blocked[i]\
    \ closes that edge.\n// A run (from,to) bubbles the element at from left to to\
    \ inside one chain.\nclass FixedStrideSwapPlan {\npublic:\n    struct Run { std::size_t\
    \ from, to; };\n    std::uint64_t count() const { return count_; }\n    std::size_t\
    \ stride() const { return stride_; }\n    const std::vector<Run>& runs() const\
    \ { return runs_; }\n    template<class Emit> void for_each_swap(Emit emit) const\
    \ {\n        for (const auto [from,to] : runs_)\n            for (std::size_t\
    \ i=from; i>to; i-=stride_) emit(i-stride_,i);\n    }\n    template<class Seq>\
    \ requires std::integral<typename Seq::value_type>\n    static std::optional<FixedStrideSwapPlan>\
    \ build(const Seq& p, const Seq& q, std::size_t k,\n                         \
    \                           std::span<const unsigned char> blocked = {}) {\n \
    \       if (p.size() != q.size()) return std::nullopt;\n        const std::size_t\
    \ n = p.size(), possible = k && k<n ? n-k : 0;\n        if (!blocked.empty() &&\
    \ blocked.size()!=possible)\n            throw std::invalid_argument(\"stride-swap\
    \ mask length\");\n        FixedStrideSwapPlan ans; ans.stride_ = k;\n       \
    \ if (!possible) {\n            for (std::size_t i=0; i<n; ++i) if (p[i]!=q[i])\
    \ return std::nullopt;\n            return ans;\n        }\n        using T =\
    \ typename Seq::value_type;\n        using Value = std::conditional_t<std::same_as<T,bool>,unsigned\
    \ char,T>;\n        std::vector<Value> a,b;\n        for (std::size_t r=0; r<k;\
    \ ++r) {\n            for (std::size_t start=r;;) {\n                std::size_t\
    \ end=start;\n                bool same = p[end]==q[end];\n                while\
    \ (k<n-end && (blocked.empty() || !blocked[end])) {\n                    end+=k;\
    \ same = same && p[end]==q[end];\n                }\n                if (!same)\
    \ {\n                    const std::size_t len = (end-start)/k+1;\n          \
    \          if (len==1) return std::nullopt;\n                    if (len==2) {\n\
    \                        if (p[start]!=q[end] || p[end]!=q[start]) return std::nullopt;\n\
    \                        ans.record(end,start,1);\n                    } else\
    \ {\n                        a.clear(); b.clear();\n                        for\
    \ (std::size_t j=0; j<len; ++j) {\n                            a.push_back(p[start+j*k]);\
    \ b.push_back(q[start+j*k]);\n                        }\n                    \
    \    auto m = adjacent_swap_distance(std::span(a),std::span(b));\n           \
    \             if (!m) return std::nullopt;\n                        FenwickTree<std::size_t>\
    \ taken(len);\n                        for (std::size_t j=0; j<len; ++j) {\n \
    \                           const auto i=m->source_indices[j];\n             \
    \               const auto rank=i-taken.prefix_sum(i);\n                     \
    \       if (rank) ans.record(start+(j+rank)*k,start+j*k,rank);\n             \
    \               taken.add(i,1);\n                        }\n                 \
    \   }\n                }\n                if (k>=n-end) break;\n             \
    \   start=end+k;\n            }\n        }\n        return ans;\n    }\nprivate:\n\
    \    FixedStrideSwapPlan() = default;\n    std::vector<Run> runs_;\n    std::size_t\
    \ stride_ = 0;\n    std::uint64_t count_ = 0;\n    void record(std::size_t from,std::size_t\
    \ to,std::size_t distance) {\n        if (distance>std::numeric_limits<std::uint64_t>::max()-count_)\n\
    \            throw std::overflow_error(\"stride-swap distance too large\");\n\
    \        runs_.push_back({from,to}); count_ += distance;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedStrideSwapPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include \"../string/AdjacentSwapStringDistance.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace eez::daily {\n\n// A move\
    \ exchanges i and i+stride. Nonzero blocked[i] closes that edge.\n// A run (from,to)\
    \ bubbles the element at from left to to inside one chain.\nclass FixedStrideSwapPlan\
    \ {\npublic:\n    struct Run { std::size_t from, to; };\n    std::uint64_t count()\
    \ const { return count_; }\n    std::size_t stride() const { return stride_; }\n\
    \    const std::vector<Run>& runs() const { return runs_; }\n    template<class\
    \ Emit> void for_each_swap(Emit emit) const {\n        for (const auto [from,to]\
    \ : runs_)\n            for (std::size_t i=from; i>to; i-=stride_) emit(i-stride_,i);\n\
    \    }\n    template<class Seq> requires std::integral<typename Seq::value_type>\n\
    \    static std::optional<FixedStrideSwapPlan> build(const Seq& p, const Seq&\
    \ q, std::size_t k,\n                                                    std::span<const\
    \ unsigned char> blocked = {}) {\n        if (p.size() != q.size()) return std::nullopt;\n\
    \        const std::size_t n = p.size(), possible = k && k<n ? n-k : 0;\n    \
    \    if (!blocked.empty() && blocked.size()!=possible)\n            throw std::invalid_argument(\"\
    stride-swap mask length\");\n        FixedStrideSwapPlan ans; ans.stride_ = k;\n\
    \        if (!possible) {\n            for (std::size_t i=0; i<n; ++i) if (p[i]!=q[i])\
    \ return std::nullopt;\n            return ans;\n        }\n        using T =\
    \ typename Seq::value_type;\n        using Value = std::conditional_t<std::same_as<T,bool>,unsigned\
    \ char,T>;\n        std::vector<Value> a,b;\n        for (std::size_t r=0; r<k;\
    \ ++r) {\n            for (std::size_t start=r;;) {\n                std::size_t\
    \ end=start;\n                bool same = p[end]==q[end];\n                while\
    \ (k<n-end && (blocked.empty() || !blocked[end])) {\n                    end+=k;\
    \ same = same && p[end]==q[end];\n                }\n                if (!same)\
    \ {\n                    const std::size_t len = (end-start)/k+1;\n          \
    \          if (len==1) return std::nullopt;\n                    if (len==2) {\n\
    \                        if (p[start]!=q[end] || p[end]!=q[start]) return std::nullopt;\n\
    \                        ans.record(end,start,1);\n                    } else\
    \ {\n                        a.clear(); b.clear();\n                        for\
    \ (std::size_t j=0; j<len; ++j) {\n                            a.push_back(p[start+j*k]);\
    \ b.push_back(q[start+j*k]);\n                        }\n                    \
    \    auto m = adjacent_swap_distance(std::span(a),std::span(b));\n           \
    \             if (!m) return std::nullopt;\n                        FenwickTree<std::size_t>\
    \ taken(len);\n                        for (std::size_t j=0; j<len; ++j) {\n \
    \                           const auto i=m->source_indices[j];\n             \
    \               const auto rank=i-taken.prefix_sum(i);\n                     \
    \       if (rank) ans.record(start+(j+rank)*k,start+j*k,rank);\n             \
    \               taken.add(i,1);\n                        }\n                 \
    \   }\n                }\n                if (k>=n-end) break;\n             \
    \   start=end+k;\n            }\n        }\n        return ans;\n    }\nprivate:\n\
    \    FixedStrideSwapPlan() = default;\n    std::vector<Run> runs_;\n    std::size_t\
    \ stride_ = 0;\n    std::uint64_t count_ = 0;\n    void record(std::size_t from,std::size_t\
    \ to,std::size_t distance) {\n        if (distance>std::numeric_limits<std::uint64_t>::max()-count_)\n\
    \            throw std::overflow_error(\"stride-swap distance too large\");\n\
    \        runs_.push_back({from,to}); count_ += distance;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/algorithm/FixedStrideSwapPlan.hpp
  requiredBy:
  - daily/algorithm/InversionOnlyAdjacentSwaps.hpp
  - tests/daily_inversion_only_adjacent_swaps.cpp
  - tests/daily_fixed_stride_swap_plan.cpp
  - tests/daily_palindrome_swap_composition.cpp
  timestamp: '2026-12-24 00:41:15+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedStrideSwapPlan.hpp
layout: document
title: "\u8DDD\u96E2 k \u306E\u4EA4\u63DB\u306B\u3088\u308B\u5217\u306E\u5909\u5F62\
  \uFF08\u6700\u5C0F\u56DE\u6570\u30FB\u5727\u7E2E\u624B\u9806\uFF09"
---

## 問題

同じ長さの整数列 $P,Q$ と間隔 $k$ が与えられる。1 回の操作で $P_i$ と $P_{i+k}$ を交換できる。$P$ を $Q$ に変える最小回数と、最短の手順を求める。指定した辺だけ交換禁止にしてもよい。

例えば $P=(3,8,1,9,2),\ Q=(1,8,2,9,3),\ k=2$ なら、添字 $(0,2)$、$(2,4)$ の順に交換して **2 回**。辺 $(0,2)$ が禁止なら到達不能となる。

## API

- `FixedStrideSwapPlan::build(p,q,k,blocked={})`：`optional<FixedStrideSwapPlan>`。列長が異なるか、到達不能なら `nullopt`。同じ整数要素型の列を使う（`vector<int>`、`string`、`vector<bool>` など）。
- `blocked` は空なら制限なし。$0<k<N$ のとき、制限を渡す場合は長さ $N-k$ の `unsigned char` 列とし、`blocked[i]!=0` は辺 $(i,i+k)$ の禁止を表す。その他の長さは `invalid_argument`。$k=0$ または $k\ge N$ では何も動かせず、空のマスクのみ受け付ける。
- `count()` は最小回数（`uint64_t`）。`runs()` は高々 $N$ 個の `Run{from,to}` からなる最短手順。各 run は**その時点**の `from` にある要素を `to` まで $k$ ずつ左に引く。`stride()` は元の $k$。
- `for_each_swap(emit)` は各交換を実行順に `emit(i,i+k)` に渡す。回数や圧縮手順だけが必要なら呼ばなくてよい。

~~~cpp
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using eez::daily::FixedStrideSwapPlan;
    std::vector<int> p{3,8,1,9,2}, q{1,8,2,9,3};
    auto plan = FixedStrideSwapPlan::build(p,q,2);
    assert(plan && plan->count() == 2);
    assert(!FixedStrideSwapPlan::build(p,q,2,std::vector<unsigned char>{1,0,0}));
    plan->for_each_swap([&](auto i, auto j){ std::swap(p[i],p[j]); });
    assert(p == q);
}
~~~

## 判定と最小性

$k>0$ では添字を $k$ で割った余りが変わらず、禁止辺の両側をまたぐこともできない。残った各連結成分は一本道である。**成分ごとに $P,Q$ の値の多重集合が一致**することが必要十分。

同じ値の各出現は、成分内で先頭から順に対応させればよい。同じ値同士を追い越す必要がないため、この対応での転倒数が最小隣接交換回数となる。実装は既存の [隣接交換距離](../string/AdjacentSwapStringDistance.hpp.html) の対応表を利用する。目標の先頭から 1 個ずつ確定し、次に欲しい元要素より前に残っている個数を Fenwick 木で数え、その個数だけ左へ移動する。この手順は転倒を 1 回にちょうど 1 個消すので最短。異なる成分の交換は干渉せず、距離は加算できる。

## 計算量

最大の成分サイズを $L$ とする。構築は $O(N\log L)$ 時間（$L\le1$ は $O(N)$）、$O(N)$ 空間。保存する run は高々 $N$ 個で、回数の参照は $O(1)$。展開のみ実際の交換数 $K$ に比例して $O(K)$ 時間、追加空間 $O(1)$。例えば長さ 20 万で偶数・奇数位置をそれぞれ逆順にすると、9,999,900,000 回の交換を 199,998 runs で保持できる。回数が `uint64_t` で表せない場合は例外。既存の距離 API は、成分内の転倒数の理論上限自体が収まらない場合にも `length_error` を送出する。
