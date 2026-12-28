---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementLisPrefixes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementLisPrefixes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneReplacementLisPrefixes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementLisPrefixes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementLisPrefixes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> one_replacement_lis_prefixes(const std::vector<int> &a)\
    \ {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n  \
    \  throw std::length_error(\"sequence too long\");\n  }\n  auto xs = a;\n  std::sort(xs.begin(),\
    \ xs.end());\n  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());\n  int\
    \ n = int(a.size()), d = int(xs.size());\n  auto query = [](const std::vector<int>\
    \ &t, int i) {\n    int res = 0;\n    for (; i > 0; i -= i & -i) {\n      res\
    \ = std::max(res, t[i]);\n    }\n    return res;\n  };\n  auto put = [&](std::vector<int>\
    \ &t, int i, int v) {\n    for (++i; i <= d; i += i & -i) {\n      t[i] = std::max(t[i],\
    \ v);\n    }\n  };\n  std::vector<int> clean(d + 1), edited(d + 1), lag(d + 1),\
    \ ending(n), ranks(n), out;\n  int best = 0, plain = 0;\n  for (int i = 0; i <\
    \ n; ++i) {\n    if (i >= 2) {\n      put(lag, ranks[i - 2], ending[i - 2]);\n\
    \    }\n    int x = int(std::lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin());\n\
    \    int y = int(std::lower_bound(xs.begin(), xs.end(), std::int64_t(a[i]) - 1)\
    \ - xs.begin());\n    int t = 1 + query(clean, x), e = std::max(t, 1 + query(edited,\
    \ x));\n    if (i) {\n      e = std::max(e, 2 + query(lag, y));\n    }\n    best\
    \ = std::max({best, e, plain + 1});\n    out.push_back(best);\n    plain = std::max(plain,\
    \ t);\n    ending[i] = t;\n    ranks[i] = x;\n    put(clean, x, t);\n    put(edited,\
    \ x, e);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneReplacementLisPrefixes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneReplacementLisPrefixes.hpp
layout: document
title: "\u4E00\u70B9\u3092\u4EFB\u610F\u306E\u6574\u6570\u306B\u7F6E\u304D\u63DB\u3048\
  \u305F\u5F8C\u306E\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u3092\u6C42\u3081\u308B"
---

整数列の各非空接頭辞で、高々一つの値を任意の整数に置換できる。得られる狭義増加部分列の最大長を求める。

## API

`eez::daily::one_replacement_lis_prefixes(a)`

出力 [i] は長さ i+1 の接頭辞に対する答え。置換値は整数全域から選べる。 各接頭辞の変更は他と独立。入力の int の範囲外の整数も数学的な置換値に含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneReplacementLisPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=one_replacement_lis_prefixes({1,8,5,6}); assert(z.back()==4);
}
~~~

## 成立する理由

変更位置が列の途中なら、その直前・直後に使う元の値は2以上離れ、添字の間も一つ以上空く。直前の一位置分を遅らせた最大値木を併用してこの条件を処理する。先頭と末尾への変更は別に加える。

**関連問題：** [ABC360G](https://atcoder.jp/contests/abc360/tasks/abc360_g)
