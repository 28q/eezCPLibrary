---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_and_sequence_optimization.cpp
    title: tests/daily_geometric_and_sequence_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MinimumCapitalSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MinimumCapitalSchedule.hpp
  bundledCode: "#line 2 \"daily/optimization/MinimumCapitalSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MinimumCapitalSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CapitalTransaction { std::uint64_t payment,\
    \ cashback; };\nstruct MinimumCapitalResult {\n    std::uint64_t capital;\n  \
    \  std::vector<std::size_t> order;\n};\n\ninline MinimumCapitalResult minimum_capital_schedule(\n\
    \    std::span<const CapitalTransaction> transactions) {\n    using U = std::uint64_t;\n\
    \    U payments=0;\n    for (auto t:transactions) {\n        if (t.payment>std::numeric_limits<U>::max()-payments)\n\
    \            throw std::overflow_error(\"transaction payment sum\");\n       \
    \ payments+=t.payment;\n    }\n    MinimumCapitalResult result{0,std::vector<std::size_t>(transactions.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=transactions[i],b=transactions[j];\n      \
    \  const bool gain=a.payment<=a.cashback, gain_b=b.payment<=b.cashback;\n    \
    \    if (gain!=gain_b) return gain;\n        const U x=gain?a.payment:a.cashback,\
    \ y=gain?b.payment:b.cashback;\n        if (x==y) return i<j;\n        return\
    \ gain?x<y:x>y;\n    });\n    for (auto i=result.order.size();i--;) {\n      \
    \  const auto t=transactions[result.order[i]];\n        result.capital=t.payment+(result.capital>t.cashback?result.capital-t.cashback:0);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MinimumCapitalSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MinimumCapitalSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CapitalTransaction { std::uint64_t payment,\
    \ cashback; };\nstruct MinimumCapitalResult {\n    std::uint64_t capital;\n  \
    \  std::vector<std::size_t> order;\n};\n\ninline MinimumCapitalResult minimum_capital_schedule(\n\
    \    std::span<const CapitalTransaction> transactions) {\n    using U = std::uint64_t;\n\
    \    U payments=0;\n    for (auto t:transactions) {\n        if (t.payment>std::numeric_limits<U>::max()-payments)\n\
    \            throw std::overflow_error(\"transaction payment sum\");\n       \
    \ payments+=t.payment;\n    }\n    MinimumCapitalResult result{0,std::vector<std::size_t>(transactions.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=transactions[i],b=transactions[j];\n      \
    \  const bool gain=a.payment<=a.cashback, gain_b=b.payment<=b.cashback;\n    \
    \    if (gain!=gain_b) return gain;\n        const U x=gain?a.payment:a.cashback,\
    \ y=gain?b.payment:b.cashback;\n        if (x==y) return i<j;\n        return\
    \ gain?x<y:x>y;\n    });\n    for (auto i=result.order.size();i--;) {\n      \
    \  const auto t=transactions[result.order[i]];\n        result.capital=t.payment+(result.capital>t.cashback?result.capital-t.cashback:0);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MinimumCapitalSchedule.hpp
  requiredBy:
  - tests/daily_geometric_and_sequence_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MinimumCapitalSchedule.hpp
layout: document
title: "\u53D6\u5F15\u3092\u5B8C\u9042\u3059\u308B\u305F\u3081\u306E\u6700\u5C0F\u521D\
  \u671F\u8CC7\u91D1"
---

各取引での先払い額と、その直後に得る還元額が与えられる。全取引を並べ替え、途中で残高が負にならないために必要な初期資金を最小にする。

## API

- `minimum_capital_schedule(transactions)`：各取引は `CapitalTransaction{payment,cashback}`。最小初期資金 `capital` と元の取引の0始まり番号を並べた実行順 `order` を返す。空なら `capital=0`、`order` は空。

## 使用例

初期資金6で取引1から始めると、還元後に残高が8になり、取引0の支払いができる。

~~~cpp
#include "daily/optimization/MinimumCapitalSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const CapitalTransaction trades[]{ {8,1}, {3,5}};
    const auto r = minimum_capital_schedule(trades);
    assert(r.capital == 6 && r.order[0] == 1 && r.order[1] == 0);
}
~~~

## 制約（適用条件）

- 先払い額・還元額はそれぞれ符号なし64ビット。全先払い額の合計がその型に収まらなければ、最適値の大小に関係なく `std::overflow_error`。還元額の合計には上限を置かず、残高の累積も計算しない。
- 残高が減らない取引を先払い額の昇順、その後に残高が減る取引を還元額の降順で実施する。各組でソートのキーが同値なら元の入力順を保つ。後ろから次に必要な残高を計算する。$N\ge2$ で時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間。
