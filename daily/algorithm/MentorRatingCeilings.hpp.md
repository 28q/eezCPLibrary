---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MentorRatingCeilings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MentorRatingCeilings.hpp
  bundledCode: "#line 2 \"daily/algorithm/MentorRatingCeilings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MentorRatingCeilings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::vector<std::optional<std::size_t>> mentor_rating_ceilings(std::span<const\
    \ std::uint32_t>a,std::uint32_t k=2){\n    std::vector<std::pair<std::uint32_t,std::size_t>>\
    \ ix;for(std::size_t i=0;i<a.size();++i)ix.emplace_back(a[i],i);std::sort(ix.begin(),ix.end());\n\
    \    std::vector<std::optional<std::size_t>> out(a.size());for(std::size_t i=0;i<a.size();++i){auto\
    \ cap=std::uint64_t(a[i])*k;auto it=std::upper_bound(ix.begin(),ix.end(),cap,[](auto\
    \ v,auto p){return v<p.first;});\n        if(it!=ix.begin()){--it;if(it->second!=i)out[i]=it->second;else\
    \ if(it!=ix.begin())out[i]=std::prev(it)->second;}}return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MentorRatingCeilings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MentorRatingCeilings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::vector<std::optional<std::size_t>> mentor_rating_ceilings(std::span<const\
    \ std::uint32_t>a,std::uint32_t k=2){\n    std::vector<std::pair<std::uint32_t,std::size_t>>\
    \ ix;for(std::size_t i=0;i<a.size();++i)ix.emplace_back(a[i],i);std::sort(ix.begin(),ix.end());\n\
    \    std::vector<std::optional<std::size_t>> out(a.size());for(std::size_t i=0;i<a.size();++i){auto\
    \ cap=std::uint64_t(a[i])*k;auto it=std::upper_bound(ix.begin(),ix.end(),cap,[](auto\
    \ v,auto p){return v<p.first;});\n        if(it!=ix.begin()){--it;if(it->second!=i)out[i]=it->second;else\
    \ if(it!=ix.begin())out[i]=std::prev(it)->second;}}return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MentorRatingCeilings.hpp
  requiredBy:
  - tests/multiset_expansion_17.cpp
  - tests/multiset_expansion_17_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MentorRatingCeilings.hpp
layout: document
title: "\u672C\u4EBA\u3092\u9664\u3044\u3066\u8A55\u4FA1\u306E\u500D\u7387\u6761\u4EF6\
  \u3092\u6E80\u305F\u3059\u6307\u5C0E\u8005\u306E\u6700\u9AD8\u8A55\u4FA1\u3092\u5168\
  \u54E1\u5206\u6C42\u3081\u308B"
---

各人に非負の評価がある。人 $i$ の指導者は自分以外で、評価が本人の $K$ 倍以下ならよい。同じ指導者は何人でも指導できる。 各人について評価最大の適格な指導者の元番号、いなければ解なしを返す。

## API

`mentor_rating_ceilings(ratings,k=2)`。評価と倍率は32ビット非負。最高評価同点ならいずれの番号もよい。

~~~cpp
#include "daily/algorithm/MentorRatingCeilings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,3}; auto p=mentor_rating_ceilings(a); assert(!p[0] && p[1]==2 && p[2]==1);
}
~~~

## 正当性と計算量

評価と元番号を整列し、本人の評価の $K$ 倍を超える最初の位置を二分探索する。直前が本人であればもう一つ前を選ぶ。この二候補で適格集合の最大評価に必ず届く。

時間 $O(N\log N)$、空間 $O(N)$。
