---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreFrequencyClasses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreFrequencyClasses.hpp
  bundledCode: "#line 2 \"daily/algorithm/ScoreFrequencyClasses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreFrequencyClasses.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass ScoreFrequencyClasses{\n\
    \    using I=std::int64_t;std::vector<I> scores_;std::map<I,std::size_t> count_;\n\
    public:\n    explicit ScoreFrequencyClasses(std::size_t n,I initial=0):scores_(n,initial){if(n)count_[initial]=n;}\n\
    \    I score(std::size_t i)const{return scores_.at(i);}\n    std::size_t frequency(I\
    \ value)const{auto it=count_.find(value);return it==count_.end()?0:it->second;}\n\
    \    std::size_t classes()const{return count_.size();}\n    std::size_t change(std::size_t\
    \ i,I delta){\n        auto& old=scores_.at(i);if(!delta)return classes();\n \
    \       if((delta>0 && old>std::numeric_limits<I>::max()-delta)||(delta<0 && old<std::numeric_limits<I>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        I value=old+delta;++count_[value];auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);old=value;return classes();\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreFrequencyClasses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreFrequencyClasses.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass ScoreFrequencyClasses{\n\
    \    using I=std::int64_t;std::vector<I> scores_;std::map<I,std::size_t> count_;\n\
    public:\n    explicit ScoreFrequencyClasses(std::size_t n,I initial=0):scores_(n,initial){if(n)count_[initial]=n;}\n\
    \    I score(std::size_t i)const{return scores_.at(i);}\n    std::size_t frequency(I\
    \ value)const{auto it=count_.find(value);return it==count_.end()?0:it->second;}\n\
    \    std::size_t classes()const{return count_.size();}\n    std::size_t change(std::size_t\
    \ i,I delta){\n        auto& old=scores_.at(i);if(!delta)return classes();\n \
    \       if((delta>0 && old>std::numeric_limits<I>::max()-delta)||(delta<0 && old<std::numeric_limits<I>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        I value=old+delta;++count_[value];auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);old=value;return classes();\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScoreFrequencyClasses.hpp
  requiredBy:
  - tests/multiset_expansion_06_samples.cpp
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScoreFrequencyClasses.hpp
layout: document
title: "\u500B\u5225\u52A0\u70B9\u306E\u305F\u3073\u306B\u5B58\u5728\u3059\u308B\u5F97\
  \u70B9\u306E\u7A2E\u985E\u6570\u3092\u6C42\u3081\u308B"
---

同点から開始する各選手に対し、指定した一人の点数を符号付きで更新する。 各更新直後の異なる得点の種類数と、指定得点の人数を返す。

## API

`ScoreFrequencyClasses(n,initial=0)`。選手番号は0始まり。`change(id,delta)` は更新後の種類数、`frequency(score)` はその得点の人数、`score(id)` は現在値。点数の64ビット超過・不正番号は例外。

~~~cpp
#include "daily/algorithm/ScoreFrequencyClasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ScoreFrequencyClasses s(3); assert(s.change(0,5)==2); assert(s.change(1,5)==2 && s.frequency(5)==2);
}
~~~

## 正当性と計算量

得点別人数表を常に正の頻度だけに保つ。古い得点の人数を一つ減らし最後なら消し、新得点に一人加える。全得点の重複を毎回数え直すことなく、キー数が求める階級数に一致する。

構築 $O(N)$、個別更新・人数照会 $O(\log(D+2))$、得点照会 $O(1)$。空間 $O(N+D)$。$D$ は現在の得点種類数。
