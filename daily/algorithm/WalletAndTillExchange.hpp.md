---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WalletAndTillExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalletAndTillExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/WalletAndTillExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WalletAndTillExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint32_t>>\
    \ wallet_till_exchange(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ wallet,std::span<const std::uint32_t> till,std::uint32_t price,std::uint32_t\
    \ budget=2000000){\n    using L=std::uint64_t;using U=std::uint32_t;L sum=0;for(auto\
    \ [v,c]:wallet){if(!v)throw std::invalid_argument(\"wallet denomination\");auto\
    \ value=L(v)*c;if(value>budget-sum)throw std::length_error(\"wallet DP budget\"\
    );sum+=value;}\n    for(auto v:till)if(!v)throw std::invalid_argument(\"till denomination\"\
    );\n    if(price>sum)return std::nullopt;\n    constexpr L inf=std::numeric_limits<L>::max()/4;\n\
    \    if(sum>=std::vector<L>().max_size())throw std::length_error(\"wallet array\"\
    );\n    std::vector<L> paid(std::size_t(sum)+1,inf),back(std::size_t(sum-price)+1,inf);paid[0]=0;back[0]=0;\n\
    \    for(auto [v,c]:wallet)for(L size=1;c;size*=2){\n        auto batch=std::min<L>(size,c);c-=U(batch);L\
    \ delta=batch*v;\n        for(L x=sum;x>=delta;--x)paid[x]=std::min(paid[x],paid[x-delta]+batch);\n\
    \    }\n    for(auto v:till)for(L x=v;x<back.size();++x)back[x]=std::min(back[x],back[x-v]+1);\n\
    \    std::optional<std::pair<L,U>> best;\n    for(L x=price;x<=sum;++x)if(paid[x]<inf\
    \ && back[x-price]<inf){auto p=std::pair{paid[x]+back[x-price],U(x)};if(!best||p<*best)best=p;}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalletAndTillExchange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WalletAndTillExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint32_t>>\
    \ wallet_till_exchange(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ wallet,std::span<const std::uint32_t> till,std::uint32_t price,std::uint32_t\
    \ budget=2000000){\n    using L=std::uint64_t;using U=std::uint32_t;L sum=0;for(auto\
    \ [v,c]:wallet){if(!v)throw std::invalid_argument(\"wallet denomination\");auto\
    \ value=L(v)*c;if(value>budget-sum)throw std::length_error(\"wallet DP budget\"\
    );sum+=value;}\n    for(auto v:till)if(!v)throw std::invalid_argument(\"till denomination\"\
    );\n    if(price>sum)return std::nullopt;\n    constexpr L inf=std::numeric_limits<L>::max()/4;\n\
    \    if(sum>=std::vector<L>().max_size())throw std::length_error(\"wallet array\"\
    );\n    std::vector<L> paid(std::size_t(sum)+1,inf),back(std::size_t(sum-price)+1,inf);paid[0]=0;back[0]=0;\n\
    \    for(auto [v,c]:wallet)for(L size=1;c;size*=2){\n        auto batch=std::min<L>(size,c);c-=U(batch);L\
    \ delta=batch*v;\n        for(L x=sum;x>=delta;--x)paid[x]=std::min(paid[x],paid[x-delta]+batch);\n\
    \    }\n    for(auto v:till)for(L x=v;x<back.size();++x)back[x]=std::min(back[x],back[x-v]+1);\n\
    \    std::optional<std::pair<L,U>> best;\n    for(L x=price;x<=sum;++x)if(paid[x]<inf\
    \ && back[x-price]<inf){auto p=std::pair{paid[x]+back[x-price],U(x)};if(!best||p<*best)best=p;}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WalletAndTillExchange.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WalletAndTillExchange.hpp
layout: document
title: "\u6709\u9650\u306E\u8CA1\u5E03\u304B\u3089\u652F\u6255\u3044\u3001\u91E3\u92AD\
  \u3082\u542B\u3081\u305F\u53D7\u6E21\u679A\u6570\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

客の額面別在庫と店が無制限に使える釣銭の額面が与えられる。買物額より多く渡しても、差額をすべて釣銭で受け取ればよい。 受け渡す総枚数の最小値と最適な支払額を求める。

## API

`wallet_till_exchange(wallet,till,price,budget=2000000)` の財布要素は `(額面,枚数)`。結果は `optional<(総枚数,支払額)>`。正額面のみ。財布の総額がDP上限を超える場合は不可能とせず `length_error`。

~~~cpp
#include "daily/algorithm/WalletAndTillExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> wallet{ {10,1} }; std::vector<std::uint32_t> till{1,2};
    auto p=wallet_till_exchange(wallet,till,8); assert(p && p->first==2 && p->second==10);
}
~~~

## 正当性と計算量

財布側は金額ちょうどを作る最少枚数を、各額面の在庫数を二進分割して 0/1 DP する。釣銭側は額面無制限の最少枚数 DP。すべての支払額 $w$ を試して財布での $w$ と店での $w-price$ の最少枚数を足すと、独立な二側の最適値になる。

財布総額 $S$・釣銭種類数 $D$・在庫数 $c_i$ に対し時間 $O((S+1)(D+\sum_i\log(c_i+2)))$、空間 $O(S+1)$。
