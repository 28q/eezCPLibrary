---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalProductTrace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalProductTrace.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EndRemovalProductTrace.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalProductTrace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalProductTrace.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::vector<int> end_removal_product_trace(const\
    \ std::vector<int> &a, std::string_view sides,\n                             \
    \                     int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (sides.size()\
    \ != a.size() || mod <= 0) {\n    throw std::invalid_argument(\"directions or\
    \ modulus\");\n  }\n  int n = int(a.size()), l = 0, r = n;\n  std::vector<int>\
    \ z(n);\n  for (int i = 0; i < n; ++i) {\n    if (sides[i] == 'L') {\n      z[i]\
    \ = a[l++];\n    } else if (sides[i] == 'R') {\n      z[i] = a[--r];\n    } else\
    \ {\n      throw std::invalid_argument(\"invalid direction\");\n    }\n  }\n \
    \ std::int64_t product = 1 % mod;\n  for (int i = n - 1; i >= 0; --i) {\n    product\
    \ = product * z[i] % mod;\n    if (product < 0) {\n      product += mod;\n   \
    \ }\n    z[i] = int(product);\n  }\n  return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EndRemovalProductTrace.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndRemovalProductTrace.hpp
layout: document
title: "\u5DE6\u53F3\u7AEF\u3092\u6D88\u3059\u76F4\u524D\u306E\u5168\u4F53\u7A4D\u3092\
  \u9806\u306B\u6C42\u3081\u308B"
---

整数列の左右端のどちらを消すかが順に指定される。各削除の直前に残る列の積を正の法で求める。

## API

`eez::daily::end_removal_product_trace(a,sides,mod)`

指示と同順の剰余列を返す。 指示は L または R で要素数と同じ個数。値 0・負値・合成数の法も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndRemovalProductTrace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((end_removal_product_trace({2,0,3},"LLR",7)==std::vector<int>{0,0,3}));
}
~~~

## 成立する理由

二つのポインタで消える順番を求める。削除を逆にたどれば、残った積に次の一要素を掛けるだけでよく逆元は不要。

**関連問題：** [CF1932C](https://codeforces.com/contest/1932/problem/C)
