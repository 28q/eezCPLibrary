---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_subarray_aggregate_bands.cpp
    title: tests/daily_offline_subarray_aggregate_bands.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayAggregateBands.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html\n\
    #line 2 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each Run covers consecutive starting indices of suffixes ending at\n\
    // the current right boundary. Op is applied in left-to-right order.\ntemplate<class\
    \ T,class Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n\
    \    struct Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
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
    \ 5 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n#include <algorithm>\n\
    #line 7 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n#include <cstdint>\n\
    #line 14 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct SubarrayAggregateBand {\n    std::size_t min_length,max_length;\n\
    \    T low,high;  // inclusive, in Less order\n};\n\ntemplate<class T,class Op,class\
    \ Less = std::less<>,class Equal = std::equal_to<>>\nstd::vector<std::uint64_t>\
    \ offline_subarray_aggregate_bands(\n    std::span<const T> values,Op op,std::span<const\
    \ SubarrayAggregateBand<T>> queries,\n    Less less = {},Equal equal = {}) {\n\
    \    using Count = std::uint64_t;\n    const auto n = values.size();\n    if (n\
    \ > std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    subarray aggregate bands size\");\n    struct Event { std::size_t i; bool inclusive;\
    \ };\n    std::vector<Count> answer(queries.size());\n    std::vector<Event> events;\n\
    \    std::size_t min_len = n,max_len = 0;\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto& q = queries[i];\n        if (q.min_length == 0 ||\
    \ q.max_length < q.min_length)\n            throw std::invalid_argument(\"subarray\
    \ aggregate band lengths\");\n        if (q.min_length > n || less(q.high,q.low))\
    \ continue;\n        min_len = std::min(min_len,q.min_length);\n        max_len\
    \ = std::max(max_len,std::min(n,q.max_length));\n        events.push_back({i,false});\n\
    \        events.push_back({i,true});\n    }\n    if (events.empty()) return answer;\n\
    \    const auto bound = [&](Event e) -> const T& {\n        return e.inclusive\
    \ ? queries[e.i].high : queries[e.i].low;\n    };\n    std::sort(events.begin(),events.end(),[&](Event\
    \ a,Event b) {\n        if (less(bound(a),bound(b))) return true;\n        if\
    \ (less(bound(b),bound(a))) return false;\n        return a.inclusive < b.inclusive;\
    \  // strict lower event must precede inclusive upper\n    });\n\n    struct Band\
    \ { std::size_t l,r; T value; };\n    std::vector<Band> bands;\n    SubarrayFoldRuns<T,Op,Equal>\
    \ suffix(std::move(op),std::move(equal));\n    for (const auto& value : values)\
    \ {\n        suffix.append(value);\n        const auto end = suffix.size();\n\
    \        for (const auto& run : suffix.runs()) {\n            // Positions of\
    \ the left endpoint map to 0-based indices of lengths.\n            const auto\
    \ l = std::max(min_len-1,end-run.last);\n            const auto r = std::min(max_len,end-run.first);\n\
    \            if (l < r) bands.push_back({l,r,run.value});\n        }\n    }\n\
    \    std::sort(bands.begin(),bands.end(),[&](const Band& a,const Band& b) {\n\
    \        return less(a.value,b.value);\n    });\n\n    RangeFenwickTree<Count>\
    \ lengths(max_len-min_len+1);\n    std::size_t i = 0;\n    for (const auto e :\
    \ events) {\n        const auto& cut = bound(e);\n        while (i < bands.size()\
    \ &&\n                (e.inclusive ? !less(cut,bands[i].value) : less(bands[i].value,cut)))\
    \ {\n            const auto& b = bands[i++];\n            lengths.add(b.l-(min_len-1),b.r-(min_len-1),1);\n\
    \        }\n        const auto& q = queries[e.i];\n        const auto count =\
    \ lengths.sum(q.min_length-min_len,std::min(max_len,q.max_length)-(min_len-1));\n\
    \        // Unsigned differences allow the lower event to precede its upper event.\n\
    \        if (e.inclusive) answer[e.i] += count;\n        else answer[e.i] -= count;\n\
    \    }\n    return answer;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayAggregateBands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html\n\
    #include \"SubarrayFoldRuns.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct SubarrayAggregateBand\
    \ {\n    std::size_t min_length,max_length;\n    T low,high;  // inclusive, in\
    \ Less order\n};\n\ntemplate<class T,class Op,class Less = std::less<>,class Equal\
    \ = std::equal_to<>>\nstd::vector<std::uint64_t> offline_subarray_aggregate_bands(\n\
    \    std::span<const T> values,Op op,std::span<const SubarrayAggregateBand<T>>\
    \ queries,\n    Less less = {},Equal equal = {}) {\n    using Count = std::uint64_t;\n\
    \    const auto n = values.size();\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"subarray aggregate bands size\");\n    struct\
    \ Event { std::size_t i; bool inclusive; };\n    std::vector<Count> answer(queries.size());\n\
    \    std::vector<Event> events;\n    std::size_t min_len = n,max_len = 0;\n  \
    \  for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto& q =\
    \ queries[i];\n        if (q.min_length == 0 || q.max_length < q.min_length)\n\
    \            throw std::invalid_argument(\"subarray aggregate band lengths\");\n\
    \        if (q.min_length > n || less(q.high,q.low)) continue;\n        min_len\
    \ = std::min(min_len,q.min_length);\n        max_len = std::max(max_len,std::min(n,q.max_length));\n\
    \        events.push_back({i,false});\n        events.push_back({i,true});\n \
    \   }\n    if (events.empty()) return answer;\n    const auto bound = [&](Event\
    \ e) -> const T& {\n        return e.inclusive ? queries[e.i].high : queries[e.i].low;\n\
    \    };\n    std::sort(events.begin(),events.end(),[&](Event a,Event b) {\n  \
    \      if (less(bound(a),bound(b))) return true;\n        if (less(bound(b),bound(a)))\
    \ return false;\n        return a.inclusive < b.inclusive;  // strict lower event\
    \ must precede inclusive upper\n    });\n\n    struct Band { std::size_t l,r;\
    \ T value; };\n    std::vector<Band> bands;\n    SubarrayFoldRuns<T,Op,Equal>\
    \ suffix(std::move(op),std::move(equal));\n    for (const auto& value : values)\
    \ {\n        suffix.append(value);\n        const auto end = suffix.size();\n\
    \        for (const auto& run : suffix.runs()) {\n            // Positions of\
    \ the left endpoint map to 0-based indices of lengths.\n            const auto\
    \ l = std::max(min_len-1,end-run.last);\n            const auto r = std::min(max_len,end-run.first);\n\
    \            if (l < r) bands.push_back({l,r,run.value});\n        }\n    }\n\
    \    std::sort(bands.begin(),bands.end(),[&](const Band& a,const Band& b) {\n\
    \        return less(a.value,b.value);\n    });\n\n    RangeFenwickTree<Count>\
    \ lengths(max_len-min_len+1);\n    std::size_t i = 0;\n    for (const auto e :\
    \ events) {\n        const auto& cut = bound(e);\n        while (i < bands.size()\
    \ &&\n                (e.inclusive ? !less(cut,bands[i].value) : less(bands[i].value,cut)))\
    \ {\n            const auto& b = bands[i++];\n            lengths.add(b.l-(min_len-1),b.r-(min_len-1),1);\n\
    \        }\n        const auto& q = queries[e.i];\n        const auto count =\
    \ lengths.sum(q.min_length-min_len,std::min(max_len,q.max_length)-(min_len-1));\n\
    \        // Unsigned differences allow the lower event to precede its upper event.\n\
    \        if (e.inclusive) answer[e.i] += count;\n        else answer[e.i] -= count;\n\
    \    }\n    return answer;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/SubarrayFoldRuns.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OfflineSubarrayAggregateBands.hpp
  requiredBy:
  - tests/daily_offline_subarray_aggregate_bands.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineSubarrayAggregateBands.hpp
layout: document
title: "\u533A\u9593\u9577\u3068\u96C6\u7D04\u5024\u3067\u9023\u7D9A\u533A\u9593\u3092\
  \u6570\u3048\u308B"
---

長さ $N$ の列と、結合的な二項演算 $\circ$ が与えられる。
各照会で、連続区間の長さと区間集約値の両方について許容範囲が指定される。

長さが $[L,R]$ に入り、集約値 $A_l\circ\cdots\circ A_{r-1}$ が $[X,Y]$ に入る非空区間 $[l,r)$ の個数を求める。

## API

- `SubarrayAggregateBand<T>{min_length,max_length,low,high}`：長さの下限・上限と、集約値の下限・上限。すべて端を含む。
- `offline_subarray_aggregate_bands<T>(values,op,queries,less,equal)`：各照会の個数を元の順で返す。
- `op` は区間を左から右へ畳み込む結合的な二項演算。可換性・単位元は不要。
- `less` は集約値の狭義弱順序。 `equal` は同じ集約値としてまとめる判定。既定はそれぞれ `std::less<>` と `std::equal_to<>`。

`equal` で同値となる値は、範囲比較で区別されず、その後ろに同じ要素を結合しても同値のままであること。
$N\le 2^{32}-1$ で、答えは `uint64_t`、長さ超過は `std::length_error`。
最小長が $0$ または最大長より大きい場合は `std::invalid_argument`。集約値の上下限が逆の場合や、列長を超える長さしか許されない場合は $0$。

## 計算量

すべての右端に対し、集約値が等しい連続した左端候補を一つのランとする。
走査したラン数を $S$、有効な照会の最小長から最大長までの包絡と交わるラン数を $B$、照会数を $Q$、長さ・値の条件が有効な照会数を $$Q'$$ とする。包絡内の個々の長さが照会に実際に使われるとは限らない。

有効な照会が一つ以上なら、時間は $$O(N+Q+S+(B+Q')\log(B+Q'+N))$$、領域は $$O(N+B+Q)$$。有効な照会がなければ入力検査と零の結果作成だけなので時間・領域 $$O(Q)$$、集約演算は呼ばない。 $Q=0$ の早期終了は定数時間・領域。
ビット OR・AND や非負整数の GCD のように、右端ごとのラン数が少ない場合に向く。
一般の演算では $S$ が $O(N^2)$ になることがある。

同じ右端・同じ集約値のランを、長さの連続区間に写す。
集約値の順にランを追加し、長さの区間加算・区間和を Fenwick 木で扱う。
集約値の上限以下と、下限未満の個数の差が答えとなる。

## 対応する問題

- [Codeforces 475D: CGCDSSQ](https://codeforces.com/problemset/problem/475/D)：長さ制約なしで GCD が特定の値になる区間数。
- [LeetCode 3209: Number of Subarrays With AND Value of K](https://leetcode.com/problems/number-of-subarrays-with-and-value-of-k/)：長さ制約なしで AND が特定の値になる区間数。

集約値の一致だけを調べる場合は、ランから直接頻度表を作る方が簡潔。
