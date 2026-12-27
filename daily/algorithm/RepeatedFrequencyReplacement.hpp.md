---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedFrequencyReplacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedFrequencyReplacement.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedFrequencyReplacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedFrequencyReplacement.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass RepeatedFrequencyReplacement\
    \ {\n    std::vector<std::vector<std::int64_t>> rows_;\n\n  public:\n    explicit\
    \ RepeatedFrequencyReplacement(std::span<const std::int64_t> v) {\n        if\
    \ (v.size() > 1000000)\n            throw std::length_error(\"frequency history\
    \ size\");\n        rows_.emplace_back(v.begin(), v.end());\n        std::map<std::int64_t,\
    \ int> counts;\n        for (auto x : v)\n            ++counts[x];\n        std::vector<std::int64_t>\
    \ next;\n        for (auto x : v)\n            next.push_back(counts.at(x));\n\
    \        while (next != rows_.back()) {\n            rows_.push_back(next);\n\
    \            std::vector<int> f(v.size() + 1);\n            for (auto x : next)\n\
    \                ++f[static_cast<std::size_t>(x)];\n            for (auto &x :\
    \ next)\n                x = f[static_cast<std::size_t>(x)];\n        }\n    }\n\
    \    std::int64_t at(std::size_t i, std::uint64_t t) const {\n        return rows_[t\
    \ < rows_.size() ? static_cast<std::size_t>(t) : rows_.size() - 1].at(i);\n  \
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedFrequencyReplacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedFrequencyReplacement.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass RepeatedFrequencyReplacement\
    \ {\n    std::vector<std::vector<std::int64_t>> rows_;\n\n  public:\n    explicit\
    \ RepeatedFrequencyReplacement(std::span<const std::int64_t> v) {\n        if\
    \ (v.size() > 1000000)\n            throw std::length_error(\"frequency history\
    \ size\");\n        rows_.emplace_back(v.begin(), v.end());\n        std::map<std::int64_t,\
    \ int> counts;\n        for (auto x : v)\n            ++counts[x];\n        std::vector<std::int64_t>\
    \ next;\n        for (auto x : v)\n            next.push_back(counts.at(x));\n\
    \        while (next != rows_.back()) {\n            rows_.push_back(next);\n\
    \            std::vector<int> f(v.size() + 1);\n            for (auto x : next)\n\
    \                ++f[static_cast<std::size_t>(x)];\n            for (auto &x :\
    \ next)\n                x = f[static_cast<std::size_t>(x)];\n        }\n    }\n\
    \    std::int64_t at(std::size_t i, std::uint64_t t) const {\n        return rows_[t\
    \ < rows_.size() ? static_cast<std::size_t>(t) : rows_.size() - 1].at(i);\n  \
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedFrequencyReplacement.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedFrequencyReplacement.hpp
layout: document
title: "\u5168\u8981\u7D20\u3092\u540C\u3058\u5024\u306E\u73FE\u5728\u306E\u500B\u6570\
  \u3078\u540C\u6642\u306B\u7F6E\u304D\u63DB\u3048\u308B\u53CD\u5FA9\u5217\u3092\u7167\
  \u4F1A\u3059\u308B"
---

整数列の各位置を、その位置と同じ値を持つ現在の位置数に同時置換する。この更新を何度でも行う。 前処理した履歴に対し、任意位置の指定回反復後の値を返す。

## API

`RepeatedFrequencyReplacement(a).at(i,t)`。時刻0は初期値。64ビット時刻、大きな時刻は安定状態を用いる。空列では照会できない。

~~~cpp
#include "daily/algorithm/RepeatedFrequencyReplacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{9,9,-5,7}; RepeatedFrequencyReplacement f(a); assert(f.at(2,0)==-5 && f.at(2,1)==1 && f.at(2,1000)==4);
}
~~~

## 正当性と計算量

同じ値を持つ位置の群は決して分裂しない。各更新で同じサイズの群が一つに併合される。最初の分類後、第 $t$ ラウンドで新しく生じる群（初回を第1ラウンドと数える）のサイズは $2^t$ 以上：第2ラウンド以降の併合には直前に生まれた群を少なくとも一つ含み、それと等しいサイズの群が合流する。併合が止まればもう一度のラベル付けで安定。

前処理時間・空間 $O(N\log N)$、各照会 $O(1)$。
