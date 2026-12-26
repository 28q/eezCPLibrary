---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RampedAdditionMexTimeline.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RampedAdditionMexTimeline.hpp
  bundledCode: "#line 2 \"daily/algorithm/RampedAdditionMexTimeline.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RampedAdditionMexTimeline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RampedAdditionMexTimeline.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ ramped_addition_mex_timeline(const std::vector<int> &a, int rounds) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  if (rounds < 0) {\n\
    \    throw std::invalid_argument(\"negative rounds\");\n  }\n  if (rounds > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many rounds\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::vector<int>> seen(rounds + 1);\n  for (int i = 1; i <= n;\
    \ ++i) {\n    auto x = std::int64_t(a[i - 1]);\n    auto l = std::max<std::int64_t>(1,\
    \ x < 0 ? (-x + i - 1) / i : 1);\n    for (auto j = l; j <= rounds && x + j *\
    \ i < n; ++j) {\n      seen[j].push_back(static_cast<int>(x + j * i));\n    }\n\
    \  }\n  std::vector<int> last(n, -1), out;\n  for (int j = 1; j <= rounds; ++j)\
    \ {\n    for (int v : seen[j]) {\n      last[v] = j;\n    }\n    int m = 0;\n\
    \    while (m < n && last[m] == j) {\n      ++m;\n    }\n    out.push_back(m);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RampedAdditionMexTimeline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RampedAdditionMexTimeline.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ ramped_addition_mex_timeline(const std::vector<int> &a, int rounds) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  if (rounds < 0) {\n\
    \    throw std::invalid_argument(\"negative rounds\");\n  }\n  if (rounds > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many rounds\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::vector<int>> seen(rounds + 1);\n  for (int i = 1; i <= n;\
    \ ++i) {\n    auto x = std::int64_t(a[i - 1]);\n    auto l = std::max<std::int64_t>(1,\
    \ x < 0 ? (-x + i - 1) / i : 1);\n    for (auto j = l; j <= rounds && x + j *\
    \ i < n; ++j) {\n      seen[j].push_back(static_cast<int>(x + j * i));\n    }\n\
    \  }\n  std::vector<int> last(n, -1), out;\n  for (int j = 1; j <= rounds; ++j)\
    \ {\n    for (int v : seen[j]) {\n      last[v] = j;\n    }\n    int m = 0;\n\
    \    while (m < n && last[m] == j) {\n      ++m;\n    }\n    out.push_back(m);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RampedAdditionMexTimeline.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RampedAdditionMexTimeline.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u306E\u7B49\u5DEE\u52A0\u7B97\u3092\u4E00\u6589\u306B\u7E70\
  \u308A\u8FD4\u3057\u305F\u5404\u56DE\u306EMEX"
---

第 $i$ 成分（1 始まり）に毎回 $i$ を足す全列一斉更新を $M$ 回行う。各更新直後に列に含まれない最小の非負整数を求める。

## API

`eez::daily::ramped_addition_mex_timeline(a, rounds)`

第 1 回から第 $M$ 回までの MEX の列。 元の要素は任意の int。負の回数は `invalid_argument`、回数が INT_MAX/2 を超えると `length_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(M+N\log(N+2))$。

## 使用例

~~~cpp
#include "daily/algorithm/RampedAdditionMexTimeline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ramped_addition_mex_timeline({-1,-1,-6},3)==std::vector<int>({2,2,0}));
}
~~~

## 成立する理由

$N$ 要素の MEX は高々 $N$。第 $i$ 成分は毎回 $i$ 増えるので、$[0,N)$ に入る更新回は区間を成し、高々 $1+N/i$ 個。該当する回だけ値を登録する。各回の MEX を探す走査回数もその回の登録数に 1 を足したもの以下である。

**関連問題：** [ABC272E](https://atcoder.jp/contests/abc272/tasks/abc272_e)
