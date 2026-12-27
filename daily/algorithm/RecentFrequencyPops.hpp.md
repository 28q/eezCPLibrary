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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecentFrequencyPops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecentFrequencyPops.hpp
  bundledCode: "#line 2 \"daily/algorithm/RecentFrequencyPops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RecentFrequencyPops.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass RecentFrequencyPops{\n    using V=std::int32_t;std::map<V,std::size_t>\
    \ f_;std::vector<std::vector<V>> layer_;std::size_t n_=0;\npublic:\n    std::size_t\
    \ size()const{return n_;}\n    std::size_t peak_frequency()const{return layer_.size();}\n\
    \    void push(V x){auto k=++f_[x];if(k>layer_.size())layer_.emplace_back();layer_[k-1].push_back(x);++n_;}\n\
    \    std::optional<V> pop(){if(layer_.empty())return std::nullopt;auto x=layer_.back().back();layer_.back().pop_back();if(layer_.back().empty())layer_.pop_back();\n\
    \        auto i=f_.find(x);if(!--i->second)f_.erase(i);--n_;return x;}\n};\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecentFrequencyPops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecentFrequencyPops.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass RecentFrequencyPops{\n    using V=std::int32_t;std::map<V,std::size_t>\
    \ f_;std::vector<std::vector<V>> layer_;std::size_t n_=0;\npublic:\n    std::size_t\
    \ size()const{return n_;}\n    std::size_t peak_frequency()const{return layer_.size();}\n\
    \    void push(V x){auto k=++f_[x];if(k>layer_.size())layer_.emplace_back();layer_[k-1].push_back(x);++n_;}\n\
    \    std::optional<V> pop(){if(layer_.empty())return std::nullopt;auto x=layer_.back().back();layer_.back().pop_back();if(layer_.back().empty())layer_.pop_back();\n\
    \        auto i=f_.find(x);if(!--i->second)f_.erase(i);--n_;return x;}\n};\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecentFrequencyPops.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecentFrequencyPops.hpp
layout: document
title: "\u6700\u591A\u983B\u5EA6\u306E\u4E2D\u3067\u6700\u3082\u65B0\u3057\u304F\u7A4D\
  \u3093\u3060\u5024\u3092\u53D6\u308A\u51FA\u3059"
---

品を一つ挿入する操作と、最多出現の品を一つ取り出す操作を行う。同頻度の値が複数なら現在残る挿入の時刻が最も新しいものを優先する。 取り出した品と、現在の最大出現回数を返す。

## API

`RecentFrequencyPops` の `push(value), pop(), peak_frequency(), size()`。値は符号付き32ビット、空での pop は `nullopt`。

~~~cpp
#include "daily/algorithm/RecentFrequencyPops.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecentFrequencyPops f; for(auto x:{5,7,5,7,4,5})f.push(x); assert(f.pop()==5 && f.pop()==7 && f.pop()==5);
}
~~~

## 正当性と計算量

挿入でその値が頻度 $f$ に達した時刻を、第 $f$ 層の末尾に積む。削除は最多層の末尾を消して頻度を戻す。下の層には最後にその頻度に達した順番が残っている。空になった最上層は取り除くので、常に同点時刻を含む順位が復元される。

異なる値 $D$・現在の要素数 $N$ として挿入・除去は償却 $O(\log(D+2))$、照会 $O(1)$。記憶容量は過去最大要素数まで。
