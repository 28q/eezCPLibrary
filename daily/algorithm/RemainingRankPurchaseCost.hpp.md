---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RemainingRankPurchaseCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemainingRankPurchaseCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RemainingRankPurchaseCost.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemainingRankPurchaseCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RemainingRankPurchaseCost.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t remaining_rank_purchase_cost(const std::vector<int> &base,\n\
    \                                                 const std::vector<int> &surcharge,\n\
    \                                                 const std::vector<int> &required)\
    \ {\n  using I = std::int64_t;\n  if (base.size() != surcharge.size()) {\n   \
    \ throw std::invalid_argument(\"length mismatch\");\n  }\n  if (base.size() >\
    \ std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    too many goods\");\n  }\n  int n = int(base.size());\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (base[i] < 0 || surcharge[i] < 0) {\n      throw std::invalid_argument(\"\
    negative price\");\n    }\n  }\n  std::vector<bool> need(n);\n  for (int i : required)\
    \ {\n    if (i < 0 || i >= n) {\n      throw std::out_of_range(\"required item\"\
    );\n    }\n    need[i] = true;\n  }\n  if (required.empty()) {\n    return 0;\n\
    \  }\n  const I inf = std::numeric_limits<I>::max();\n  std::vector<I> dp(n +\
    \ 1, inf);\n  dp[0] = 0;\n  for (int i = 0; i < n; ++i) {\n    std::vector<I>\
    \ v(n + 1, inf);\n    int least = surcharge[i];\n    for (int j = 0; j <= i; ++j)\
    \ {\n      least = std::min(least, surcharge[i - j]);\n      if (dp[j] != inf)\
    \ {\n        if (!need[i]) {\n          v[j] = std::min(v[j], dp[j]);\n      \
    \  }\n        v[j + 1] = std::min(v[j + 1], dp[j] + base[i] + least);\n      }\n\
    \    }\n    dp.swap(v);\n  }\n  return *std::min_element(dp.begin(), dp.end());\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RemainingRankPurchaseCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RemainingRankPurchaseCost.hpp
layout: document
title: "\u6B8B\u5B58\u5217\u5185\u9806\u4F4D\u306B\u3088\u308B\u8FFD\u52A0\u8CBB\u7528\
  \u3067\u6307\u5B9A\u6DFB\u5B57\u96C6\u5408\u3092\u524A\u9664\u3059\u308B\u6700\u5C0F\
  \u8CBB\u7528"
---

各位置の基本費用と残存列内の順位別追加費用が与えられる。任意順に一点ずつ削除し、指定添字の全てを削除する最小総費用を求める。

## API

`eez::daily::remaining_rank_purchase_cost(base,surcharge,required)`

必須品以外も買ってよい場合の最小総費用。 価格・追加費用は非負 int で同じ長さ。required は 0 始まりの添字列、重複を許す。空の必須集合の答えは 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RemainingRankPurchaseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(remaining_rank_purchase_cost({1,1},{1,100},{1})==4);
}
~~~

## 成立する理由

元添字 $i$ より下位で買う品が $j$ 個なら、$i$ を買う時の 0 始まり残存順位は $i-j$ から $i$ まで選べる。選択済みの小さい添字の購入順列に $i$ を適切な位置で挿入すれば各順位を実現できる。その範囲の最安加算費用を取り、選択個数で DP する。

**関連問題：** [ABC288E](https://atcoder.jp/contests/abc288/tasks/abc288_e)
