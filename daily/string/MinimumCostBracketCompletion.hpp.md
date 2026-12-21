---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_cost_bracket_completion.cpp
    title: tests/daily_minimum_cost_bracket_completion.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumCostBracketCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumCostBracketCompletion.hpp
  bundledCode: "#line 2 \"daily/string/MinimumCostBracketCompletion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumCostBracketCompletion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BracketChoiceCost\
    \ {\n    std::optional<std::int64_t> open, close;\n};\nstruct MinimumCostBracketCompletion\
    \ {\n    std::int64_t cost;\n    std::string word;\n};\n\ninline std::optional<MinimumCostBracketCompletion>\n\
    minimum_cost_bracket_completion(std::span<const BracketChoiceCost> choices) {\n\
    \    const auto n = choices.size();\n    if (n > 9000000) throw std::length_error(\"\
    minimum cost bracket completion length limit\");\n    const auto validate = [](std::optional<std::int64_t>\
    \ c) {\n        constexpr auto limit = 1000000000000LL;\n        if (c && (*c\
    \ < -limit || *c > limit))\n            throw std::invalid_argument(\"minimum\
    \ cost bracket completion cost outside [-1e12,1e12]\");\n    };\n    for (const\
    \ auto& [a,b] : choices) { validate(a); validate(b); }\n    if (n % 2) return\
    \ std::nullopt;\n    using Flip = std::pair<std::int64_t, std::size_t>;\n    std::priority_queue<Flip,std::vector<Flip>,std::greater<>>\
    \ pending;\n    std::string word(n, ')');\n    std::int64_t balance = 0;\n   \
    \ for (std::size_t i = 0; i < n; ++i) {\n        const auto [a,b] = choices[i];\n\
    \        if (b) {\n            --balance;\n            if (a) pending.emplace(*a\
    \ - *b, i);\n        } else if (a) {\n            ++balance;\n            word[i]\
    \ = '(';\n        } else return std::nullopt;\n        if (balance < 0) {\n  \
    \          if (pending.empty()) return std::nullopt;\n            word[pending.top().second]\
    \ = '(';\n            pending.pop();\n            balance += 2;\n        }\n \
    \   }\n    if (balance != 0) return std::nullopt;\n    std::int64_t cost = 0;\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        cost += *(word[i] == '(' ? choices[i].open\
    \ : choices[i].close);\n    return MinimumCostBracketCompletion{cost, std::move(word)};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumCostBracketCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumCostBracketCompletion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BracketChoiceCost\
    \ {\n    std::optional<std::int64_t> open, close;\n};\nstruct MinimumCostBracketCompletion\
    \ {\n    std::int64_t cost;\n    std::string word;\n};\n\ninline std::optional<MinimumCostBracketCompletion>\n\
    minimum_cost_bracket_completion(std::span<const BracketChoiceCost> choices) {\n\
    \    const auto n = choices.size();\n    if (n > 9000000) throw std::length_error(\"\
    minimum cost bracket completion length limit\");\n    const auto validate = [](std::optional<std::int64_t>\
    \ c) {\n        constexpr auto limit = 1000000000000LL;\n        if (c && (*c\
    \ < -limit || *c > limit))\n            throw std::invalid_argument(\"minimum\
    \ cost bracket completion cost outside [-1e12,1e12]\");\n    };\n    for (const\
    \ auto& [a,b] : choices) { validate(a); validate(b); }\n    if (n % 2) return\
    \ std::nullopt;\n    using Flip = std::pair<std::int64_t, std::size_t>;\n    std::priority_queue<Flip,std::vector<Flip>,std::greater<>>\
    \ pending;\n    std::string word(n, ')');\n    std::int64_t balance = 0;\n   \
    \ for (std::size_t i = 0; i < n; ++i) {\n        const auto [a,b] = choices[i];\n\
    \        if (b) {\n            --balance;\n            if (a) pending.emplace(*a\
    \ - *b, i);\n        } else if (a) {\n            ++balance;\n            word[i]\
    \ = '(';\n        } else return std::nullopt;\n        if (balance < 0) {\n  \
    \          if (pending.empty()) return std::nullopt;\n            word[pending.top().second]\
    \ = '(';\n            pending.pop();\n            balance += 2;\n        }\n \
    \   }\n    if (balance != 0) return std::nullopt;\n    std::int64_t cost = 0;\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        cost += *(word[i] == '(' ? choices[i].open\
    \ : choices[i].close);\n    return MinimumCostBracketCompletion{cost, std::move(word)};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/MinimumCostBracketCompletion.hpp
  requiredBy:
  - tests/daily_minimum_cost_bracket_completion.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumCostBracketCompletion.hpp
layout: document
title: "\u958B\u304D\u62EC\u5F27\u30FB\u9589\u3058\u62EC\u5F27\u306E\u8CBB\u7528\u304C\
  \u3042\u308B\u62EC\u5F27\u5217\u88DC\u5B8C"
---

## 問題

各位置に開き括弧・閉じ括弧を置く費用と可否が与えられる。
全接頭辞で開き括弧が閉じ括弧より少なくならず、全体で個数が等しい括弧列について、最小費用と達成する列を1つ求める。

## API

- `eez::daily::minimum_cost_bracket_completion(choices)`：`BracketChoiceCost{open,close}` の列を渡す。各費用は `optional<int64_t>` で、`nullopt` はその括弧が置けないことを表す。
- 解があれば `MinimumCostBracketCompletion{cost,word}`、なければ `nullopt`。同じ費用の解の中で辞書順最小は保証しない。空列の費用は0。奇数長や、ある位置で両方が禁止されている場合に解はない。
- 費用は $[-10^{12},10^{12}]$。範囲外なら `invalid_argument`。列長が $9\times10^6$ を超えると `length_error`。負の費用も可。解が存在しない長さでも、費用の範囲検査は先に行う。

~~~cpp
#include "daily/string/MinimumCostBracketCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const BracketChoiceCost costs[]{ {0, std::nullopt}, {1,2}, {2,8}, {std::nullopt,0} };
    const auto result = minimum_cost_bracket_completion(costs);
    assert(result && result->cost == 4 && result->word == "()()");
}
~~~

## 計算量

両方の括弧が置ける位置には最初は閉じ括弧を置く。
開き括弧が不足する接頭辞では、その接頭辞内で変更費用が最小の位置を開き括弧に変える。
以前の接頭辞は、それまでに確定した変更だけで条件を満たす。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [Codeforces 3D: Least Cost Bracket Sequence](https://codeforces.com/problemset/problem/3/D)
