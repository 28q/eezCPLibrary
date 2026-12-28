---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestMeanWindowByStart.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestMeanWindowByStart.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BestMeanWindowByStart.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestMeanWindowByStart.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestMeanWindowByStart.hpp.html\n\
    #pragma once\n#include \"../math/RationalCompare.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct BestStartMean {\n  std::int64_t sum;\n  int end;\n};\n\
    inline std::vector<BestStartMean> best_mean_window_by_start(const std::vector<int>\
    \ &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = int(a.size());\n\
    \  struct B {\n    std::int64_t sum;\n    int len;\n  };\n  std::vector<B> stack;\n\
    \  std::vector<BestStartMean> out(n);\n  for (int i = n; i-- > 0;) {\n    B b{a[i],\
    \ 1};\n    while (!stack.empty() &&\n           rational_compare(b.sum, b.len,\
    \ stack.back().sum, stack.back().len) <= 0) {\n      b.sum += stack.back().sum;\n\
    \      b.len += stack.back().len;\n      stack.pop_back();\n    }\n    stack.push_back(b);\n\
    \    out[i] = {b.sum, i + b.len};\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/BestMeanWindowByStart.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestMeanWindowByStart.hpp
layout: document
title: "\u5404\u59CB\u70B9\u304B\u3089\u306E\u6700\u5927\u5E73\u5747\u533A\u9593\u3068\
  \u7D42\u7AEF\u3092\u6C42\u3081\u308B"
---

整数列の各位置 $l$ に対して、そこから始まる非空連続区間の平均が最大になる右端を求める。

## API

`eez::daily::best_mean_window_by_start(a)`

返り値の sum は区間和、end は半開終端。同率なら最も長い区間。 平均値は sum/(end−l) として正確に取り出せる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の64ビット有理比較、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BestMeanWindowByStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=best_mean_window_by_start({1,5,3}); assert(z[0].sum==9 && z[0].end==3);
}
~~~

## 成立する理由

右側の列を平均が厳密に下がるブロックに分けると、先頭ブロック全体が最良の接頭辞になる。新しい項を左に付け、次ブロックの平均の方が高いか等しいうちは吸収しても平均は下がらない。各ブロックは一度だけ取り出す。

**関連問題：** [ABC341G](https://atcoder.jp/contests/abc341/tasks/abc341_g)
