---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_22.cpp
    title: tests/sequence_transforms/range2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSubsequenceRunExtremes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSubsequenceRunExtremes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoSubsequenceRunExtremes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSubsequenceRunExtremes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSubsequenceRunExtremes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::pair<int, int> two_subsequence_run_extremes(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return {0, 0};\n  }\n  using P = std::pair<int, std::int64_t>;\n  using\
    \ I = std::int64_t;\n  const I empty = std::numeric_limits<I>::min();\n  std::map<I,\
    \ std::pair<int, int>> states{{empty, {0, 0}}};\n  std::set<P> low{{0, empty}},\
    \ high{{0, empty}};\n  int offset = 1;\n  for (int i = 1; i < (int)a.size(); ++i)\
    \ {\n    I x = a[i], prev = a[i - 1];\n    int mn = std::numeric_limits<int>::max(),\
    \ mx = std::numeric_limits<int>::min();\n    auto it = states.find(x);\n    if\
    \ (it != states.end()) {\n      mn = it->second.first;\n      mx = it->second.second;\n\
    \    }\n    auto l = low.begin();\n    if (l->second == x) {\n      ++l;\n   \
    \ }\n    if (l != low.end()) {\n      mn = std::min(mn, l->first + 1);\n    }\n\
    \    auto r = high.rbegin();\n    if (r->second == x) {\n      ++r;\n    }\n \
    \   if (r != high.rend()) {\n      mx = std::max(mx, r->first + 1);\n    }\n \
    \   int add = (prev != x);\n    offset += add;\n    mn -= add;\n    mx -= add;\n\
    \    auto f = states.find(prev);\n    if (f != states.end()) {\n      auto [u,\
    \ v] = f->second;\n      low.erase({u, prev});\n      high.erase({v, prev});\n\
    \      mn = std::min(mn, u);\n      mx = std::max(mx, v);\n    }\n    states[prev]\
    \ = {mn, mx};\n    low.emplace(mn, prev);\n    high.emplace(mx, prev);\n  }\n\
    \  return {offset + low.begin()->first, offset + high.rbegin()->first};\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSubsequenceRunExtremes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSubsequenceRunExtremes.hpp
layout: document
title: "\u4E8C\u90E8\u5206\u5217\u3078\u306E\u5206\u5272\u306B\u304A\u3051\u308B\u540C\
  \u5024\u9023\u7D9A\u533A\u9593\u6570\u306E\u548C\u306E\u6700\u5C0F\u30FB\u6700\u5927"
---

整数列を二色に分け、各色だけを元の順番で読む。同じ値の連続を一個と数えた二列の連数の合計について、その最小と最大を求める。

## API

`eez::daily::two_subsequence_run_extremes(a)`

最小連数・最大連数の組。各色は空でもよい。 値の範囲に制約はなく、空入力は (0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSubsequenceRunExtremes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((two_subsequence_run_extremes({1,2,1})==std::pair<int,int>{2,3}));
}
~~~

## 成立する理由

最後に使った列の末尾は直前の値なので、もう一方の末尾だけが状態になる。同じ列へ次の値を足す費用は全状態共通。別の列を選ぶ場合は、保存末尾が次の値に一致する場合とそうでない場合の両極値を集める。

**関連問題：** [CF1480D2](https://codeforces.com/contest/1480/problem/D2)
