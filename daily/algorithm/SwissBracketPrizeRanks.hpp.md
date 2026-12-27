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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwissBracketPrizeRanks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissBracketPrizeRanks.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwissBracketPrizeRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissBracketPrizeRanks.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint64_t> swiss_bracket_prize_ranks(unsigned\
    \ r, std::uint64_t prizes) {\n    using U = std::uint64_t;\n    if (r > 62)\n\
    \        throw std::out_of_range(\"rounds\");\n    U n = U{1} << r;\n    if (prizes\
    \ == 0 || prizes > n)\n        throw std::out_of_range(\"prizes\");\n    auto\
    \ worst = [&](U s) {\n        U rank = 0, m = n;\n        while (s) {\n      \
    \      m /= 2;\n            rank += m;\n            s = (s - 1) / 2;\n       \
    \ }\n        return rank;\n    };\n    auto last = [&](bool guaranteed) {\n  \
    \      U l = 0, h = n;\n        while (h - l > 1) {\n            U m = (l + h)\
    \ / 2;\n            auto rank = guaranteed ? worst(m) : n - 1 - worst(n - 1 -\
    \ m);\n            if (rank < prizes)\n                l = m;\n            else\n\
    \                h = m;\n        }\n        return l;\n    };\n    return {last(true),\
    \ last(false)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissBracketPrizeRanks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SwissBracketPrizeRanks.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint64_t> swiss_bracket_prize_ranks(unsigned\
    \ r, std::uint64_t prizes) {\n    using U = std::uint64_t;\n    if (r > 62)\n\
    \        throw std::out_of_range(\"rounds\");\n    U n = U{1} << r;\n    if (prizes\
    \ == 0 || prizes > n)\n        throw std::out_of_range(\"prizes\");\n    auto\
    \ worst = [&](U s) {\n        U rank = 0, m = n;\n        while (s) {\n      \
    \      m /= 2;\n            rank += m;\n            s = (s - 1) / 2;\n       \
    \ }\n        return rank;\n    };\n    auto last = [&](bool guaranteed) {\n  \
    \      U l = 0, h = n;\n        while (h - l > 1) {\n            U m = (l + h)\
    \ / 2;\n            auto rank = guaranteed ? worst(m) : n - 1 - worst(n - 1 -\
    \ m);\n            if (rank < prizes)\n                l = m;\n            else\n\
    \                h = m;\n        }\n        return l;\n    };\n    return {last(true),\
    \ last(false)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SwissBracketPrizeRanks.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwissBracketPrizeRanks.hpp
layout: document
title: "\u540C\u3058\u52DD\u6557\u5C65\u6B74\u3069\u3046\u3057\u304C\u5BFE\u6226\u3059\
  \u308B\u5927\u4F1A\u3067\u3001\u5165\u8CDE\u304C\u78BA\u5B9F\u30FB\u53EF\u80FD\u306A\
  \u6700\u5F31\u9806\u4F4D\u3092\u6C42\u3081\u308B"
---

強さに全順序がある $2^R$ チームが同じ勝敗履歴の相手と対戦し、強い方が必ず勝つ。対戦表の初期順序は自由。勝敗列を勝ち優先の辞書順に並べ上位 $P$ チームが入賞する。 任意初期順で必ず入賞する最弱チームと、ある初期順なら入賞できる最弱チームの強さ順位（最強を0）を返す。

## API

`swiss_bracket_prize_ranks(rounds,prizes)`。0〜62ラウンド、賞品1以上チーム数以下。

~~~cpp
#include "daily/algorithm/SwissBracketPrizeRanks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto [a,b]=swiss_bracket_prize_ranks(3,5); assert(a==2 && b==6);
}
~~~

## 正当性と計算量

同じ履歴の集団で自分より強いチームが $s>0$ 個あれば、最悪の結果はまず負ける場合。相手一人を除いた残りの強者を強者どうしで組ませると、自分と同じ負け側にまだ $\lfloor(s-1)/2\rfloor$ 強者を残せる。これは最大で、その後の対戦順も対応する組の配置で実現できる。最良順位は強弱・勝敗を反転した最悪順位の対称。各順位は強さ順に単調なので二分探索する。

時間 $O(R^2)$、空間 $O(1)$。
