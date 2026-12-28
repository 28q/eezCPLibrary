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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixOrSaturationWidths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixOrSaturationWidths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SuffixOrSaturationWidths.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixOrSaturationWidths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixOrSaturationWidths.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> suffix_or_saturation_widths(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<int,\
    \ 32> next;\n  next.fill(-1);\n  std::vector<int> out(a.size());\n  for (int i\
    \ = int(a.size()) - 1; i >= 0; --i) {\n    int end = i;\n    for (int b = 0; b\
    \ < 32; ++b) {\n      if ((a[i] >> b) & 1u) {\n        next[b] = i;\n      }\n\
    \      end = std::max(end, next[b]);\n    }\n    out[i] = end - i + 1;\n  }\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SuffixOrSaturationWidths.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SuffixOrSaturationWidths.hpp
layout: document
title: "\u63A5\u5C3E\u8F9E\u306E OR \u304C\u521D\u3081\u3066\u63C3\u3046\u533A\u9593\
  \u5E45\u3092\u5168\u59CB\u70B9\u3067\u6C42\u3081\u308B"
---

非負32ビット列に対し、各左端から得られる最大ビット OR に初めて達する非空連続区間の長さを求める。

## API

`eez::daily::suffix_or_saturation_widths(a)`

長さ N の最短幅列を返す。ゼロだけの接尾辞でも幅は1。 入力型は uint32_t。空列は空を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(WN)$ 時間、返り値を除き $O(W)$ 空間（$W=32$）。

## 使用例

~~~cpp
#include "daily/algorithm/SuffixOrSaturationWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((suffix_or_saturation_widths({1,0,2})==std::vector<int>{3,2,1}));
}
~~~

## 成立する理由

右から左へ各ビットの直近の立つ位置を保つ。立ち得る全ビットを含むには、これらの最も遠い位置まで伸ばすことが必要十分である。

**関連問題：** [LC2411](https://leetcode.com/problems/smallest-subarrays-with-maximum-bitwise-or/)
