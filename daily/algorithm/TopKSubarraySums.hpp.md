---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TopKSubarraySums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopKSubarraySums.hpp
  bundledCode: "#line 2 \"daily/algorithm/TopKSubarraySums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TopKSubarraySums.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#line 8 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <functional>\n#line 10 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <optional>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <type_traits>\n#include <utility>\n#line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class ExtremumTie { earliest, latest };\n\n\
    template<class T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\n\
    class RangeExtremumIndex {\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ a byte type instead of vector<bool>\");\n    static constexpr int block = 64;\n\
    \    std::vector<T> values_;\n    [[no_unique_address]] Compare compare_;\n  \
    \  std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>> top_;\n\
    \n    // If equivalent, wins from the first/second range give the requested stable\
    \ tie,\n    // even when two sparse intervals overlap: the common part selects\
    \ identically.\n    int pick(int a, int b) const {\n        if constexpr (Tie\
    \ == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 6 \"daily/algorithm/TopKSubarraySums.hpp\"\
    \n#include <cstddef>\n#line 14 \"daily/algorithm/TopKSubarraySums.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct SubarraySumWitness {\n    std::int64_t sum;\n    int\
    \ l,r;\n    bool operator==(const SubarraySumWitness&) const=default;\n};\n\n\
    // Descending sum, ascending (l,r) on ties, nonempty intervals only.\ninline std::vector<SubarraySumWitness>\
    \ top_k_subarray_sums(\n    std::span<const std::int64_t> a,std::size_t k,\n \
    \   int min_length=1,int max_length=std::numeric_limits<int>::max()) {\n    if\
    \ (min_length<=0 || max_length<min_length) throw std::invalid_argument(\"subarray\
    \ length bounds\");\n    if (a.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"array too large\");\n    const int n=static_cast<int>(a.size());\n\
    \    if (n<min_length || !k) return {};\n    const RangeExtremumIndex<std::int64_t,std::greater<std::int64_t>>\
    \ rmq(signed_prefix_detail::prefix(a));\n    const auto prefix=rmq.values();\n\
    \    struct Candidate { SubarraySumWitness best; int lo,hi; };\n    auto pick=[&](int\
    \ l,int lo,int hi) {\n        const int r=*rmq.arg_extremum(lo,hi);\n        return\
    \ Candidate{SubarraySumWitness{signed_prefix_detail::checked_difference(prefix[r],prefix[l]),l,r},lo,hi};\n\
    \    };\n    auto later=[](const Candidate& a,const Candidate& b) {\n        if\
    \ (a.best.sum!=b.best.sum) return a.best.sum<b.best.sum;\n        if (a.best.l!=b.best.l)\
    \ return a.best.l>b.best.l;\n        return a.best.r>b.best.r;\n    };\n    std::vector<Candidate>\
    \ heap;\n    heap.reserve(n-min_length+1);\n    for (int l=0;l<=n-min_length;++l)\n\
    \        heap.push_back(pick(l,l+min_length,l+std::min(n-l,max_length)+1));\n\
    \    std::make_heap(heap.begin(),heap.end(),later);\n    auto push=[&](int l,int\
    \ lo,int hi) {\n        if (lo>=hi) return;\n        heap.push_back(pick(l,lo,hi));\n\
    \        std::push_heap(heap.begin(),heap.end(),later);\n    };\n    std::vector<SubarraySumWitness>\
    \ result;\n    while (result.size()<k && !heap.empty()) {\n        std::pop_heap(heap.begin(),heap.end(),later);\n\
    \        const auto [best,lo,hi]=heap.back();\n        heap.pop_back();\n    \
    \    result.push_back(best);\n        if (result.size()==k) break;\n        push(best.l,lo,best.r);\n\
    \        push(best.l,best.r+1,hi);\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopKSubarraySums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TopKSubarraySums.hpp.html\n\
    #include \"detail/SignedPrefixSum.hpp\"\n#include \"../data-structure/RangeExtremumIndex.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct SubarraySumWitness {\n \
    \   std::int64_t sum;\n    int l,r;\n    bool operator==(const SubarraySumWitness&)\
    \ const=default;\n};\n\n// Descending sum, ascending (l,r) on ties, nonempty intervals\
    \ only.\ninline std::vector<SubarraySumWitness> top_k_subarray_sums(\n    std::span<const\
    \ std::int64_t> a,std::size_t k,\n    int min_length=1,int max_length=std::numeric_limits<int>::max())\
    \ {\n    if (min_length<=0 || max_length<min_length) throw std::invalid_argument(\"\
    subarray length bounds\");\n    if (a.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"array too large\");\n    const int n=static_cast<int>(a.size());\n\
    \    if (n<min_length || !k) return {};\n    const RangeExtremumIndex<std::int64_t,std::greater<std::int64_t>>\
    \ rmq(signed_prefix_detail::prefix(a));\n    const auto prefix=rmq.values();\n\
    \    struct Candidate { SubarraySumWitness best; int lo,hi; };\n    auto pick=[&](int\
    \ l,int lo,int hi) {\n        const int r=*rmq.arg_extremum(lo,hi);\n        return\
    \ Candidate{SubarraySumWitness{signed_prefix_detail::checked_difference(prefix[r],prefix[l]),l,r},lo,hi};\n\
    \    };\n    auto later=[](const Candidate& a,const Candidate& b) {\n        if\
    \ (a.best.sum!=b.best.sum) return a.best.sum<b.best.sum;\n        if (a.best.l!=b.best.l)\
    \ return a.best.l>b.best.l;\n        return a.best.r>b.best.r;\n    };\n    std::vector<Candidate>\
    \ heap;\n    heap.reserve(n-min_length+1);\n    for (int l=0;l<=n-min_length;++l)\n\
    \        heap.push_back(pick(l,l+min_length,l+std::min(n-l,max_length)+1));\n\
    \    std::make_heap(heap.begin(),heap.end(),later);\n    auto push=[&](int l,int\
    \ lo,int hi) {\n        if (lo>=hi) return;\n        heap.push_back(pick(l,lo,hi));\n\
    \        std::push_heap(heap.begin(),heap.end(),later);\n    };\n    std::vector<SubarraySumWitness>\
    \ result;\n    while (result.size()<k && !heap.empty()) {\n        std::pop_heap(heap.begin(),heap.end(),later);\n\
    \        const auto [best,lo,hi]=heap.back();\n        heap.pop_back();\n    \
    \    result.push_back(best);\n        if (result.size()==k) break;\n        push(best.l,lo,best.r);\n\
    \        push(best.l,best.r+1,hi);\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/algorithm/TopKSubarraySums.hpp
  requiredBy:
  - tests/daily_temporal_and_subarray_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TopKSubarraySums.hpp
layout: document
title: "\u548C\u304C\u5927\u304D\u3044\u9806\u306B K \u500B\u306E\u90E8\u5206\u914D\
  \u5217\u3068\u7AEF\u70B9"
---

符号付き整数列と、部分配列の最小長・最大長が与えられる。
長さ制約を満たす非空部分配列を和の降順で並べ、上位 $K$ 個の和と端点を求める。

## API

- `top_k_subarray_sums(a,k,min_length=1,max_length=INT_MAX)`：各要素が `{sum,l,r}` の列。区間 $[l,r)$ は $0$ 始まり。
- 和が同じ場合は $(l,r)$ の辞書順。異なる区間を別々に返す。候補が $K$ 個未満ならすべて返す。

負の値を含んでよい。最小長は 1 以上、最大長は最小長以上（違反は std::invalid_argument）。上限が配列長を超えてもよい。
長さ制約を検査した後、$K=0$ または配列が最小長より短ければ空列を返し、累積和は計算しない。
通常の列挙では全累積和を符号付き 64 ビットに収める。列挙では出力しない候補の和も計算するため、返す和が範囲内でも候補差分の超過で std::overflow_error になり得る。
順位や個数だけが必要で $K$ が大きい場合は、候補を列挙しない `SubarraySumIndex` と使い分ける。

## 計算量

実際の出力件数を $$K'$$、累積和の 64 要素ブロック数を $B$ とする。以下は配列の走査を行う場合の上界。
時間 $$O(N+B\log B+K'\log(N+K'))$$、領域 $$O(N+B\log B+K')$$。
各左端について右端の最良値を RMQ で選び、取り出した右端の両側を候補にする。
