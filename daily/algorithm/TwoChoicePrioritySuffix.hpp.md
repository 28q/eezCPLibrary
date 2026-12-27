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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoChoicePrioritySuffix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoChoicePrioritySuffix.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoChoicePrioritySuffix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoChoicePrioritySuffix.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> two_choice_priority_suffix(std::size_t\
    \ item_count,std::span<const std::pair<std::size_t,std::size_t>> preferences){\n\
    \    auto n=preferences.size();for(auto [a,b]:preferences)if(a>=item_count||b>=item_count)throw\
    \ std::out_of_range(\"preference\");std::vector<std::size_t> held(item_count,n),out(n);std::size_t\
    \ recipients=0;\n    for(std::size_t i=n;i--;){auto j=i,item=preferences[i].first;for(;;){auto\
    \ old=held[item];if(old<j)break;held[item]=j;\n            if(old==n){++recipients;break;}if(item==preferences[old].second)break;j=old;item=preferences[old].second;}out[i]=recipients;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoChoicePrioritySuffix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoChoicePrioritySuffix.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> two_choice_priority_suffix(std::size_t\
    \ item_count,std::span<const std::pair<std::size_t,std::size_t>> preferences){\n\
    \    auto n=preferences.size();for(auto [a,b]:preferences)if(a>=item_count||b>=item_count)throw\
    \ std::out_of_range(\"preference\");std::vector<std::size_t> held(item_count,n),out(n);std::size_t\
    \ recipients=0;\n    for(std::size_t i=n;i--;){auto j=i,item=preferences[i].first;for(;;){auto\
    \ old=held[item];if(old<j)break;held[item]=j;\n            if(old==n){++recipients;break;}if(item==preferences[old].second)break;j=old;item=preferences[old].second;}out[i]=recipients;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoChoicePrioritySuffix.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoChoicePrioritySuffix.hpp
layout: document
title: "\u7B2C\u4E00\u5019\u88DC\u304C\u306A\u3051\u308C\u3070\u7B2C\u4E8C\u5019\u88DC\
  \u3092\u53D7\u3051\u53D6\u308B\u914D\u5E03\u3092\u5168\u63A5\u5C3E\u8F9E\u3067\u8A55\
  \u4FA1\u3059\u308B"
---

各人は二つの品種を希望し、品は各一つ。先頭から順に、残っている第一候補を選び、なければ第二候補を選ぶ。どちらもなければ何も得ない。 先頭の何人かが欠席した全ての場合に、受け取れた人数を求める。

## API

`two_choice_priority_suffix(item_count,preferences)`。各対は0始まりの第一・第二希望。結果の $i$ 番目は出席者 $[i,N)$ の獲得人数。希望重複を許す。

~~~cpp
#include "daily/algorithm/TwoChoicePrioritySuffix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::size_t>> p{ {0,1},{0,2},{2,1} }; assert((two_choice_priority_suffix(3,p)==std::vector<std::size_t>{3,2,1}));
}
~~~

## 正当性と計算量

後ろから優先度の高い人を加え第一希望へ割り込ませる。取られた人が第一希望を持っていた場合のみ第二希望を試す。先の人の所有物は奪わない。これは順に配った結果の変化をそのまま伝播する処理で、各人は第一から第二、次に無所有へ高々二回しか追い出されない。

品種数 $M$・人数 $N$ として時間・空間 $O(N+M)$。
