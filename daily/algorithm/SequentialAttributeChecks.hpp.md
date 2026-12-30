---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_32.cpp
    title: tests/sequence_transforms/range2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SequentialAttributeChecks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequentialAttributeChecks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SequentialAttributeChecks.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequentialAttributeChecks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SequentialAttributeChecks.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int sequential_attribute_checks(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int total = int(std::count(a.begin(),\
    \ a.end(), 0)), z = 0;\n  std::vector<int> dp(total + 1), diff(total + 2);\n \
    \ auto flush = [&]() {\n    int gain = 0;\n    for (int j = 0; j <= z; ++j) {\n\
    \      gain += diff[j];\n      diff[j] = 0;\n      dp[j] += gain;\n    }\n   \
    \ diff[z + 1] = 0;\n  };\n  for (int x : a) {\n    if (x == 0) {\n      flush();\n\
    \      dp[z + 1] = dp[z];\n      for (int j = z; j > 0; --j) {\n        dp[j]\
    \ = std::max(dp[j], dp[j - 1]);\n      }\n      ++z;\n    } else if (x > 0 &&\
    \ x <= z) {\n      ++diff[x];\n      --diff[z + 1];\n    } else if (x < 0 && x\
    \ >= -z) {\n      ++diff[0];\n      --diff[z + x + 1];\n    }\n  }\n  flush();\n\
    \  return *std::max_element(dp.begin(), dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SequentialAttributeChecks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SequentialAttributeChecks.hpp
layout: document
title: "\u4E8C\u5909\u6570\u3078\u306E\u5358\u4F4D\u5897\u52A0\u5272\u5F53\u306B\u3088\
  \u308B\u6642\u7CFB\u5217\u306E\u4E0B\u9650\u5236\u7D04\u5145\u8DB3\u6570\u6700\u5927\
  \u5316"
---

時系列の整数列を処理する。0 なら二つの変数の片方を1増やす。正の値は第1変数、負の値は第2変数への下限制約（絶対値）とし、充足した制約数を最大化する。

## API

`eez::daily::sequential_attribute_checks(events)`

条件を満たした回数の最大値を返す。能力はともに 0 から開始する。 獲得点の再配分は不可。INT_MIN の条件も安全に処理する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+Z^2)$ 時間、$O(Z)$ 空間。$Z$ は配点イベントの数。

## 使用例

~~~cpp
#include "daily/algorithm/SequentialAttributeChecks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sequential_attribute_checks({0,1,-1,0,2})==2);
}
~~~

## 成立する理由

獲得済みの点数が固定なら第一能力を決めるだけで第二能力も定まる。次の配点までの各条件は、満たす配分の連続範囲に 1 を足す差分更新になる。配点時だけ左右二つの遷移を比較する。

**関連問題：** [CF2025D](https://codeforces.com/contest/2025/problem/D)
