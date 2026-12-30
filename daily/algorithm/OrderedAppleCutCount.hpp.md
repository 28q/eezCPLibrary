---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedAppleCutCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedAppleCutCount.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedAppleCutCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedAppleCutCount.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Cut off a nonempty top or left slice, keep the bottom-right piece. Each final\
    \ slice needs >=1 apple.\ninline std::uint32_t ordered_apple_cut_count(const Bits\
    \ &p, int pieces, std::uint32_t mod) {\n    if (pieces <= 0 || !mod)\n       \
    \ throw std::invalid_argument(\"positive count and modulus required\");\n    auto\
    \ [h, w] = detail::bits(p);\n    if (!h || !w)\n        return 0;\n    int n =\
    \ h * w, ones = 0;\n    std::vector<int> lo_r(n, h), lo_c(n, w);\n    std::vector<std::uint32_t>\
    \ d(n);\n    for (int i = h - 1; i >= 0; --i)\n        for (int j = w - 1; j >=\
    \ 0; --j) {\n            int k = i * w + j;\n            if (p[i][j] == '1') {\n\
    \                ++ones;\n                lo_r[k] = i;\n                lo_c[k]\
    \ = j;\n            }\n            if (i + 1 < h) {\n                lo_r[k] =\
    \ std::min(lo_r[k], lo_r[k + w]);\n                lo_c[k] = std::min(lo_c[k],\
    \ lo_c[k + w]);\n            }\n            if (j + 1 < w) {\n               \
    \ lo_r[k] = std::min(lo_r[k], lo_r[k + 1]);\n                lo_c[k] = std::min(lo_c[k],\
    \ lo_c[k + 1]);\n            }\n            d[k] = (lo_r[k] < h) ? 1 % mod : 0;\n\
    \        }\n    if (pieces > ones || pieces > std::int64_t(h) + w - 1)\n     \
    \   return 0;\n    auto add = [&](std::uint32_t a, std::uint32_t b) {\n      \
    \  return static_cast<std::uint32_t>((std::uint64_t(a) + b) % mod);\n    };\n\
    \    std::vector<std::uint32_t> down(n), right(n);\n    for (int k = 2; k <= pieces;\
    \ ++k) {\n        for (int i = h - 1; i >= 0; --i)\n            for (int j = w\
    \ - 1; j >= 0; --j) {\n                int x = i * w + j;\n                down[x]\
    \ = add(d[x], i + 1 < h ? down[x + w] : 0);\n                right[x] = add(d[x],\
    \ j + 1 < w ? right[x + 1] : 0);\n            }\n        for (int i = 0; i < h;\
    \ ++i)\n            for (int j = 0; j < w; ++j) {\n                int x = i *\
    \ w + j;\n                d[x] = add(lo_r[x] < h - 1 ? down[(lo_r[x] + 1) * w\
    \ + j] : 0,\n                           lo_c[x] < w - 1 ? right[i * w + lo_c[x]\
    \ + 1] : 0);\n            }\n    }\n    return d[0];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedAppleCutCount.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedAppleCutCount.hpp
layout: document
title: "\u5404\u7247\u304C1\u30BB\u30EB\u4EE5\u4E0A\u3092\u542B\u3080\u4E8C\u5024\u76E4\
  \u306E K \u7247\u3078\u306E\u4E0A\u30FB\u5DE6\u9010\u6B21\u5207\u65AD\u9806\u6570"
---

りんごのあるセルを 1 で表す。毎回、手元の長方形から上側または左側を切って渡し、右下を含む側を残す。最終的な $K$ 片すべてにりんごが一個以上ある切断順の数を求める。

## API

`ordered_apple_cut_count(p,pieces,mod)`（名前空間 `eez::daily::board`）

正の `uint32_t` の法で返す。手順順序を区別し、最後の一片も有効でなければならない。剰余が零でも実際の解がないとは限らない。空盤面は零。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedAppleCutCount.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    assert(ordered_apple_cut_count({"11","11"},2,1000)==2);
}
~~~
{% endraw %}

## 判定の根拠

状態は現在の右下部分行列の左上と残りの片数。横に切れる境界は、その部分行列の最初のりんご行より下の全境界、縦も同様。残り片数が一つ小さい DP の縦・横累積和を作ると、各向きの遷移和を定数時間で得られる。

## 計算量と契約

時間 $O(KHW)$、追加空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
