---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinCollapseOutcomes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinCollapseOutcomes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RangeMinCollapseOutcomes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinCollapseOutcomes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinCollapseOutcomes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int range_min_collapse_outcomes(const std::vector<int>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"invalid modulus\");\n  }\n  if (std::set<int>(a.begin(),\
    \ a.end()).size() != a.size()) {\n    throw std::invalid_argument(\"distinct values\
    \ required\");\n  }\n  if (a.empty()) {\n    return 1 % mod;\n  }\n  using I =\
    \ std::int64_t;\n  const int n = (int)a.size();\n  std::vector<int> st, dp(n),\
    \ pref(n + 1);\n  I active = 0;\n  for (int j = 0; j < n; ++j) {\n    while (!st.empty()\
    \ && a[st.back()] > a[j]) {\n      active = (active - dp[st.back()] + mod) % mod;\n\
    \      st.pop_back();\n    }\n    int p = st.empty() ? -1 : st.back();\n    I\
    \ options = active + (p < 0) + (static_cast<I>(pref[j]) - pref[p + 1]);\n    dp[j]\
    \ = (int)((options + mod) % mod);\n    pref[j + 1] = (int)((static_cast<I>(pref[j])\
    \ + dp[j]) % mod);\n    active = (active + dp[j]) % mod;\n    st.push_back(j);\n\
    \  }\n  return (int)active;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RangeMinCollapseOutcomes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeMinCollapseOutcomes.hpp
layout: document
title: "\u533A\u9593\u3092\u6700\u5C0F\u50241\u9805\u306B\u7E2E\u7D04\u3057\u3066\u5F97\
  \u3089\u308C\u308B\u76F8\u7570\u306A\u308B\u5217\u306E\u500B\u6570"
---

相異なる整数列の連続区間を、その最小値一個に置き換えられる。何回でも行って得られる相異なる列の個数を所定の法で求める。

## API

`eez::daily::range_min_collapse_outcomes(a,mod)`

零回の操作も含む結果の個数。空の入力なら空列の一通り。 元要素の重複は無効。法は正の int で素数とは限らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間（値の相異チェック込み）、$O(N)$ 空間。計数自体は $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeMinCollapseOutcomes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(range_min_collapse_outcomes({2,1,3},17)==4);
}
~~~

## 成立する理由

隣り合って残る二点間に両端より小さい値があれば、その値を消すことはできない。それ以外の隙間は小さい端から吸収できる。左の最終生存点別の通り数を単調スタックと累積和で集計し、右端まで吸収できる状態だけを足す。

**関連問題：** [CF1913D](https://codeforces.com/contest/1913/problem/D)
