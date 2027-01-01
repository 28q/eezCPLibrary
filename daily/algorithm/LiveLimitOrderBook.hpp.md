---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LiveLimitOrderBook.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LiveLimitOrderBook.hpp
  bundledCode: "#line 2 \"daily/algorithm/LiveLimitOrderBook.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LiveLimitOrderBook.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <iterator>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass LiveLimitOrderBook{\n    using W=std::uint32_t;using\
    \ U=std::uint64_t;std::map<W,U> buys_,sells_;U total_=0;\npublic:\n    enum class\
    \ Side{buy,sell};\n    U outstanding()const{return total_;}\n    std::optional<W>\
    \ best_bid()const{if(buys_.empty())return std::nullopt;return buys_.rbegin()->first;}\n\
    \    std::optional<W> best_ask()const{if(sells_.empty())return std::nullopt;return\
    \ sells_.begin()->first;}\n    U submit(Side side,W price,U amount){\n       \
    \ if(amount>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    order volume\");\n        U left=amount;\n        auto consume=[&](auto&book,auto\
    \ it){auto k=std::min(left,it->second);left-=k;total_-=k;it->second-=k;if(!it->second)book.erase(it);};\n\
    \        if(side==Side::buy){while(left&&!sells_.empty()&&sells_.begin()->first<=price)consume(sells_,sells_.begin());if(left)buys_[price]+=left;}\n\
    \        else{while(left&&!buys_.empty()&&buys_.rbegin()->first>=price)consume(buys_,std::prev(buys_.end()));if(left)sells_[price]+=left;}total_+=left;return\
    \ amount-left;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LiveLimitOrderBook.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LiveLimitOrderBook.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <iterator>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass LiveLimitOrderBook{\n    using W=std::uint32_t;using\
    \ U=std::uint64_t;std::map<W,U> buys_,sells_;U total_=0;\npublic:\n    enum class\
    \ Side{buy,sell};\n    U outstanding()const{return total_;}\n    std::optional<W>\
    \ best_bid()const{if(buys_.empty())return std::nullopt;return buys_.rbegin()->first;}\n\
    \    std::optional<W> best_ask()const{if(sells_.empty())return std::nullopt;return\
    \ sells_.begin()->first;}\n    U submit(Side side,W price,U amount){\n       \
    \ if(amount>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    order volume\");\n        U left=amount;\n        auto consume=[&](auto&book,auto\
    \ it){auto k=std::min(left,it->second);left-=k;total_-=k;it->second-=k;if(!it->second)book.erase(it);};\n\
    \        if(side==Side::buy){while(left&&!sells_.empty()&&sells_.begin()->first<=price)consume(sells_,sells_.begin());if(left)buys_[price]+=left;}\n\
    \        else{while(left&&!buys_.empty()&&buys_.rbegin()->first>=price)consume(buys_,std::prev(buys_.end()));if(left)sells_[price]+=left;}total_+=left;return\
    \ amount-left;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LiveLimitOrderBook.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LiveLimitOrderBook.hpp
layout: document
title: "\u6307\u5024\u3068\u6570\u91CF\u306E\u5236\u7D04\u4ED8\u304D\u52D5\u7684\u6CE8\
  \u6587\u30DE\u30C3\u30C1\u30F3\u30B0"
---

売り・買い・指値・数量を持つ注文が一つずつ到着する。買いは指値以下の最安売り、売りは指値以上の最高買いと、双方の残量の小さい方だけ約定する。 各注文の成立数量、残りの注文総量と最良気配を求める。

## API

`LiveLimitOrderBook` の `submit(side,price,amount)` は当該注文の成立数量を返す。`outstanding(), best_bid(), best_ask()` を提供。全数量は64ビット。板は価格別に集約し、同一値段の注文者を区別しない。更新前残量と新規量の和は64ビット以下。

~~~cpp
#include "daily/algorithm/LiveLimitOrderBook.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LiveLimitOrderBook b; using S=LiveLimitOrderBook::Side; b.submit(S::sell,6,4); assert(b.submit(S::buy,7,3)==3 && b.outstanding()==1 && b.best_ask()==6);
}
~~~

## 正当性と計算量

約定可能な最良価格から在庫を減らす。最良価格ですら指値外なら他の価格でも不可能。未成立分を同側の価格に加える。注文ごとに部分約定は高々1回、完全約定した価格の削除回数は追加回数以下。

注文数 $Q$ に対し全処理 $O(Q\log Q)$、空間 $O(Q)$。最良気配・残量は $O(1)$。
