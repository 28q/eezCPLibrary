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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedTwoSidedQuotaGuests.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> ordered_two_sided_quota_guests(const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (auto\
    \ [l, r] : a) {\n    if (l < 0 || r < 0) {\n      throw std::invalid_argument(\"\
    negative quota\");\n    }\n  }\n  int n = (int)a.size();\n  auto scan = [&](int\
    \ k, std::vector<int> *out) {\n    int used = 0;\n    for (int i = 0; i < n &&\
    \ used < k; ++i) {\n      auto [l, r] = a[i];\n      if (used <= l && k - used\
    \ - 1 <= r) {\n        ++used;\n        if (out) {\n          out->push_back(i);\n\
    \        }\n      }\n    }\n    return used == k;\n  };\n  int lo = 0, hi = n\
    \ + 1;\n  while (hi - lo > 1) {\n    int m = lo + (hi - lo) / 2;\n    if (scan(m,\
    \ nullptr)) {\n      lo = m;\n    } else {\n      hi = m;\n    }\n  }\n  std::vector<int>\
    \ out;\n  scan(lo, &out);\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
  requiredBy:
  - tests/sequence_transforms/range2_22.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
layout: document
title: "\u524D\u5F8C\u306E\u8A31\u5BB9\u4EBA\u6570\u3092\u5B88\u3063\u3066\u62DB\u3051\
  \u308B\u6700\u5927\u306E\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\u308B"
---

順序のある候補者に、自分より前と後に招いてよい人数の上限がそれぞれ与えられる。全員の上限を満たす招待者数を最大化する。

## API

`eez::daily::ordered_two_sided_quota_guests(quotas)`

元の順序に並べた招待者の0始まり添字。 各組は (前の上限,後ろの上限) で、負値は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、結果を除いて $O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedTwoSidedQuotaGuests.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_two_sided_quota_guests({ {0,1},{0,0},{1,0} }); assert((p==std::vector<int>{0,2}));
}
~~~

## 成立する理由

人数 $k$ を決めれば、次の参加者に必要な前後の人数はその順位から決まる。条件を満たす最初の候補を採用しても後ろの選択肢は減らない。任意の参加者を一人減らしても残りの条件は緩むので最適人数を二分できる。

**関連問題：** [CF1610C](https://codeforces.com/contest/1610/problem/C)
