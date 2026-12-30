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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardColorPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardColorPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/WildcardColorPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardColorPairs.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t,std::size_t>> wildcard_color_pairs(std::span<const\
    \ std::optional<std::uint32_t>> left,std::span<const std::optional<std::uint32_t>>\
    \ right){\n    using V=std::vector<std::size_t>;V wild_l,wild_r,extra_l,extra_r;\n\
    \    std::map<std::uint32_t,V> by_color;\n    for(std::size_t i=0;i<left.size();++i)if(left[i])by_color[*left[i]].push_back(i);else\
    \ wild_l.push_back(i);\n    std::vector<std::pair<std::size_t,std::size_t>> pairs;\n\
    \    for(std::size_t j=0;j<right.size();++j){\n        if(!right[j]){wild_r.push_back(j);continue;}\n\
    \        auto it=by_color.find(*right[j]);\n        if(it!=by_color.end()&&!it->second.empty()){pairs.emplace_back(it->second.back(),j);it->second.pop_back();}\n\
    \        else extra_r.push_back(j);\n    }\n    for(auto& entry:by_color)extra_l.insert(extra_l.end(),entry.second.begin(),entry.second.end());\n\
    \    auto take=[&](V& x,V& y){while(!x.empty()&&!y.empty()){pairs.emplace_back(x.back(),y.back());x.pop_back();y.pop_back();}};\n\
    \    take(wild_l,extra_r);take(extra_l,wild_r);take(wild_l,wild_r);return pairs;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardColorPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardColorPairs.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t,std::size_t>> wildcard_color_pairs(std::span<const\
    \ std::optional<std::uint32_t>> left,std::span<const std::optional<std::uint32_t>>\
    \ right){\n    using V=std::vector<std::size_t>;V wild_l,wild_r,extra_l,extra_r;\n\
    \    std::map<std::uint32_t,V> by_color;\n    for(std::size_t i=0;i<left.size();++i)if(left[i])by_color[*left[i]].push_back(i);else\
    \ wild_l.push_back(i);\n    std::vector<std::pair<std::size_t,std::size_t>> pairs;\n\
    \    for(std::size_t j=0;j<right.size();++j){\n        if(!right[j]){wild_r.push_back(j);continue;}\n\
    \        auto it=by_color.find(*right[j]);\n        if(it!=by_color.end()&&!it->second.empty()){pairs.emplace_back(it->second.back(),j);it->second.pop_back();}\n\
    \        else extra_r.push_back(j);\n    }\n    for(auto& entry:by_color)extra_l.insert(extra_l.end(),entry.second.begin(),entry.second.end());\n\
    \    auto take=[&](V& x,V& y){while(!x.empty()&&!y.empty()){pairs.emplace_back(x.back(),y.back());x.pop_back();y.pop_back();}};\n\
    \    take(wild_l,extra_r);take(extra_l,wild_r);take(wild_l,wild_r);return pairs;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WildcardColorPairs.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WildcardColorPairs.hpp
layout: document
title: "\u4EFB\u610F\u30E9\u30D9\u30EB\u306B\u4E00\u81F4\u3059\u308B\u8981\u7D20\u3092\
  \u542B\u3080\u4E8C\u96C6\u5408\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
---

左と右から一品ずつ使う。通常は同じ色だけ組めるが、無色の品はどの色・無色ともペアにできる。各品は一度しか使えない。 作れる最大個数のペアを元添字で返す。

## API

`wildcard_color_pairs(left,right)`。各要素は `optional<uint32_t>` で、`nullopt` はワイルドカード。出力は0始まりの左・右添字対。

~~~cpp
#include "daily/algorithm/WildcardColorPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using C=std::optional<std::uint32_t>;
    std::vector<C> l{1,std::nullopt,2},r{2,3,std::nullopt};
    assert(wildcard_color_pairs(l,r).size()==3);
}
~~~

## 正当性と計算量

まず普通色同士の同色を最大限組む。この二品が別々に無色と組んでいた場合、二つの無色同士を組めば個数を保って同色ペアを作れる。以後は異なる側に同じ普通色はない。無色と相手側の普通色を優先して組み、最後に残る無色同士を組めば最大。

両袋の合計個数 $N$、色数 $D$ に対し時間 $O(N\log(D+2))$、追加空間 $O(N)$。
