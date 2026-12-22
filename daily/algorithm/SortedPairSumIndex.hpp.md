---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_pair_ranks_and_dynamic_gcd.cpp
    title: tests/daily_pair_ranks_and_dynamic_gcd.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SortedPairSumIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedPairSumIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/SortedPairSumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedPairSumIndex.hpp.html\n\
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
    \ 4 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#line 8 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include <numeric>\n\
    #include <optional>\n#line 12 \"daily/algorithm/SortedPairSumIndex.hpp\"\n#include\
    \ <utility>\n#line 14 \"daily/algorithm/SortedPairSumIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass SortedPairSumIndex {\npublic:\n    using Value=std::int64_t;\n\
    \    using Count=std::uint64_t;\n    struct Pair { Value sum; std::size_t first,second;\
    \ bool operator==(const Pair&) const=default; };\nprivate:\n    std::vector<Value>\
    \ original_,a_;\n    std::vector<std::pair<Value,std::size_t>> b_;\n    Count\
    \ size_=0;\n    Value min_=0,max_=0;\n\n    Count count(Value x,bool strict) const\
    \ {\n        if (!size_ || x<min_ || (strict && x==min_)) return 0;\n        if\
    \ (x>max_ || (!strict && x==max_)) return size_;\n        auto j=b_.size();\n\
    \        Count ans=0;\n        for (auto y:a_) {\n            while (j) {\n  \
    \              const Value sum=y+b_[j-1].first;\n                if (strict?sum<x:sum<=x)\
    \ break;\n                --j;\n            }\n            if (!j) break;\n  \
    \          ans+=j;\n        }\n        return ans;\n    }\npublic:\n    SortedPairSumIndex(std::span<const\
    \ Value> a,std::span<const Value> b) {\n        if (a.empty() || b.empty()) return;\n\
    \        if (!std::in_range<Count>(a.size()) || b.size()>std::numeric_limits<Count>::max()/Count(a.size()))\n\
    \            throw std::length_error(\"pair sum multiplicity\");\n        auto\
    \ [al,ar]=std::minmax_element(a.begin(),a.end());\n        auto [bl,br]=std::minmax_element(b.begin(),b.end());\n\
    \        min_=signed_prefix_detail::checked_add(*al,*bl);\n        max_=signed_prefix_detail::checked_add(*ar,*br);\n\
    \        original_.assign(a.begin(),a.end());\n        a_=original_;\n       \
    \ std::sort(a_.begin(),a_.end());\n        b_.reserve(b.size());\n        for\
    \ (std::size_t j=0;j<b.size();++j) b_.emplace_back(b[j],j);\n        std::sort(b_.begin(),b_.end());\n\
    \        size_=Count(a.size())*Count(b.size());\n    }\n    Count size() const\
    \ { return size_; }\n    Count count_below(Value x) const { return count(x,true);\
    \ }\n    Count count_at_most(Value x) const { return count(x,false); }\n    Count\
    \ count_between(Value lo,Value hi) const {\n        return lo>hi?0:count_at_most(hi)-count_below(lo);\n\
    \    }\n    std::optional<Value> kth(Count k) const {\n        if (k>=size_) return\
    \ std::nullopt;\n        auto lo=min_,hi=max_;\n        while (lo<hi) {\n    \
    \        const auto m=std::midpoint(lo,hi);\n            if (count_at_most(m)>k)\
    \ hi=m;\n            else lo=m+1;\n        }\n        return lo;\n    }\n    //\
    \ Lexicographic original-position order breaks equal-sum ties.\n    std::optional<Pair>\
    \ kth_pair(Count k) const {\n        const auto x=kth(k);\n        if (!x) return\
    \ std::nullopt;\n        k-=count_below(*x);\n        for (std::size_t i=0;i<original_.size();++i)\
    \ {\n            const auto y=original_[i];\n            auto lo=std::lower_bound(b_.begin(),b_.end(),*x,[&](const\
    \ auto& p,Value v){return y+p.first<v;});\n            if (lo==b_.end() || y+lo->first!=*x)\
    \ continue;\n            auto hi=std::upper_bound(lo,b_.end(),*x,[&](Value v,const\
    \ auto& p){return v<y+p.first;});\n            const auto block=hi-lo;\n     \
    \       if (k<static_cast<Count>(block))\n                return Pair{*x,i,lo[static_cast<decltype(hi-lo)>(k)].second};\n\
    \            k-=block;\n        }\n        return std::nullopt;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedPairSumIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SortedPairSumIndex.hpp.html\n\
    #include \"detail/SignedPrefixSum.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SortedPairSumIndex {\npublic:\n    using Value=std::int64_t;\n\
    \    using Count=std::uint64_t;\n    struct Pair { Value sum; std::size_t first,second;\
    \ bool operator==(const Pair&) const=default; };\nprivate:\n    std::vector<Value>\
    \ original_,a_;\n    std::vector<std::pair<Value,std::size_t>> b_;\n    Count\
    \ size_=0;\n    Value min_=0,max_=0;\n\n    Count count(Value x,bool strict) const\
    \ {\n        if (!size_ || x<min_ || (strict && x==min_)) return 0;\n        if\
    \ (x>max_ || (!strict && x==max_)) return size_;\n        auto j=b_.size();\n\
    \        Count ans=0;\n        for (auto y:a_) {\n            while (j) {\n  \
    \              const Value sum=y+b_[j-1].first;\n                if (strict?sum<x:sum<=x)\
    \ break;\n                --j;\n            }\n            if (!j) break;\n  \
    \          ans+=j;\n        }\n        return ans;\n    }\npublic:\n    SortedPairSumIndex(std::span<const\
    \ Value> a,std::span<const Value> b) {\n        if (a.empty() || b.empty()) return;\n\
    \        if (!std::in_range<Count>(a.size()) || b.size()>std::numeric_limits<Count>::max()/Count(a.size()))\n\
    \            throw std::length_error(\"pair sum multiplicity\");\n        auto\
    \ [al,ar]=std::minmax_element(a.begin(),a.end());\n        auto [bl,br]=std::minmax_element(b.begin(),b.end());\n\
    \        min_=signed_prefix_detail::checked_add(*al,*bl);\n        max_=signed_prefix_detail::checked_add(*ar,*br);\n\
    \        original_.assign(a.begin(),a.end());\n        a_=original_;\n       \
    \ std::sort(a_.begin(),a_.end());\n        b_.reserve(b.size());\n        for\
    \ (std::size_t j=0;j<b.size();++j) b_.emplace_back(b[j],j);\n        std::sort(b_.begin(),b_.end());\n\
    \        size_=Count(a.size())*Count(b.size());\n    }\n    Count size() const\
    \ { return size_; }\n    Count count_below(Value x) const { return count(x,true);\
    \ }\n    Count count_at_most(Value x) const { return count(x,false); }\n    Count\
    \ count_between(Value lo,Value hi) const {\n        return lo>hi?0:count_at_most(hi)-count_below(lo);\n\
    \    }\n    std::optional<Value> kth(Count k) const {\n        if (k>=size_) return\
    \ std::nullopt;\n        auto lo=min_,hi=max_;\n        while (lo<hi) {\n    \
    \        const auto m=std::midpoint(lo,hi);\n            if (count_at_most(m)>k)\
    \ hi=m;\n            else lo=m+1;\n        }\n        return lo;\n    }\n    //\
    \ Lexicographic original-position order breaks equal-sum ties.\n    std::optional<Pair>\
    \ kth_pair(Count k) const {\n        const auto x=kth(k);\n        if (!x) return\
    \ std::nullopt;\n        k-=count_below(*x);\n        for (std::size_t i=0;i<original_.size();++i)\
    \ {\n            const auto y=original_[i];\n            auto lo=std::lower_bound(b_.begin(),b_.end(),*x,[&](const\
    \ auto& p,Value v){return y+p.first<v;});\n            if (lo==b_.end() || y+lo->first!=*x)\
    \ continue;\n            auto hi=std::upper_bound(lo,b_.end(),*x,[&](Value v,const\
    \ auto& p){return v<y+p.first;});\n            const auto block=hi-lo;\n     \
    \       if (k<static_cast<Count>(block))\n                return Pair{*x,i,lo[static_cast<decltype(hi-lo)>(k)].second};\n\
    \            k-=block;\n        }\n        return std::nullopt;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  isVerificationFile: false
  path: daily/algorithm/SortedPairSumIndex.hpp
  requiredBy:
  - tests/daily_pair_ranks_and_dynamic_gcd.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SortedPairSumIndex.hpp
layout: document
title: "\u4E8C\u5217\u304B\u3089\u4E00\u3064\u305A\u3064\u9078\u3076\u548C\u306E\u9806\
  \u4F4D\u3068\u500B\u6570"
---

符号付き整数列 $A,B$ が与えられる。
各列から一つずつ要素を選ぶ全ての組 $(i,j)$ に対し、
和 $A_i+B_j$ の値域別の組数や、小さい方から $k$ 番目の和を求める。

## API

- `SortedPairSumIndex(a,b)`：値の列を受け取る。入力は未整列でもよい。
- `size()`：選び方の総数。
- `count_below(x)`、`count_at_most(x)`：和が $x$ 未満・以下になる組数。
- `count_between(lo,hi)`：閉区間 $[lo,hi]$ に和が入る組数。lo>hi なら 0。
- `kth(k)`：和の昇順で $0$ 始まりの $k$ 番目の値。
- `kth_pair(k)`：同じ順位の `{sum,first,second}`。和が同じときは入力中の添字 $(i,j)$ の辞書順。

異なる添字の組は和が等しくても別に数える。片方が空なら全体が空。範囲外の順位は `nullopt`。
片方が空なら元の列のコピー・和の検査・ソートを行わず、組数は 0。両方非空ならあり得る最小和・最大和を検査し、符号付き64ビットを超えると std::overflow_error。
組数は uint64_t で、積がこの範囲を超える場合は std::length_error。
各組を列挙せずに順位・範囲個数を照会できる。

## 計算量

$A$ と $B$ の長さを $N,M$ とする。構築 $O((N+M)\log(N+M))$、領域 $O(N+M)$。$N+M\le1$ の構築は定数時間。
閾値別の集計は二列を両端から走査して最悪 $O(N+M)$。空の場合や、閾値だけで全件または 0 件と確定すれば $O(1)$。
$W$ を和の値域を二分する回数（高々 64）とすると、`kth` は $O((W+1)(N+M))$。
添字付き取得は追加で $O(N\log M)$（$M\ge2$）。$M=1$ の追加分は $O(N)$、$M=0$ なら組はない。
