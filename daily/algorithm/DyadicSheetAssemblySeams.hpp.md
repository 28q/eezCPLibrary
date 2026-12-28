---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSheetAssemblySeams.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSheetAssemblySeams.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicSheetAssemblySeams.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSheetAssemblySeams.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<long\
    \ double, std::vector<std::uint64_t>>>\ndyadic_sheet_assembly_seams(std::span<const\
    \ std::uint64_t> a, std::span<const long double> s) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 60 || a.size() != s.size())\n        throw std::invalid_argument(\"\
    sheets\");\n    for (auto x : s)\n        if (!std::isfinite(x) || x < 0)\n  \
    \          throw std::invalid_argument(\"seam\");\n    U need = 1;\n    long double\
    \ cost = 0;\n    std::vector<U> used(a.size());\n    for (std::size_t i = 0; i\
    \ < a.size() && need; ++i) {\n        cost += s[i] * need;\n        if (!std::isfinite(cost))\n\
    \            throw std::overflow_error(\"seams\");\n        need *= 2;\n     \
    \   used[i] = std::min(a[i], need);\n        need -= used[i];\n    }\n    if (need)\n\
    \        return std::nullopt;\n    return std::pair{cost, used};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSheetAssemblySeams.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSheetAssemblySeams.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<long\
    \ double, std::vector<std::uint64_t>>>\ndyadic_sheet_assembly_seams(std::span<const\
    \ std::uint64_t> a, std::span<const long double> s) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 60 || a.size() != s.size())\n        throw std::invalid_argument(\"\
    sheets\");\n    for (auto x : s)\n        if (!std::isfinite(x) || x < 0)\n  \
    \          throw std::invalid_argument(\"seam\");\n    U need = 1;\n    long double\
    \ cost = 0;\n    std::vector<U> used(a.size());\n    for (std::size_t i = 0; i\
    \ < a.size() && need; ++i) {\n        cost += s[i] * need;\n        if (!std::isfinite(cost))\n\
    \            throw std::overflow_error(\"seams\");\n        need *= 2;\n     \
    \   used[i] = std::min(a[i], need);\n        need -= used[i];\n    }\n    if (need)\n\
    \        return std::nullopt;\n    return std::pair{cost, used};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicSheetAssemblySeams.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicSheetAssemblySeams.hpp
layout: document
title: "\u534A\u30B5\u30A4\u30BA\u306E\u7D19\u3092\u4E8C\u679A\u305A\u3064\u8CBC\u3063\
  \u3066\u4E00\u679A\u3092\u4F5C\u308B\u6700\u5C0F\u7D99\u304E\u76EE\u9577\u3092\u6C42\
  \u3081\u308B"
---

各段で二枚貼ると一つ大きな紙となる。各サイズの在庫と一回貼る継ぎ目長が与えられる。 目標紙一枚の最小継ぎ目長と各段で使う既存紙の枚数を返す。達成不能なら解なし。

## API

`dyadic_sheet_assembly_seams(stock,seams)`。先頭が目標の半分、最大60段。各継ぎ目長は有限の非負数。

~~~cpp
#include "daily/algorithm/DyadicSheetAssemblySeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2};std::vector<long double>s{2,1};auto z=dyadic_sheet_assembly_seams(a,s);assert(z && z->first==3);
}
~~~

## 正当性と計算量

不足分を1枚作るには次段2枚が必須。既存紙を使わず小さい紙で作るのは、この継ぎ目に追加の非負の貼り付けを課すだけなので、各段の手持ちを先に使えばよい。

段数 $D$ で時間・空間 $O(D)$。長さはlong double、枚数は整数。
