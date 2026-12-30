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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingMonochromeBoxIntake.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingMonochromeBoxIntake.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatingMonochromeBoxIntake.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingMonochromeBoxIntake.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingMonochromeBoxIntake.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> rotating_monochrome_box_intake(const std::vector<int>\
    \ &a, int m, int k) {\n  if (m < 0 || k <= 0) {\n    throw std::invalid_argument(\"\
    invalid boxes\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> out(n);\n  if (!m || !n) {\n    return out;\n\
    \  }\n  auto v = a;\n  std::sort(v.begin(), v.end());\n  v.erase(std::unique(v.begin(),\
    \ v.end()), v.end());\n  std::vector<int> ids, total(v.size()), c(v.size());\n\
    \  for (int x : a) {\n    int id = int(std::lower_bound(v.begin(), v.end(), x)\
    \ - v.begin());\n    ++total[id];\n    ids.push_back(id);\n  }\n  int used = 0,\
    \ got = 0;\n  auto edit = [&](int x, int delta) {\n    auto boxes = [&](int count)\
    \ { return count == 0 ? 0 : 1 + (count - 1) / k; };\n    int b = boxes(c[x]);\n\
    \    c[x] += delta;\n    int f = boxes(c[x]);\n    used += f - b;\n    auto full\
    \ = [&](int z) { return int(std::min<std::int64_t>(total[x], std::int64_t(z) *\
    \ k)); };\n    got += full(f) - full(b);\n  };\n  for (int l = 0, r = 0; l < n;\
    \ ++l) {\n    while (r < l + n && used < m) {\n      edit(ids[r % n], 1);\n  \
    \    ++r;\n    }\n    out[l] = got;\n    edit(ids[l], -1);\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingMonochromeBoxIntake.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingMonochromeBoxIntake.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u5404\u59CB\u70B9\u3067\u5BB9\u91CF K \u306E\u540C\
  \u5024\u30B0\u30EB\u30FC\u30D7 M \u500B\u3078\u306E\u6700\u5927\u5272\u5F53\u6570"
---

色番号列を円環上の任意の始点から1周走査する。到着した値を、同じ値だけを持つ空き容量のある群、なければ未使用群に割り当て、いずれもなければ除外する。容量 K の群 M 個への割当数を全始点について求める。

## API

`eez::daily::rotating_monochrome_box_intake(a,m,k)`

出力 i は元の i 番目を先頭にしたときの個数。 箱数は 0 以上、容量は正。色は任意の整数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RotatingMonochromeBoxIntake.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rotating_monochrome_box_intake({1,2,1,1},1,2); assert(q==std::vector<int>({2,1,2,2}));
}
~~~

## 成立する理由

箱を使い切るまでの接頭区間内にある各色 $c$ 個には $\lceil c/K\rceil$ 箱が確保される。一周後の収容は、確保した容量とその色の全個数の小さい方。右端を単調に動かし、左端の色の箱数と寄与だけを更新する。

**関連問題：** [ABC337F](https://atcoder.jp/contests/abc337/tasks/abc337_f)
