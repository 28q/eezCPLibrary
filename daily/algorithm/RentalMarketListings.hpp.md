---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RentalMarketListings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalMarketListings.hpp
  bundledCode: "#line 2 \"daily/algorithm/RentalMarketListings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RentalMarketListings.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RentalMarketListings{\n   \
    \ using V=std::uint32_t;using P=std::pair<V,V>;\n    std::map<P,V> price_;std::map<V,std::set<P>>\
    \ free_;std::set<std::tuple<V,V,V>> out_;\npublic:\n    explicit RentalMarketListings(std::span<const\
    \ std::array<V,3>> entries){for(auto [s,m,p]:entries){if(!price_.emplace(P{s,m},p).second)throw\
    \ std::invalid_argument(\"duplicate shop/movie\");free_[m].emplace(p,s);}}\n \
    \   bool rent(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return false;auto\
    \ p=it->second;if(!free_.at(m).erase({p,s}))return false;out_.emplace(p,s,m);return\
    \ true;}\n    bool drop(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return\
    \ false;auto p=it->second;if(!out_.erase({p,s,m}))return false;free_.at(m).emplace(p,s);return\
    \ true;}\n    std::vector<V> available(V m,std::size_t k=5)const{std::vector<V>x;auto\
    \ it=free_.find(m);if(it!=free_.end())for(auto [p,s]:it->second){if(x.size()==k)break;x.push_back(s);}return\
    \ x;}\n    std::vector<P> rented(std::size_t k=5)const{std::vector<P>x;for(auto\
    \ [p,s,m]:out_){if(x.size()==k)break;x.emplace_back(s,m);}return x;}\n};\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalMarketListings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RentalMarketListings.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RentalMarketListings{\n   \
    \ using V=std::uint32_t;using P=std::pair<V,V>;\n    std::map<P,V> price_;std::map<V,std::set<P>>\
    \ free_;std::set<std::tuple<V,V,V>> out_;\npublic:\n    explicit RentalMarketListings(std::span<const\
    \ std::array<V,3>> entries){for(auto [s,m,p]:entries){if(!price_.emplace(P{s,m},p).second)throw\
    \ std::invalid_argument(\"duplicate shop/movie\");free_[m].emplace(p,s);}}\n \
    \   bool rent(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return false;auto\
    \ p=it->second;if(!free_.at(m).erase({p,s}))return false;out_.emplace(p,s,m);return\
    \ true;}\n    bool drop(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return\
    \ false;auto p=it->second;if(!out_.erase({p,s,m}))return false;free_.at(m).emplace(p,s);return\
    \ true;}\n    std::vector<V> available(V m,std::size_t k=5)const{std::vector<V>x;auto\
    \ it=free_.find(m);if(it!=free_.end())for(auto [p,s]:it->second){if(x.size()==k)break;x.push_back(s);}return\
    \ x;}\n    std::vector<P> rented(std::size_t k=5)const{std::vector<P>x;for(auto\
    \ [p,s,m]:out_){if(x.size()==k)break;x.emplace_back(s,m);}return x;}\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RentalMarketListings.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RentalMarketListings.hpp
layout: document
title: "\u8CB8\u51FA\u30FB\u8FD4\u54C1\u3057\u306A\u304C\u3089\u3001\u4F5C\u54C1\u5225\
  \u306E\u5728\u5EAB\u3068\u5168\u8CB8\u51FA\u4E2D\u306E\u660E\u7D30\u3092\u4FA1\u683C\
  \u9806\u306B\u53D6\u5F97\u3059\u308B"
---

店舗・作品の組ごとに一個の在庫と固定価格がある。貸出・返品があり、作品別の貸出可能店と、全作品を通じた貸出中の明細が必要になる。 各時点で価格・店舗番号・作品番号を優先した上位結果を返す。

## API

`RentalMarketListings(entries)` に `{shop,movie,price}` を渡す。`rent,drop` は状態変更できたときtrue。`available(movie,k=5),rented(k=5)` は上位 $k$ 件。

~~~cpp
#include "daily/algorithm/RentalMarketListings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {0,1,6},{1,1,4} }; RentalMarketListings r(a); assert(r.available(1)[0]==1 && r.rent(1,1) && r.rented()[0].first==1 && r.drop(1,1));
}
~~~

## 正当性と計算量

未貸出在庫は作品ごとに (価格,店舗) の順序集合に、貸出中は全作品をまとめて (価格,店舗,作品) の順序集合に持つ。一件を貸出・返却する際は、一方から取り除きもう一方の正しい位置へ挿入する。

在庫数 $N$ に対し構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(\log N+k)$、空間 $O(N)$。
