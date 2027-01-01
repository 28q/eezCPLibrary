---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCashMachine.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCashMachine.hpp
  bundledCode: "#line 2 \"daily/algorithm/GreedyCashMachine.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCashMachine.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass GreedyCashMachine{\n    using\
    \ U=std::uint64_t;std::vector<U> den_,stock_;\npublic:\n    explicit GreedyCashMachine(std::vector<U>\
    \ denominations):den_(std::move(denominations)),stock_(den_.size()){\n       \
    \ for(std::size_t i=0;i<den_.size();++i)if(!den_[i]||(i&&den_[i-1]>=den_[i]))throw\
    \ std::invalid_argument(\"increasing positive denominations\");}\n    const std::vector<U>&\
    \ stock()const{return stock_;}\n    void deposit(std::span<const U> n){if(n.size()!=den_.size())throw\
    \ std::invalid_argument(\"stock width\");\n        for(std::size_t i=0;i<n.size();++i)if(n[i]>std::numeric_limits<U>::max()-stock_[i])throw\
    \ std::overflow_error(\"stock\");\n        for(std::size_t i=0;i<n.size();++i)stock_[i]+=n[i];}\n\
    \    std::optional<std::vector<U>> withdraw(U amount){std::vector<U> use(den_.size());for(auto\
    \ i=use.size();i-->0;){use[i]=std::min(stock_[i],amount/den_[i]);amount-=use[i]*den_[i];}\n\
    \        if(amount)return std::nullopt;\n        for(std::size_t i=0;i<use.size();++i)stock_[i]-=use[i];\n\
    \        return use;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCashMachine.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCashMachine.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass GreedyCashMachine{\n    using\
    \ U=std::uint64_t;std::vector<U> den_,stock_;\npublic:\n    explicit GreedyCashMachine(std::vector<U>\
    \ denominations):den_(std::move(denominations)),stock_(den_.size()){\n       \
    \ for(std::size_t i=0;i<den_.size();++i)if(!den_[i]||(i&&den_[i-1]>=den_[i]))throw\
    \ std::invalid_argument(\"increasing positive denominations\");}\n    const std::vector<U>&\
    \ stock()const{return stock_;}\n    void deposit(std::span<const U> n){if(n.size()!=den_.size())throw\
    \ std::invalid_argument(\"stock width\");\n        for(std::size_t i=0;i<n.size();++i)if(n[i]>std::numeric_limits<U>::max()-stock_[i])throw\
    \ std::overflow_error(\"stock\");\n        for(std::size_t i=0;i<n.size();++i)stock_[i]+=n[i];}\n\
    \    std::optional<std::vector<U>> withdraw(U amount){std::vector<U> use(den_.size());for(auto\
    \ i=use.size();i-->0;){use[i]=std::min(stock_[i],amount/den_[i]);amount-=use[i]*den_[i];}\n\
    \        if(amount)return std::nullopt;\n        for(std::size_t i=0;i<use.size();++i)stock_[i]-=use[i];\n\
    \        return use;}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GreedyCashMachine.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GreedyCashMachine.hpp
layout: document
title: "\u9AD8\u984D\u9762\u512A\u5148\u3067\u5F15\u51FA\u3057\u3001\u7AEF\u6570\u304C\
  \u6B8B\u308C\u3070\u5728\u5EAB\u3092\u5909\u66F4\u3057\u306A\u3044\u5238\u58F2\u6A5F\
  \u3092\u6271\u3046"
---

額面ごとに紙幣の枚数を預け入れられる。引出しは高額面から残額以下の最大枚数を使う規則に従い、後戻りしない。 各引出しの採用枚数を返し、失敗時は全在庫をそのまま保つ。

## API

`GreedyCashMachine(denominations)` は狭義昇順の正額面を受ける。`deposit(counts)`、`withdraw(amount)`、`stock()`。金額・枚数は非負64ビット。

~~~cpp
#include "daily/algorithm/GreedyCashMachine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    GreedyCashMachine m({3,4}); std::vector<std::uint64_t> s{2,1}; m.deposit(s); assert(!m.withdraw(6) && m.stock()==s && m.withdraw(4));
}
~~~

## 正当性と計算量

残高を仮に減らすのではなく、額面の大きい順に $\min(在庫,\lfloor 残額/額面\rfloor)$ 枚を一時配列に記録する。残額が0である場合だけ全在庫に反映する。この規則は最適な釣銭探索とは異なり、別の組合せで払えても失敗しうる。

額面数 $D$ に対して預入・引出しは時間 $O(D)$、在庫と仮計画の空間 $O(D)$。
