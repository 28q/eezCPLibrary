---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRepeatFlowerValue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRepeatFlowerValue.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRepeatFlowerValue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct FlowerMultibuy{std::uint64_t value;std::vector<std::uint32_t> counts;};\n\
    inline std::optional<FlowerMultibuy> best_flower_multibuy(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ types,std::uint32_t k){\n    using U=std::uint64_t;auto n=types.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"flower types\");\n    FlowerMultibuy out{0,std::vector<std::uint32_t>(n)};if(!k)return\
    \ out;if(!n)return std::nullopt;\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return types[i].first>types[j].first;});\n    std::vector<std::uint32_t>\
    \ first(n);std::vector<U> sum(n+1);for(std::size_t i=0;i<n;++i){rank[ids[i]]=i;first[i]=types[ids[i]].first;sum[i+1]=sum[i]+first[i];}\n\
    \    std::size_t best=0,others=0;\n    for(std::size_t t=0;t<n;++t){auto [a,b]=types[t];auto\
    \ higher=std::size_t(std::lower_bound(first.begin(),first.end(),b,std::greater<>{})-first.begin());\n\
    \        auto take=std::min<std::size_t>(k-1,higher-(rank[t]<higher));U distinct=rank[t]<take?sum[take+1]-a:sum[take];\n\
    \        U value=distinct+a+U(k-1-take)*b;if(t==0||value>out.value){out.value=value;best=t;others=take;}}\n\
    \    out.counts[best]=k-std::uint32_t(others);for(auto i:ids)if(i!=best && others){out.counts[i]=1;--others;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRepeatFlowerValue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRepeatFlowerValue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct FlowerMultibuy{std::uint64_t value;std::vector<std::uint32_t> counts;};\n\
    inline std::optional<FlowerMultibuy> best_flower_multibuy(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ types,std::uint32_t k){\n    using U=std::uint64_t;auto n=types.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"flower types\");\n    FlowerMultibuy out{0,std::vector<std::uint32_t>(n)};if(!k)return\
    \ out;if(!n)return std::nullopt;\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return types[i].first>types[j].first;});\n    std::vector<std::uint32_t>\
    \ first(n);std::vector<U> sum(n+1);for(std::size_t i=0;i<n;++i){rank[ids[i]]=i;first[i]=types[ids[i]].first;sum[i+1]=sum[i]+first[i];}\n\
    \    std::size_t best=0,others=0;\n    for(std::size_t t=0;t<n;++t){auto [a,b]=types[t];auto\
    \ higher=std::size_t(std::lower_bound(first.begin(),first.end(),b,std::greater<>{})-first.begin());\n\
    \        auto take=std::min<std::size_t>(k-1,higher-(rank[t]<higher));U distinct=rank[t]<take?sum[take+1]-a:sum[take];\n\
    \        U value=distinct+a+U(k-1-take)*b;if(t==0||value>out.value){out.value=value;best=t;others=take;}}\n\
    \    out.counts[best]=k-std::uint32_t(others);for(auto i:ids)if(i!=best && others){out.counts[i]=1;--others;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstRepeatFlowerValue.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstRepeatFlowerValue.hpp
layout: document
title: "\u5404\u7A2E\u985E\u3067\u521D\u56DE\u3068\u4E8C\u56DE\u76EE\u4EE5\u964D\u306E\
  \u5229\u5F97\u304C\u7570\u306A\u308B K \u56DE\u9078\u629E"
---

各花は初回の価値 $a_i$ と二本目以降毎回の価値 $b_i$ を持ち、同じ種類を何本でも選べる。 ちょうど $K$ 本で最大の総価値とその購入内訳を求める。

## API

`best_flower_multibuy(types,k)` の `counts` は各種類の個数、`value` は総価値。価値・本数は非負32ビット。空の種類から正本数を選ぶ場合は `nullopt`。

~~~cpp
#include "daily/algorithm/FirstRepeatFlowerValue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> f{ {2,9},{10,1} }; auto p=best_flower_multibuy(f,4); assert(p && p->value==30 && p->counts[0]==3);
}
~~~

## 正当性と計算量

複数の種類で二本目以降を買う解では、再購入をその中で $b$ が最大の種類に全て寄せてよい。繰返し先 $t$ を決め、その初回一本を確保する。他の種類のうち $a_i>b_t$ のものだけが追加の $b_t$ より得なので、最大 $K-1$ 個を降順で取る。残りはすべて $t$ で埋める。全て一種類ずつの解もこの候補に含まれる。

種類数 $N$ として時間 $O(N\log N)$、空間 $O(N)$。
