---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstGenreShoppingReward.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstGenreShoppingReward.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstGenreShoppingReward.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstGenreShoppingReward.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct GenrePurchase{std::uint32_t\
    \ price,value,genre;};\ninline std::uint64_t first_genre_shopping_reward(std::vector<GenrePurchase>\
    \ a,std::uint32_t budget,std::uint32_t bonus){\n    if(budget>1000000||a.size()>1000000)throw\
    \ std::length_error(\"budget or items\");\n    for(auto x:a)if(!x.price)throw\
    \ std::invalid_argument(\"positive price\");\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.genre<y.genre;});\n    using S=std::int64_t;std::vector<S>d(budget+1),e(budget+1);\n\
    \    for(std::size_t l=0;l<a.size();){std::size_t r=l;std::fill(e.begin(),e.end(),-1);\n\
    \        while(r<a.size()&&a[r].genre==a[l].genre){auto [p,v,c]=a[r++];for(auto\
    \ j=budget;j>=p;--j){\n                auto first=d[j-p]+S(v)+bonus;e[j]=std::max(e[j],first);if(e[j-p]>=0)e[j]=std::max(e[j],e[j-p]+v);}}\n\
    \        for(std::size_t j=0;j<e.size();++j)d[j]=std::max(d[j],e[j]);\n      \
    \  l=r;}\n    return d.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstGenreShoppingReward.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstGenreShoppingReward.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct GenrePurchase{std::uint32_t\
    \ price,value,genre;};\ninline std::uint64_t first_genre_shopping_reward(std::vector<GenrePurchase>\
    \ a,std::uint32_t budget,std::uint32_t bonus){\n    if(budget>1000000||a.size()>1000000)throw\
    \ std::length_error(\"budget or items\");\n    for(auto x:a)if(!x.price)throw\
    \ std::invalid_argument(\"positive price\");\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.genre<y.genre;});\n    using S=std::int64_t;std::vector<S>d(budget+1),e(budget+1);\n\
    \    for(std::size_t l=0;l<a.size();){std::size_t r=l;std::fill(e.begin(),e.end(),-1);\n\
    \        while(r<a.size()&&a[r].genre==a[l].genre){auto [p,v,c]=a[r++];for(auto\
    \ j=budget;j>=p;--j){\n                auto first=d[j-p]+S(v)+bonus;e[j]=std::max(e[j],first);if(e[j-p]>=0)e[j]=std::max(e[j],e[j-p]+v);}}\n\
    \        for(std::size_t j=0;j<e.size();++j)d[j]=std::max(d[j],e[j]);\n      \
    \  l=r;}\n    return d.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstGenreShoppingReward.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstGenreShoppingReward.hpp
layout: document
title: "\u5404\u30B8\u30E3\u30F3\u30EB\u306E\u521D\u8CFC\u5165\u306B\u52A0\u70B9\u304C\
  \u3042\u308B\u8CB7\u3044\u7269\u306E\u6E80\u8DB3\u5EA6\u3092\u6700\u5927\u306B\u3059\
  \u308B"
---

商品には価格、満足度、ジャンルがあり、予算内で各商品を1回まで買える。購入した各ジャンルについて一度ずつ共通ボーナス $K$ を得る。 得られる最大満足度を求める。

## API

`first_genre_shopping_reward(items,budget,bonus)`。商品は `GenrePurchase{price,value,genre}`。予算100万以下、品数100万以下、価格は正。

~~~cpp
#include "daily/algorithm/FirstGenreShoppingReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<GenrePurchase> x{ {2,2,1},{2,3,1},{2,1,2} }; assert(first_genre_shopping_reward(x,4,4)==12);
}
~~~

## 正当性と計算量

同ジャンルをまとめ、ジャンル開始時の表を $D$、このジャンルを既に購入した表を $E$ とする。各商品の採用は初回なら $D$ に価値とボーナス、それ以外は $E$ に価値だけを足す。予算を降順に走査するので同じ商品を2度選ばない。ジャンル終了時に両方の最大を次の表とする。

商品数 $N$・予算 $B$ に対し時間 $O(N\log N+NB)$、空間 $O(N+B)$。
