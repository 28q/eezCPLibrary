---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualPairThresholdEnds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualPairThresholdEnds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualPairThresholdEnds.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualPairThresholdEnds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualPairThresholdEnds.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct\
    \ EqualPairWindows {\n  std::vector<int> first_end;\n  std::int64_t count = 0;\n\
    };\ninline EqualPairWindows equal_pair_threshold_ends(const std::vector<int> &a,\
    \ std::int64_t k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative pair quota\");\n  }\n  const\
    \ int n = int(a.size());\n  EqualPairWindows out{std::vector<int>(n, -1), 0};\n\
    \  int r = 0;\n  std::int64_t pairs = 0;\n  std::map<int, int> freq;\n  for (int\
    \ l = 0; l < n; ++l) {\n    while (r < n && (r == l || pairs < k)) {\n      pairs\
    \ += freq[a[r]]++;\n      ++r;\n    }\n    if (pairs >= k) {\n      out.first_end[l]\
    \ = r;\n      out.count += n - r + 1;\n    }\n    pairs -= --freq[a[l]];\n  }\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualPairThresholdEnds.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualPairThresholdEnds.hpp
layout: document
title: "\u540C\u3058\u5024\u306E\u6DFB\u5B57\u5BFE\u3092\u6240\u5B9A\u6570\u542B\u3080\
  \u6700\u77ED\u53F3\u7AEF\u3068\u5168\u533A\u9593\u6570"
---

整数列と $K$ に対し、等しい値の添字対を $K$ 組以上含む非空区間を数え、各左端で最初に成立する右端を求める。

## API

`eez::daily::equal_pair_threshold_ends(a,k)`

first_end は半開区間の右端。存在しない左端は −1。count は区間総数。 $K\ge0$。重なる対も数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualPairThresholdEnds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_pair_threshold_ends({1,1,1},2).count==1);
}
~~~

## 成立する理由

窓に値を足すと、その値の追加前頻度だけ対が増える。左端を外すと削除後の頻度だけ減る。右端を戻さずに走査できる。

**関連問題：** [LC2537](https://leetcode.com/problems/count-the-number-of-good-subarrays/)
