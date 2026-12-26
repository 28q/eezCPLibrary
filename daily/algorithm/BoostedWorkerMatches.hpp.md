---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedWorkerMatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedWorkerMatches.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoostedWorkerMatches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedWorkerMatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ max_boosted_jobs(std::span<const std::uint32_t> tasks,std::span<const std::uint32_t>\
    \ workers,std::size_t pills,std::uint32_t boost){\n    std::vector<std::uint32_t>\
    \ t(tasks.begin(),tasks.end()),w(workers.begin(),workers.end());\n    std::sort(t.begin(),t.end());std::sort(w.begin(),w.end());\n\
    \    auto fits=[&](std::size_t k){\n        std::deque<std::uint32_t> available;std::size_t\
    \ j=0,left=pills;\n        for(auto it=w.end()-k;it!=w.end();++it){\n        \
    \    while(j<k && t[j]<=std::uint64_t(*it)+boost)available.push_back(t[j++]);\n\
    \            if(available.empty())return false;\n            if(available.front()<=*it)available.pop_front();\n\
    \            else{if(!left)return false;--left;available.pop_back();}\n      \
    \  }\n        return true;\n    };\n    std::size_t lo=0,hi=std::min(t.size(),w.size());\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else hi=m-1;}\n\
    \    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedWorkerMatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedWorkerMatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ max_boosted_jobs(std::span<const std::uint32_t> tasks,std::span<const std::uint32_t>\
    \ workers,std::size_t pills,std::uint32_t boost){\n    std::vector<std::uint32_t>\
    \ t(tasks.begin(),tasks.end()),w(workers.begin(),workers.end());\n    std::sort(t.begin(),t.end());std::sort(w.begin(),w.end());\n\
    \    auto fits=[&](std::size_t k){\n        std::deque<std::uint32_t> available;std::size_t\
    \ j=0,left=pills;\n        for(auto it=w.end()-k;it!=w.end();++it){\n        \
    \    while(j<k && t[j]<=std::uint64_t(*it)+boost)available.push_back(t[j++]);\n\
    \            if(available.empty())return false;\n            if(available.front()<=*it)available.pop_front();\n\
    \            else{if(!left)return false;--left;available.pop_back();}\n      \
    \  }\n        return true;\n    };\n    std::size_t lo=0,hi=std::min(t.size(),w.size());\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else hi=m-1;}\n\
    \    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoostedWorkerMatches.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoostedWorkerMatches.hpp
layout: document
title: "\u88DC\u52A9\u5238\u4ED8\u304D\u306E\u4F5C\u696D\u8005\u306B\u5272\u308A\u5F53\
  \u3066\u3089\u308C\u308B\u4EF6\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

作業ごとの必要能力と各人の能力が与えられる。各人は 1 件を担当でき、全体で $P$ 人までその人の能力に $B$ を足せる。 担当可能な最大件数を求める。

## API

`max_boosted_jobs(tasks,workers,pills,boost)` は最大件数。要件・能力・増分は非負32ビット。

~~~cpp
#include "daily/algorithm/BoostedWorkerMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,2,1},b{0,3,3};
    assert(max_boosted_jobs(a,b,1,1)==3);
}
~~~

## 正当性と計算量

$k$ 件可能なら、仕事を最も易しい $k$ 件、人を最も強い $k$ 人に置き換えられる。人を弱い順に見て、補助後に届く仕事を deque に入れる。一番易しい仕事を素で担当できるならそこに割り当ててよい（後の担当を交換可能）。できなければどの割当でも補助が要るので、対応可能な最難の仕事に券を使う。後のより強い人には、交換で残る易しい仕事を割り当てられる。

$N,M$ を仕事数・人数、$K=\min(N,M)$ として時間 $O(N\log N+M\log M+K\log(K+2))$、空間 $O(N+M)$。
