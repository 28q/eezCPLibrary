---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingOutputLeaders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingOutputLeaders.hpp
  bundledCode: "#line 2 \"daily/algorithm/ChangingOutputLeaders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingOutputLeaders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass ChangingOutputLeaders{\n    using W=std::int64_t;std::vector<W>\
    \ scores_;std::map<W,std::size_t> count_;\npublic:\n    ChangingOutputLeaders(std::size_t\
    \ n,W initial=0,bool static_baseline=false):scores_(n,initial){\n        if(static_baseline\
    \ && n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"score\
    \ count\");\n        if(n||static_baseline)count_[initial]=n+static_baseline;}\n\
    \    std::optional<W> top()const{if(count_.empty())return std::nullopt;return\
    \ count_.rbegin()->first;}\n    bool change(std::size_t person,W delta){if(person>=scores_.size())throw\
    \ std::out_of_range(\"person\");W old=scores_[person];\n        if((delta>0&&old>std::numeric_limits<W>::max()-delta)||(delta<0&&old<std::numeric_limits<W>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        auto [before,bn]=*count_.rbegin();auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);W now=old+delta;++count_[now];scores_[person]=now;auto\
    \ [after,an]=*count_.rbegin();\n        bool a=old==before,b=now==after;return\
    \ a!=b || (a&&b&&bn!=an);}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingOutputLeaders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingOutputLeaders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass ChangingOutputLeaders{\n    using W=std::int64_t;std::vector<W>\
    \ scores_;std::map<W,std::size_t> count_;\npublic:\n    ChangingOutputLeaders(std::size_t\
    \ n,W initial=0,bool static_baseline=false):scores_(n,initial){\n        if(static_baseline\
    \ && n==std::numeric_limits<std::size_t>::max())throw std::length_error(\"score\
    \ count\");\n        if(n||static_baseline)count_[initial]=n+static_baseline;}\n\
    \    std::optional<W> top()const{if(count_.empty())return std::nullopt;return\
    \ count_.rbegin()->first;}\n    bool change(std::size_t person,W delta){if(person>=scores_.size())throw\
    \ std::out_of_range(\"person\");W old=scores_[person];\n        if((delta>0&&old>std::numeric_limits<W>::max()-delta)||(delta<0&&old<std::numeric_limits<W>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        auto [before,bn]=*count_.rbegin();auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);W now=old+delta;++count_[now];scores_[person]=now;auto\
    \ [after,an]=*count_.rbegin();\n        bool a=old==before,b=now==after;return\
    \ a!=b || (a&&b&&bn!=an);}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChangingOutputLeaders.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChangingOutputLeaders.hpp
layout: document
title: "\u4E00\u4EBA\u306E\u5B9F\u7E3E\u304C\u5909\u308F\u3063\u305F\u3042\u3068\u9996\
  \u4F4D\u306E\u9854\u3076\u308C\u304C\u5909\u308F\u3063\u305F\u304B\u8ABF\u3079\u308B"
---

全員が同じ初期得点で始め、一回に一人の得点だけが増減する。最高点の全員を順位表の首位として掲示する。 各更新で首位集合が変わったかと現在の最高得点を求める。

## API

`ChangingOutputLeaders(n,initial,static_baseline)`。第三引数 true なら得点が初期値のまま動かない追加集団を置く。`change(i,delta)` が変化有無、`top()` が最高値または空。表示順は無視。64ビット得点範囲外への加算は例外。

~~~cpp
#include "daily/algorithm/ChangingOutputLeaders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ChangingOutputLeaders l(2); assert(l.change(0,3)); assert(!l.change(0,2)); assert(l.change(1,5) && l.top()==5);
}
~~~

## 正当性と計算量

更新対象以外の得点は変わらない。対象が更新前後とも首位でなければ他の首位は不変。参加・脱落なら必ず変化する。前後とも首位なら、他の首位が加入または離脱した場合に限り首位人数が変わる（更新方向の片側のみ）。従って対象の首位所属と首位人数だけで判定できる。

人数 $N$・異なる得点数 $D$ で初期化 $O(N)$、更新 $O(\log(D+2))$、最高値照会 $O(1)$、空間 $O(N+D)$。
