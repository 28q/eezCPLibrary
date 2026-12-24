---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnEraseCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnEraseCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnEraseCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnEraseCount.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    inline std::optional<std::uint32_t> row_column_erase_count(const Bits &g, int\
    \ k,\n                                                           std::uint32_t\
    \ mod = 1000000007) {\n    auto [h, w] = detail::bits(g);\n    if (!mod)\n   \
    \     throw std::invalid_argument(\"zero modulus\");\n    int small = std::min(h,\
    \ w), longer = std::max(h, w);\n    if (k < 0 || k > h * w)\n        return 0;\n\
    \    if (small > 16)\n        return std::nullopt;\n    std::uint64_t ans = 0;\n\
    \    std::vector<int> sum(longer);\n    std::vector<std::uint32_t> dp(static_cast<std::size_t>(k)\
    \ + 1);\n    for (int m = 0; m < (1 << small); ++m) {\n        if (m) {\n    \
    \        int bit = std::countr_zero(static_cast<unsigned>(m)), sign = ((m ^ (m\
    \ >> 1)) >> bit & 1) ? 1 : -1;\n            for (int j = 0; j < longer; ++j)\n\
    \                if ((h <= w ? g[bit][j] : g[j][bit]) == '1')\n              \
    \      sum[j] += sign;\n        }\n        std::fill(dp.begin(), dp.end(), 0);\n\
    \        dp[0] = 1 % mod;\n        for (int x : sum)\n            for (int v =\
    \ k; v >= x; --v)\n                dp[v] = (std::uint64_t(dp[v]) + dp[v - x])\
    \ % mod;\n        ans = (ans + dp[k]) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowColumnEraseCount.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowColumnEraseCount.hpp
layout: document
title: "\u884C\u30FB\u5217\u3092\u6D88\u3057\u3066\u9ED2\u30DE\u30B9\u3092\u3061\u3087\
  \u3046\u3069 K \u500B\u6B8B\u3059\u65B9\u6CD5\u6570"
---

二値盤から任意の行と列をそれぞれ選んで消す。残った黒マスが $K$ 個になる削除集合の個数を求める。

## API

`row_column_erase_count(P,K,mod=1000000007)`（名前空間 `eez::daily::board`）

各行・列は高々一回削除。同じ残存模様になる別の選択は別解。正の `uint32_t` を法とし、短辺が16を超える未対応入力は `nullopt`（自明な範囲外の $K$ は0）。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowColumnEraseCount.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto x=row_column_erase_count({"1"},0,17); assert(x && *x==3);
}
~~~
{% endraw %}

## 判定の根拠

短辺の残し方をグレイ順で一枚ずつ切り替える。長辺の各線に残る黒数を $c$ とすると、その線の採否は生成関数に $1+x^c$ を掛けることに対応する。$c=0$ でも二択ある。

## 計算量と契約

短辺 $S$、長辺 $L$ について時間 $O(2^S (L+1)(K+1))$、追加領域 $O(L+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
