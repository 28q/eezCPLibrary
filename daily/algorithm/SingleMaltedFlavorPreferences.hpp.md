---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMaltedFlavorPreferences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMaltedFlavorPreferences.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleMaltedFlavorPreferences.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMaltedFlavorPreferences.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct FlavorPreferences {\n    std::vector<std::size_t>\
    \ normal;\n    std::optional<std::size_t> malted;\n};\ninline std::optional<std::vector<bool>>\
    \ minimum_malted_flavors(std::size_t n,\n                                    \
    \                           std::span<const FlavorPreferences> a) {\n    std::vector<std::vector<std::size_t>>\
    \ customers(n);\n    std::vector<std::size_t> rem(a.size()), pending;\n    std::vector<bool>\
    \ malt(n);\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].malted\
    \ && *a[i].malted >= n)\n            throw std::out_of_range(\"malted flavor\"\
    );\n        for (auto x : a[i].normal) {\n            if (x >= n)\n          \
    \      throw std::out_of_range(\"normal flavor\");\n            customers[x].push_back(i);\n\
    \        }\n        rem[i] = a[i].normal.size();\n        if (!rem[i])\n     \
    \       pending.push_back(i);\n    }\n    while (!pending.empty()) {\n       \
    \ auto i = pending.back();\n        pending.pop_back();\n        if (!a[i].malted)\n\
    \            return std::nullopt;\n        auto x = *a[i].malted;\n        if\
    \ (malt[x])\n            continue;\n        malt[x] = true;\n        for (auto\
    \ j : customers[x])\n            if (!--rem[j])\n                pending.push_back(j);\n\
    \    }\n    return malt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMaltedFlavorPreferences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMaltedFlavorPreferences.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct FlavorPreferences {\n    std::vector<std::size_t>\
    \ normal;\n    std::optional<std::size_t> malted;\n};\ninline std::optional<std::vector<bool>>\
    \ minimum_malted_flavors(std::size_t n,\n                                    \
    \                           std::span<const FlavorPreferences> a) {\n    std::vector<std::vector<std::size_t>>\
    \ customers(n);\n    std::vector<std::size_t> rem(a.size()), pending;\n    std::vector<bool>\
    \ malt(n);\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].malted\
    \ && *a[i].malted >= n)\n            throw std::out_of_range(\"malted flavor\"\
    );\n        for (auto x : a[i].normal) {\n            if (x >= n)\n          \
    \      throw std::out_of_range(\"normal flavor\");\n            customers[x].push_back(i);\n\
    \        }\n        rem[i] = a[i].normal.size();\n        if (!rem[i])\n     \
    \       pending.push_back(i);\n    }\n    while (!pending.empty()) {\n       \
    \ auto i = pending.back();\n        pending.pop_back();\n        if (!a[i].malted)\n\
    \            return std::nullopt;\n        auto x = *a[i].malted;\n        if\
    \ (malt[x])\n            continue;\n        malt[x] = true;\n        for (auto\
    \ j : customers[x])\n            if (!--rem[j])\n                pending.push_back(j);\n\
    \    }\n    return malt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleMaltedFlavorPreferences.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleMaltedFlavorPreferences.hpp
layout: document
title: "\u6B63\u30EA\u30C6\u30E9\u30EB\u304C\u5404\u7BC0\u9AD8\u3005\u4E00\u500B\u306E\
  \ CNF \u3092\u6E80\u305F\u3059\u6700\u5C11\u771F\u5909\u6570\u6570"
---

各変数は 0 または 1 を取る。各節は複数の否定リテラルと高々一つの正リテラルを含み、いずれかが真になる必要がある。 全節を満たす真変数数最小の割当を返す。不可能なら解なし。

## API

`minimum_malted_flavors(n,customers)`。通常味は添字列、麦芽希望は省略可。通常・麦芽の両方に同じ味を含んでもよい。

~~~cpp
#include "daily/algorithm/SingleMaltedFlavorPreferences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FlavorPreferences> p{ { {},0 },{ {0},1 } }; auto r=minimum_malted_flavors(2,p); assert(r && (*r)[0] && (*r)[1]);
}
~~~

## 正当性と計算量

初めは全て通常とする。好きな通常味がすべて消えた客には、その麦芽味を用意することが強制される。こうして強制した集合は任意の解に含まれる。逆引きで各通常味を好む客だけを更新し、矛盾なく処理を終えれば全客が満足する。

味数 $N$・客数 $M$・希望総数 $L$ に対し時間・空間 $O(N+M+L)$。
