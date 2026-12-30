---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_24.cpp
    title: tests/sequence_transforms/range2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t replicated_interval_overlap_growth(int copies,\
    \ int l1, int r1, int l2, int r2,\n                                          \
    \             std::int64_t k) {\n  using I = std::int64_t;\n  using U = std::uint64_t;\n\
    \  if (copies < 1 || l1 > r1 || l2 > r2 || k < 0) {\n    throw std::invalid_argument(\"\
    invalid intervals or target\");\n  }\n  I h = static_cast<I>(std::max(r1, r2))\
    \ - std::min(l1, l2);\n  I cross = static_cast<I>(std::min(r1, r2)) - std::max(l1,\
    \ l2);\n  U overlap = static_cast<U>(std::max<I>(0, cross)), gap = static_cast<U>(std::max<I>(0,\
    \ -cross)),\n    cap = static_cast<U>(h) - overlap, n = copies;\n  U baseline\
    \ = n * overlap;\n  if (baseline >= static_cast<U>(k)) {\n    return 0;\n  }\n\
    \  U need = static_cast<U>(k) - baseline, limit = static_cast<U>(std::numeric_limits<I>::max())\
    \ + 1,\n    best = limit;\n  U edge = cap ? need / cap : 1;\n  for (U count :\
    \ std::array<U, 4>{1, n, std::clamp<U>(edge, 1, n), std::clamp<U>(edge + 1, 1,\
    \ n)}) {\n    U first = count * gap, cheap = count * cap, rest = cheap >= need\
    \ ? 0 : need - cheap;\n    U value = first;\n    if (need >= limit - value) {\n\
    \      value = limit;\n    } else {\n      value += need;\n    }\n    if (rest\
    \ >= limit - value) {\n      value = limit;\n    } else {\n      value += rest;\n\
    \    }\n    best = std::min(best, value);\n  }\n  if (best == limit) {\n    throw\
    \ std::overflow_error(\"extension cost\");\n  }\n  return static_cast<I>(best);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
layout: document
title: "\u540C\u3058\u533A\u9593\u5BFE\u3092 N \u7D44\u7528\u610F\u3057\u5171\u901A\
  \u533A\u9593\u9577\u306E\u548C\u3092\u5897\u3084\u3059\u6700\u5C0F\u7AEF\u70B9\u79FB\
  \u52D5\u8CBB\u7528"
---

同じ二つの区間を $N$ 組用意する。単位費用で選んだ一区間の片端を一だけ外へ伸ばし、対応ペアごとの共通長の合計を $K$ 以上にする最少費用を求める。

## API

`eez::daily::replicated_interval_overlap_growth(copies,l1,r1,l2,r2,k)`

必要な最少費用。長さは幾何学的な差で、共通端点だけの長さは零。 複製数は正の int、端点は int、$K$ は非負 int64_t。答えが int64_t に入らなければ overflow_error。

**計算量：** $O(1)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(replicated_interval_overlap_growth(2,0,1,3,4,2)==4);
}
~~~

## 成立する理由

未接触の組には接触までの距離を最初に払う。接触後は二つの外端の間を使い切るまで共通長の単価一、それを越すと二。使用組数を決めた総費用は折れ線になるため、一組・全組と単価一の供給が需要に届く境界を調べればよい。

**関連問題：** [CF1389D](https://codeforces.com/contest/1389/problem/D)
