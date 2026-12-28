---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWalkoverRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWalkoverRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/KnockoutWalkoverRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWalkoverRounds.hpp.html\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WalkoverRoundCounts {\n    unsigned total;\n    std::vector<unsigned>\
    \ rounds;\n};\ninline WalkoverRoundCounts knockout_walkover_rounds(unsigned rounds,\
    \ std::span<const unsigned> withdrawn) {\n    if (rounds > 20)\n        throw\
    \ std::out_of_range(\"bracket exponent\");\n    auto n = 1u << rounds;\n    std::vector<bool>\
    \ ok(n, true);\n    for (auto i : withdrawn) {\n        if (i >= n)\n        \
    \    throw std::out_of_range(\"competitor\");\n        ok[i] = false;\n    }\n\
    \    WalkoverRoundCounts z{0, {}};\n    while (n > 1) {\n        unsigned count\
    \ = 0;\n        for (unsigned j = 0; j < n / 2; ++j) {\n            bool a = ok[2\
    \ * j], b = ok[2 * j + 1];\n            count += a != b;\n            ok[j] =\
    \ a || b;\n        }\n        z.total += count;\n        z.rounds.push_back(count);\n\
    \        n /= 2;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWalkoverRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWalkoverRounds.hpp.html\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WalkoverRoundCounts {\n    unsigned total;\n    std::vector<unsigned>\
    \ rounds;\n};\ninline WalkoverRoundCounts knockout_walkover_rounds(unsigned rounds,\
    \ std::span<const unsigned> withdrawn) {\n    if (rounds > 20)\n        throw\
    \ std::out_of_range(\"bracket exponent\");\n    auto n = 1u << rounds;\n    std::vector<bool>\
    \ ok(n, true);\n    for (auto i : withdrawn) {\n        if (i >= n)\n        \
    \    throw std::out_of_range(\"competitor\");\n        ok[i] = false;\n    }\n\
    \    WalkoverRoundCounts z{0, {}};\n    while (n > 1) {\n        unsigned count\
    \ = 0;\n        for (unsigned j = 0; j < n / 2; ++j) {\n            bool a = ok[2\
    \ * j], b = ok[2 * j + 1];\n            count += a != b;\n            ok[j] =\
    \ a || b;\n        }\n        z.total += count;\n        z.rounds.push_back(count);\n\
    \        n /= 2;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnockoutWalkoverRounds.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnockoutWalkoverRounds.hpp
layout: document
title: "\u958B\u59CB\u524D\u306E\u68C4\u6A29\u8005\u3092\u6307\u5B9A\u3057\u3001\u30C8\
  \u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u5404\u56DE\u6226\u306B\u767A\u751F\u3059\u308B\
  \u4E0D\u6226\u52DD\u6570\u3092\u6C42\u3081\u308B"
---

完全二分の固定トーナメント表があり、開始前に一部の番号の選手が棄権する。両方不在なら勝者なし、一方だけなら不戦勝とする。 各回戦の不戦勝の件数と総数を返す。

## API

`knockout_walkover_rounds(rounds,withdrawn)`。rounds≤20、選手番号は0始まり。重複する棄権指定は無視する。

~~~cpp
#include "daily/algorithm/KnockoutWalkoverRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,3};auto z=knockout_walkover_rounds(2,a);assert(z.total==1 && z.rounds[1]==1);
}
~~~

## 正当性と計算量

各部分木に一人でも選手がいれば、その部分からは一人だけ次へ進む。子の出場有無の排他的論理和がその対戦の不戦勝で、親の出場有無は論理和である。

枠数 $B=2^R$、棄権入力数 $W$ で時間 $O(B+W)$、空間 $O(B)$。
