---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RentOrSellYield.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentOrSellYield.hpp
  bundledCode: "#line 2 \"daily/algorithm/RentOrSellYield.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RentOrSellYield.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct YieldBid { std::uint32_t units,price; };\ninline\
    \ std::uint64_t maximum_rent_or_sell(std::span<const std::uint32_t> yields,std::span<const\
    \ YieldBid> bids,std::span<const std::uint32_t> rents){\n    using U=std::uint64_t;\
    \ const auto size_limit=std::numeric_limits<std::uint32_t>::max();\n    if(yields.size()>size_limit||bids.size()>size_limit||rents.size()>=size_limit)throw\
    \ std::length_error(\"too many offers\");\n    std::vector<std::uint32_t> y(yields.begin(),yields.end()),r(rents.begin(),rents.end());\n\
    \    std::vector<YieldBid> b(bids.begin(),bids.end());\n    std::sort(y.begin(),y.end(),std::greater<>{});std::sort(r.begin(),r.end(),std::greater<>{});\n\
    \    std::sort(b.begin(),b.end(),[](auto x,auto z){return x.price>z.price;});\n\
    \    std::vector<U> prefix(r.size()+1);for(std::size_t i=0;i<r.size();++i)prefix[i+1]=prefix[i]+r[i];\n\
    \    U ans=prefix[std::min(y.size(),r.size())],revenue=0;std::size_t p=0;\n  \
    \  auto plus=[](U x,U z){if(x>std::numeric_limits<U>::max()-z)throw std::overflow_error(\"\
    rent or sale revenue\");return x+z;};\n    for(std::size_t i=0;i<y.size();++i){\n\
    \        auto extra=y[i];\n        while(extra && p<b.size()){\n            auto\
    \ q=std::min(extra,b[p].units);revenue=plus(revenue,U(q)*b[p].price);\n      \
    \      extra-=q;b[p].units-=q;if(!b[p].units)++p;\n        }\n        ans=std::max(ans,plus(revenue,prefix[std::min(y.size()-i-1,r.size())]));\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentOrSellYield.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RentOrSellYield.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct YieldBid { std::uint32_t units,price; };\ninline\
    \ std::uint64_t maximum_rent_or_sell(std::span<const std::uint32_t> yields,std::span<const\
    \ YieldBid> bids,std::span<const std::uint32_t> rents){\n    using U=std::uint64_t;\
    \ const auto size_limit=std::numeric_limits<std::uint32_t>::max();\n    if(yields.size()>size_limit||bids.size()>size_limit||rents.size()>=size_limit)throw\
    \ std::length_error(\"too many offers\");\n    std::vector<std::uint32_t> y(yields.begin(),yields.end()),r(rents.begin(),rents.end());\n\
    \    std::vector<YieldBid> b(bids.begin(),bids.end());\n    std::sort(y.begin(),y.end(),std::greater<>{});std::sort(r.begin(),r.end(),std::greater<>{});\n\
    \    std::sort(b.begin(),b.end(),[](auto x,auto z){return x.price>z.price;});\n\
    \    std::vector<U> prefix(r.size()+1);for(std::size_t i=0;i<r.size();++i)prefix[i+1]=prefix[i]+r[i];\n\
    \    U ans=prefix[std::min(y.size(),r.size())],revenue=0;std::size_t p=0;\n  \
    \  auto plus=[](U x,U z){if(x>std::numeric_limits<U>::max()-z)throw std::overflow_error(\"\
    rent or sale revenue\");return x+z;};\n    for(std::size_t i=0;i<y.size();++i){\n\
    \        auto extra=y[i];\n        while(extra && p<b.size()){\n            auto\
    \ q=std::min(extra,b[p].units);revenue=plus(revenue,U(q)*b[p].price);\n      \
    \      extra-=q;b[p].units-=q;if(!b[p].units)++p;\n        }\n        ans=std::max(ans,plus(revenue,prefix[std::min(y.size()-i-1,r.size())]));\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RentOrSellYield.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RentOrSellYield.hpp
layout: document
title: "\u8A2D\u5099\u3092\u8CC3\u8CB8\u306B\u56DE\u3059\u304B\u751F\u7523\u7269\u3092\
  \u6709\u9650\u306E\u6CE8\u6587\u306B\u58F2\u308B"
---

設備ごとに非負生産量があり、設備をまるごと貸すと一つの賃貸オファーの代金を得る。貸さなかった全設備の生産物は、単価と最大数量のある買い注文に分けて販売できる。 賃貸料と売上の総和の最大値を求める。

## API

`maximum_rent_or_sell(yields,bids,rents)`。各 `YieldBid{units,price}` は32ビット数量と単価、設備・賃貸も各32ビット。各配列長は32ビット以内。最適値が64ビットを超える場合のみ `overflow_error`。部分的販売、売れ残り、賃貸しない選択を許す。

~~~cpp
#include "daily/algorithm/RentOrSellYield.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> yields{5,1},rents{6};
    std::vector<YieldBid> bids{ {5,2} };
    assert(maximum_rent_or_sell(yields,bids,rents)==16);
}
~~~

## 正当性と計算量

生産する台数 $i$ を決めると、生産量最大の $i$ 台を選んで損しない。余りの設備は高額の賃貸から選ぶ。販売は高単価から在庫を使い、$i$ が増えるたび追加生産分だけを現在の注文に流せばよい。

設備・注文・賃貸の合計数 $S$ に対し時間 $O(S\log S)$、追加空間 $O(S)$。
