---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedQuotaRepayment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedQuotaRepayment.hpp
  bundledCode: "#line 2 \"daily/algorithm/GroupedQuotaRepayment.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedQuotaRepayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedQuotaRepayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> grouped_quota_repayment(std::uint64_t\
    \ amount,\n                                                            std::uint64_t\
    \ days,\n                                                            std::uint64_t\
    \ minimum,\n                                                            std::uint64_t\
    \ cap) {\n  if (!minimum) {\n    throw std::invalid_argument(\"positive minimum\
    \ required\");\n  }\n  if (!cap || (amount && !days)) {\n    return std::nullopt;\n\
    \  }\n  if (!amount) {\n    return cap;\n  }\n  auto ok = [&](std::uint64_t x)\
    \ {\n    auto left = amount, time = days;\n    while (left && time) {\n      auto\
    \ y = left / x;\n      if (y <= minimum) {\n        return left / minimum + (left\
    \ % minimum != 0) <= time;\n      }\n      auto same = (left - y * x) / y + 1;\n\
    \      auto take = std::min(same, time);\n      left -= take * y;\n      time\
    \ -= take;\n    }\n    return !left;\n  };\n  std::uint64_t lo = 1, hi = cap;\n\
    \  while (lo < hi) {\n    auto delta = hi - lo, m = lo + delta / 2 + delta % 2;\n\
    \    if (ok(m)) {\n      lo = m;\n    } else {\n      hi = m - 1;\n    }\n  }\n\
    \  return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedQuotaRepayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedQuotaRepayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> grouped_quota_repayment(std::uint64_t\
    \ amount,\n                                                            std::uint64_t\
    \ days,\n                                                            std::uint64_t\
    \ minimum,\n                                                            std::uint64_t\
    \ cap) {\n  if (!minimum) {\n    throw std::invalid_argument(\"positive minimum\
    \ required\");\n  }\n  if (!cap || (amount && !days)) {\n    return std::nullopt;\n\
    \  }\n  if (!amount) {\n    return cap;\n  }\n  auto ok = [&](std::uint64_t x)\
    \ {\n    auto left = amount, time = days;\n    while (left && time) {\n      auto\
    \ y = left / x;\n      if (y <= minimum) {\n        return left / minimum + (left\
    \ % minimum != 0) <= time;\n      }\n      auto same = (left - y * x) / y + 1;\n\
    \      auto take = std::min(same, time);\n      left -= take * y;\n      time\
    \ -= take;\n    }\n    return !left;\n  };\n  std::uint64_t lo = 1, hi = cap;\n\
    \  while (lo < hi) {\n    auto delta = hi - lo, m = lo + delta / 2 + delta % 2;\n\
    \    if (ok(m)) {\n      lo = m;\n    } else {\n      hi = m - 1;\n    }\n  }\n\
    \  return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GroupedQuotaRepayment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GroupedQuotaRepayment.hpp
layout: document
title: "\u6B8B\u91CF\u306B\u6BD4\u4F8B\u3059\u308B\u65E5\u6B21\u5F15\u304D\u843D\u3068\
  \u3057\u306E\u6700\u5927\u9664\u6570\u3092\u6C42\u3081\u308B"
---

残量 $D$ から毎日、現在残量を除数 $X$ で割った商と最低日量 $M$ の大きい方だけを引く（0 を下回ると終了）。$K$ 日以内に終える正の除数のうち指定上限以下で最大のものを求める。

## API

`eez::daily::grouped_quota_repayment(amount, days, minimum, max_divisor)`

最大の除数。正の上限が無いか期日内に終えられない場合は `nullopt`。 全量は `uint64_t`。最低日量 0 は `invalid_argument`。商と残量を整数のまま扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 除数上限 $U$ に対し時間 $O((1+\sqrt D)\log(U+2))$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/GroupedQuotaRepayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(grouped_quota_repayment(10,4,2,10)==2);
}
~~~

## 成立する理由

除数を上げると各日の残量は減りにくくなるので可否で二分探索できる。ある日の商 $y>M$ は残量が $yX$ を下回るまで変わらないため、その日数をまとめて消費する。商が $\sqrt{D}$ 以上の日は高々 $\sqrt D$ 日で、それ未満の異なる商も高々 $\sqrt D$ 個である。

**関連問題：** [USACO 2020 January Silver Loan Repayment](https://usaco.org/index.php?page=viewproblem2&cpid=991)
