---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TargetDiceGroupRerolls.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetDiceGroupRerolls.hpp
  bundledCode: "#line 2 \"daily/algorithm/TargetDiceGroupRerolls.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetDiceGroupRerolls.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline long double target_dice_group_rerolls(unsigned m, std::vector<unsigned>\
    \ goal,\n                                             std::size_t state_cap =\
    \ 500000) {\n    if (!m || m > 50 || goal.size() > m)\n        throw std::invalid_argument(\"\
    dice faces/parts\");\n    unsigned total = 0;\n    for (auto x : goal) {\n   \
    \     if (!x || x > 50 - total)\n            throw std::invalid_argument(\"positive\
    \ partition of <=50\");\n        total += x;\n    }\n    goal.resize(m);\n   \
    \ std::sort(goal.begin(), goal.end());\n    std::map<std::vector<unsigned>, long\
    \ double> memo;\n    auto solve = [&](auto &&self, std::vector<unsigned> const\
    \ &a) -> long double {\n        if (a == goal)\n            return 0;\n      \
    \  auto it = memo.find(a);\n        if (it != memo.end())\n            return\
    \ it->second;\n        if (memo.size() >= state_cap)\n            throw std::length_error(\"\
    dice state cap\");\n        auto pos = memo.emplace(a, 0.L).first;\n        std::vector<std::pair<long\
    \ double, unsigned>> opt;\n        for (unsigned i = 0; i < m;) {\n          \
    \  unsigned j = i + 1;\n            while (j < m && a[j] == a[i])\n          \
    \      ++j;\n            if (a[j - 1] < goal[j - 1]) {\n                auto child\
    \ = a;\n                ++child[j - 1];\n                opt.emplace_back(self(self,\
    \ child), j - i);\n            }\n            i = j;\n        }\n        std::sort(opt.begin(),\
    \ opt.end());\n        unsigned faces = 0;\n        long double n = m, best =\
    \ std::numeric_limits<long double>::infinity();\n        for (auto [v, c] : opt)\
    \ {\n            faces += c;\n            n += v * c;\n            best = std::min(best,\
    \ n / faces);\n        }\n        pos->second = best;\n        return best;\n\
    \    };\n    return solve(solve, std::vector<unsigned>(m));\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetDiceGroupRerolls.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TargetDiceGroupRerolls.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline long double target_dice_group_rerolls(unsigned m, std::vector<unsigned>\
    \ goal,\n                                             std::size_t state_cap =\
    \ 500000) {\n    if (!m || m > 50 || goal.size() > m)\n        throw std::invalid_argument(\"\
    dice faces/parts\");\n    unsigned total = 0;\n    for (auto x : goal) {\n   \
    \     if (!x || x > 50 - total)\n            throw std::invalid_argument(\"positive\
    \ partition of <=50\");\n        total += x;\n    }\n    goal.resize(m);\n   \
    \ std::sort(goal.begin(), goal.end());\n    std::map<std::vector<unsigned>, long\
    \ double> memo;\n    auto solve = [&](auto &&self, std::vector<unsigned> const\
    \ &a) -> long double {\n        if (a == goal)\n            return 0;\n      \
    \  auto it = memo.find(a);\n        if (it != memo.end())\n            return\
    \ it->second;\n        if (memo.size() >= state_cap)\n            throw std::length_error(\"\
    dice state cap\");\n        auto pos = memo.emplace(a, 0.L).first;\n        std::vector<std::pair<long\
    \ double, unsigned>> opt;\n        for (unsigned i = 0; i < m;) {\n          \
    \  unsigned j = i + 1;\n            while (j < m && a[j] == a[i])\n          \
    \      ++j;\n            if (a[j - 1] < goal[j - 1]) {\n                auto child\
    \ = a;\n                ++child[j - 1];\n                opt.emplace_back(self(self,\
    \ child), j - i);\n            }\n            i = j;\n        }\n        std::sort(opt.begin(),\
    \ opt.end());\n        unsigned faces = 0;\n        long double n = m, best =\
    \ std::numeric_limits<long double>::infinity();\n        for (auto [v, c] : opt)\
    \ {\n            faces += c;\n            n += v * c;\n            best = std::min(best,\
    \ n / faces);\n        }\n        pos->second = best;\n        return best;\n\
    \    };\n    return solve(solve, std::vector<unsigned>(m));\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TargetDiceGroupRerolls.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TargetDiceGroupRerolls.hpp
layout: document
title: "\u632F\u308A\u76F4\u3057\u3092\u9078\u3079\u308B\u516C\u5E73\u306A\u30B5\u30A4\
  \u30B3\u30ED\u3067\u3001\u6700\u7D42\u306E\u51FA\u76EE\u983B\u5EA6\u306E\u6307\u5B9A\
  \u5206\u5272\u3092\u6700\u5C0F\u671F\u5F85\u56DE\u6570\u3067\u4F5C\u308B"
---

公平な $M$ 面のサイコロを順に振り、出目を確定すると次へ進む。一度の出目を見て捨て、同じサイコロを振り直してもよい。最後に正の出現回数を並べ替えた列を指定分割に一致させる。 最適な採否選択による総ロール数の期待値を返す。

## API

`target_dice_group_rerolls(faces,parts,state_cap)`。面数1..50、指定正部分の和50以下、項数は面数以下。空目標は0。状態数が上限（既定50万）を超えると例外で打ち切る。

~~~cpp
#include "daily/algorithm/TargetDiceGroupRerolls.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(target_dice_group_rerolls(2,{2})==3.L && target_dice_group_rerolls(3,{1})==1.L);
}
~~~

## 正当性と計算量

出目名は無関係なので現在の頻数をソートして状態とする。目標以下に成分ごとに収まる次状態だけが可能。受理する面集合の確率を $p$、その次状態期待値の条件付き平均を $v$ とすると、最初の受理までを含む期待値は $1/p+v$。良い子から並べて接頭辞を試せば最小を得る。なぜなら最適値より低い子を追加すると改善し、高い子は除くと改善するため。確定個数が増す向きだけで再帰できる。

メモ化した状態数 $T$、面数 $M$ に対し時間 $O(TM^2\log(T+2))$、空間 $O(TM)$。
