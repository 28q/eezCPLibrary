---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ShoppingOfferBaskets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShoppingOfferBaskets.hpp
  bundledCode: "#line 2 \"daily/algorithm/ShoppingOfferBaskets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShoppingOfferBaskets.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BasketOffer{std::vector<std::uint32_t> quantities;std::uint32_t\
    \ price;};\ninline std::uint64_t shopping_offer_baskets(std::span<const std::uint32_t>\
    \ unit,std::span<const std::uint32_t> needs,std::span<const BasketOffer> offers,std::size_t\
    \ state_limit=2000000){\n    using U=std::uint64_t;if(unit.size()!=needs.size())throw\
    \ std::invalid_argument(\"price and need dimensions\");if(!state_limit)throw std::length_error(\"\
    state limit\");\n    auto n=needs.size();std::vector<std::size_t> stride(n);U\
    \ states=1;for(std::size_t i=0;i<n;++i){stride[i]=std::size_t(states);U radix=U(needs[i])+1;if(radix>std::min<U>(state_limit,std::numeric_limits<std::uint32_t>::max())/states)throw\
    \ std::length_error(\"purchase states\");states*=radix;}\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ valid;for(std::size_t o=0;o<offers.size();++o){auto const& v=offers[o].quantities;if(v.size()!=n)throw\
    \ std::invalid_argument(\"offer dimensions\");bool ok=true;std::size_t offset=0;\n\
    \        for(std::size_t i=0;i<n;++i){if(v[i]>needs[i]){ok=false;break;}offset+=stride[i]*v[i];}if(ok&&offset)valid.emplace_back(o,offset);}\n\
    \    std::vector<U> dp(states);std::vector<std::uint32_t> q(n);for(std::size_t\
    \ s=1;s<states;++s){U price=0;for(std::size_t i=0;i<n;++i){q[i]=std::uint32_t(s/stride[i]%(U(needs[i])+1));price+=U(q[i])*unit[i];}\n\
    \        for(auto [j,offset]:valid){bool fits=true;for(std::size_t i=0;i<n;++i)if(q[i]<offers[j].quantities[i]){fits=false;break;}if(fits)price=std::min(price,dp[s-offset]+offers[j].price);}dp[s]=price;}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShoppingOfferBaskets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ShoppingOfferBaskets.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BasketOffer{std::vector<std::uint32_t> quantities;std::uint32_t\
    \ price;};\ninline std::uint64_t shopping_offer_baskets(std::span<const std::uint32_t>\
    \ unit,std::span<const std::uint32_t> needs,std::span<const BasketOffer> offers,std::size_t\
    \ state_limit=2000000){\n    using U=std::uint64_t;if(unit.size()!=needs.size())throw\
    \ std::invalid_argument(\"price and need dimensions\");if(!state_limit)throw std::length_error(\"\
    state limit\");\n    auto n=needs.size();std::vector<std::size_t> stride(n);U\
    \ states=1;for(std::size_t i=0;i<n;++i){stride[i]=std::size_t(states);U radix=U(needs[i])+1;if(radix>std::min<U>(state_limit,std::numeric_limits<std::uint32_t>::max())/states)throw\
    \ std::length_error(\"purchase states\");states*=radix;}\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ valid;for(std::size_t o=0;o<offers.size();++o){auto const& v=offers[o].quantities;if(v.size()!=n)throw\
    \ std::invalid_argument(\"offer dimensions\");bool ok=true;std::size_t offset=0;\n\
    \        for(std::size_t i=0;i<n;++i){if(v[i]>needs[i]){ok=false;break;}offset+=stride[i]*v[i];}if(ok&&offset)valid.emplace_back(o,offset);}\n\
    \    std::vector<U> dp(states);std::vector<std::uint32_t> q(n);for(std::size_t\
    \ s=1;s<states;++s){U price=0;for(std::size_t i=0;i<n;++i){q[i]=std::uint32_t(s/stride[i]%(U(needs[i])+1));price+=U(q[i])*unit[i];}\n\
    \        for(auto [j,offset]:valid){bool fits=true;for(std::size_t i=0;i<n;++i)if(q[i]<offers[j].quantities[i]){fits=false;break;}if(fits)price=std::min(price,dp[s-offset]+offers[j].price);}dp[s]=price;}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ShoppingOfferBaskets.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ShoppingOfferBaskets.hpp
layout: document
title: "\u6210\u5206\u5225\u76EE\u6A19\u91CF\u306B\u4E00\u81F4\u3055\u305B\u308B\u7121\
  \u5236\u9650\u30D9\u30AF\u30C8\u30EB\u9078\u629E\u306E\u6700\u5C0F\u8CBB\u7528"
---

商品には定価がある。同時に決まった個数ずつをまとめて買える詰め合わせが複数あり、どれも何度でも使える。指定数を超えて買うことはできない。 全商品の必要数ちょうどをそろえる最少費用を求める。

## API

`shopping_offer_baskets(unit,needs,offers,state_limit=2000000)`。価格・個数は非負32ビット。各 `BasketOffer{quantities,price}` の次元は商品数と同一。状態数上限超は `length_error`。

~~~cpp
#include "daily/algorithm/ShoppingOfferBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> price{2,5},need{3,2}; std::vector<BasketOffer> o{ { {3,0},5},{ {1,2},10} }; assert(shopping_offer_baskets(price,need,o)==14);
}
~~~

## 正当性と計算量

購入個数の各成分を基数 $need_i+1$ として一つの添字にまとめる。各状態の定価購入費を初期値とし、どの数量も超さない詰め合わせを一つ引いた状態から緩和する。少なくとも一品を含む詰め合わせなら前状態の添字が小さく、何度使う場合も昇順DPで計算できる。

商品数 $D$、詰め合わせ数 $F$、状態数 $S=\prod_i(need_i+1)$ に対し時間 $O((D+1)(F+1)S)$、補助空間 $O(S+D+F)$。
