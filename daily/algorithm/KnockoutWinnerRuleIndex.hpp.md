---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWinnerRuleIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWinnerRuleIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnockoutWinnerRuleIndex.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWinnerRuleIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWinnerRuleIndex.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass KnockoutWinnerRuleIndex {\n\
    \  int n_;\n  std::vector<char> rule_;\n  std::vector<int> nodes_, winners_;\n\
    \  static int size(std::size_t m) {\n    if (m >= static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many players\");\n    }\n    if\
    \ (!std::has_single_bit(m + 1)) {\n      throw std::invalid_argument(\"not a complete\
    \ tournament\");\n    }\n    return int(m + 1);\n  }\n  static bool valid(char\
    \ c) { return c == '0' || c == '1' || c == '?'; }\n  void pull(int i) {\n    winners_[i]\
    \ =\n        (rule_[i] == '1' ? 0 : winners_[2 * i]) + (rule_[i] == '0' ? 0 :\
    \ winners_[2 * i + 1]);\n  }\n\npublic:\n  explicit KnockoutWinnerRuleIndex(std::string_view\
    \ s)\n      : n_(size(s.size())), rule_(n_), winners_(n_ * 2, 1) {\n    nodes_.reserve(s.size());\n\
    \    for (int k = n_ / 2; k > 0; k /= 2) {\n      for (int j = k; j < 2 * k; ++j)\
    \ {\n        char c = s[nodes_.size()];\n        if (!valid(c)) {\n          throw\
    \ std::invalid_argument(\"invalid rule\");\n        }\n        rule_[j] = c;\n\
    \        nodes_.push_back(j);\n        pull(j);\n      }\n    }\n  }\n  void set(int\
    \ game, char c) {\n    if (game < 0 || game >= (int)nodes_.size()) {\n      throw\
    \ std::out_of_range(\"game\");\n    }\n    if (!valid(c)) {\n      throw std::invalid_argument(\"\
    invalid rule\");\n    }\n    int j = nodes_[game];\n    rule_[j] = c;\n    for\
    \ (; j; j /= 2) {\n      pull(j);\n    }\n  }\n  int count() const { return winners_[1];\
    \ }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnockoutWinnerRuleIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnockoutWinnerRuleIndex.hpp
layout: document
title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E min/max/\u672A\u6307\u5B9A\u9078\u629E\
  \u306E\u4E00\u70B9\u66F4\u65B0\u3068\u6839\u306E\u53EF\u80FD\u5024\u6570"
---

完全二分木の葉に昇順の番号を割り当てる。各内部節点は左右の子の値の min・max・どちらでも可のいずれかとする。内部節点の条件を一点変更するたびに、根が取り得る値の個数を求める。

## API

`eez::daily::KnockoutWinnerRuleIndex(rules); set(game,rule); count()`

試合を更新し全体の優勝可能人数を返す。 試合番号は初戦の左から順、次の回戦の左から順の 0 始まり。0 は小さい番号・1 は大きい番号・? は未定。参加人数は 2 の冪。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/KnockoutWinnerRuleIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    KnockoutWinnerRuleIndex p("?0?"); assert(p.count()==3); p.set(2,'1'); assert(p.count()==1);
}
~~~

## 成立する理由

左右の候補選手集合は互いに素で、左の番号は右より小さい。結果が決まっていれば対応する子の人数、未定なら和。更新点から根までだけを再計算する。

**関連問題：** [CF1535D](https://codeforces.com/contest/1535/problem/D)
