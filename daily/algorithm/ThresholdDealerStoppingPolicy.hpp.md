---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdDealerStoppingPolicy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdDealerStoppingPolicy.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThresholdDealerStoppingPolicy.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdDealerStoppingPolicy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdDealerStoppingPolicy.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdDealerPolicy\
    \ {\n  std::vector<long double> win;\n  std::vector<bool> stop;\n};\ninline ThresholdDealerPolicy\
    \ threshold_dealer_stopping_policy(int n, int l, int d) {\n  if (l < 1 || l >\
    \ n || d < 1) {\n    throw std::invalid_argument(\"invalid die game\");\n  }\n\
    \  if (std::max(n, d) > std::numeric_limits<int>::max() / 4) {\n    throw std::length_error(\"\
    score too large\");\n  }\n  std::vector<long double> reach(l + d), mass(n + 1);\n\
    \  reach[0] = 1;\n  long double active = 1;\n  for (int i = 1; i < l + d; ++i)\
    \ {\n    reach[i] = std::clamp(active / d, 0.0L, 1.0L);\n    if (i < l) {\n  \
    \    active += reach[i];\n    }\n    if (i - d >= 0 && i - d < l) {\n      active\
    \ -= reach[i - d];\n    }\n  }\n  long double bust = 0;\n  for (int y = l; y <\
    \ l + d; ++y) {\n    if (y > n) {\n      bust += reach[y];\n    } else {\n   \
    \   mass[y] = reach[y];\n    }\n  }\n  long double less = 0;\n  for (auto &x :\
    \ mass) {\n    long double prev = x;\n    x = std::clamp(bust + less, 0.0L, 1.0L);\n\
    \    less += prev;\n  }\n  ThresholdDealerPolicy out{std::vector<long double>(n\
    \ + 1), std::vector<bool>(n + 1)};\n  long double sum = 0;\n  for (int s = n;\
    \ s >= 0; --s) {\n    long double roll = std::clamp(sum / d, 0.0L, 1.0L);\n  \
    \  out.stop[s] = mass[s] >= roll;\n    out.win[s] = std::max(mass[s], roll);\n\
    \    sum += out.win[s];\n    if (s + d <= n) {\n      sum -= out.win[s + d];\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdDealerStoppingPolicy.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdDealerStoppingPolicy.hpp
layout: document
title: "\u30C7\u30A3\u30FC\u30E9\u30FC\u306E\u505C\u6B62\u6761\u4EF6\u3068\u30D0\u30FC\
  \u30B9\u30C8\u4E0A\u9650\u304B\u3089\u6700\u9069\u505C\u6B62\u65B9\u91DD\u3092\u6C42\
  \u3081\u308B"
---

公平な $D$ 面サイコロの目を加えるゲームで、ディーラーは $L$ 点以上で停止する。自分は $N$ 点超過で負け、そうでなければ相手の超過または自分の厳密な高得点で勝つ。各点数での最大勝率と停止・続行を求める。

## API

`eez::daily::threshold_dealer_stopping_policy(n,l,d)`

win[s] は自分が s 点での勝率、stop[s] は停止を選んでよいか。 $1\le L\le N$、$D\ge1$。出目は 1 から $D$。同点は負け。浮動小数点計算なので同一勝率の境界では微差があり得る。

**計算量：** $O(N+L+D)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdDealerStoppingPolicy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=threshold_dealer_stopping_policy(3,2,2); assert(q.win[0]>0.46874L && q.win[0]<0.46876L);
}
~~~

## 成立する理由

ディーラーは一度通った合計には戻らない。到達確率を直近 $D$ 個の未停止状態の和で順算する。自分については停止した場合の勝率と、次の $D$ 得点の最適値の平均を後ろから比較する。

**関連問題：** [ABC342F](https://atcoder.jp/contests/abc342/tasks/abc342_f)
