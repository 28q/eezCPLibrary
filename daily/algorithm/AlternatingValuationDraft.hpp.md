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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingValuationDraft.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingValuationDraft.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingValuationDraft.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingValuationDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DraftValuations {std::uint32_t first,second;};\n\
    struct ValuationDraftPlan {std::int64_t score_difference=0;std::vector<std::size_t>\
    \ order;};\ninline ValuationDraftPlan alternating_valuation_draft(std::span<const\
    \ DraftValuations> items){\n    if(items.size()>UINT32_MAX)throw std::length_error(\"\
    too many items\");\n    ValuationDraftPlan p;p.order.resize(items.size());std::iota(p.order.begin(),p.order.end(),std::size_t{0});\n\
    \    auto val=[&](auto i){return std::uint64_t(items[i].first)+items[i].second;};\n\
    \    std::sort(p.order.begin(),p.order.end(),[&](auto i,auto j){return val(i)>val(j);});\n\
    \    for(std::size_t i=0;i<p.order.size();++i){auto x=items[p.order[i]];p.score_difference+=i%2?-std::int64_t(x.second):std::int64_t(x.first);}\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingValuationDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingValuationDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DraftValuations {std::uint32_t first,second;};\n\
    struct ValuationDraftPlan {std::int64_t score_difference=0;std::vector<std::size_t>\
    \ order;};\ninline ValuationDraftPlan alternating_valuation_draft(std::span<const\
    \ DraftValuations> items){\n    if(items.size()>UINT32_MAX)throw std::length_error(\"\
    too many items\");\n    ValuationDraftPlan p;p.order.resize(items.size());std::iota(p.order.begin(),p.order.end(),std::size_t{0});\n\
    \    auto val=[&](auto i){return std::uint64_t(items[i].first)+items[i].second;};\n\
    \    std::sort(p.order.begin(),p.order.end(),[&](auto i,auto j){return val(i)>val(j);});\n\
    \    for(std::size_t i=0;i<p.order.size();++i){auto x=items[p.order[i]];p.score_difference+=i%2?-std::int64_t(x.second):std::int64_t(x.first);}\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingValuationDraft.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingValuationDraft.hpp
layout: document
title: "\u8981\u7D20\u9078\u629E\u30B2\u30FC\u30E0\uFF08\u4E8C\u4EBA\u306E\u8A55\u4FA1\
  \u5024\u304C\u7570\u306A\u308B\u5834\u5408\u306E\u6700\u9069\u5F97\u70B9\u5DEE\uFF09"
---

各品につける二人の評価額が与えられる。交互に残る一品を選び、自分の評価額を得る。どちらも最終得点差を自分に有利にする。 先手得点から後手得点を引いた最適差と最適な取り順を求める。

## API

`alternating_valuation_draft(items)`。各 `DraftValuations{first,second}` は非負32ビット。返り値 `score_difference,order` の添字は0始まり。品数は32ビット範囲、同点順は任意。

~~~cpp
#include "daily/algorithm/AlternatingValuationDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<DraftValuations> v{ {8,10}, {5,1}, {1,2} };
    auto p=alternating_valuation_draft(v);
    assert(p.order.front()==0 && p.score_difference==8);
}
~~~

## 正当性と計算量

先手が取った集合を $A$ とすると差は $-\sum_i b_i+\sum_{i\in A}(a_i+b_i)$。二人の目標はこの共通優先値の総和を多く先手へ配ることと少なく配ることに置き換わる。どの手番でも最大の残り値を取って損しない。たとえば大きい品を相手に先取させる選択は、両者の取得の入替えで改善できる。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
