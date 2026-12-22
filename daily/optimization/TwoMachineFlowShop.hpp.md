---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_partition_and_order.cpp
    title: tests/daily_partition_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/TwoMachineFlowShop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/TwoMachineFlowShop.hpp
  bundledCode: "#line 2 \"daily/optimization/TwoMachineFlowShop.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/TwoMachineFlowShop.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct FlowShopJob { std::uint64_t first, second; };\n\nstruct TwoMachineFlowShopResult\
    \ {\n    std::uint64_t makespan;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ first_finish, second_finish; // indexed by original job ID\n};\n\ninline TwoMachineFlowShopResult\
    \ two_machine_flow_shop(std::span<const FlowShopJob> jobs) {\n    TwoMachineFlowShopResult\
    \ ans{0, {}, std::vector<std::uint64_t>(jobs.size()),\n                      \
    \         std::vector<std::uint64_t>(jobs.size())};\n    for (std::size_t i =\
    \ 0; i < jobs.size(); ++i) ans.order.push_back(i);\n    std::sort(ans.order.begin(),\
    \ ans.order.end(), [&](std::size_t i, std::size_t j) {\n        const auto a =\
    \ jobs[i], b = jobs[j];\n        const bool early_a = a.first <= a.second, early_b\
    \ = b.first <= b.second;\n        if (early_a != early_b) return early_a;\n  \
    \      const auto x = early_a ? a.first : a.second, y = early_b ? b.first : b.second;\n\
    \        if (x == y) return i < j;\n        return early_a ? x < y : x > y;\n\
    \    });\n    const auto add = [](std::uint64_t x, std::uint64_t y) {\n      \
    \  if (x > std::numeric_limits<std::uint64_t>::max() - y)\n            throw std::overflow_error(\"\
    flow shop makespan\");\n        return x + y;\n    };\n    std::uint64_t first\
    \ = 0, second = 0;\n    for (auto i : ans.order) {\n        first = add(first,\
    \ jobs[i].first);\n        second = add(std::max(first, second), jobs[i].second);\n\
    \        ans.first_finish[i] = first;\n        ans.second_finish[i] = second;\n\
    \    }\n    ans.makespan = second;\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/TwoMachineFlowShop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/TwoMachineFlowShop.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct FlowShopJob { std::uint64_t first, second; };\n\nstruct TwoMachineFlowShopResult\
    \ {\n    std::uint64_t makespan;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ first_finish, second_finish; // indexed by original job ID\n};\n\ninline TwoMachineFlowShopResult\
    \ two_machine_flow_shop(std::span<const FlowShopJob> jobs) {\n    TwoMachineFlowShopResult\
    \ ans{0, {}, std::vector<std::uint64_t>(jobs.size()),\n                      \
    \         std::vector<std::uint64_t>(jobs.size())};\n    for (std::size_t i =\
    \ 0; i < jobs.size(); ++i) ans.order.push_back(i);\n    std::sort(ans.order.begin(),\
    \ ans.order.end(), [&](std::size_t i, std::size_t j) {\n        const auto a =\
    \ jobs[i], b = jobs[j];\n        const bool early_a = a.first <= a.second, early_b\
    \ = b.first <= b.second;\n        if (early_a != early_b) return early_a;\n  \
    \      const auto x = early_a ? a.first : a.second, y = early_b ? b.first : b.second;\n\
    \        if (x == y) return i < j;\n        return early_a ? x < y : x > y;\n\
    \    });\n    const auto add = [](std::uint64_t x, std::uint64_t y) {\n      \
    \  if (x > std::numeric_limits<std::uint64_t>::max() - y)\n            throw std::overflow_error(\"\
    flow shop makespan\");\n        return x + y;\n    };\n    std::uint64_t first\
    \ = 0, second = 0;\n    for (auto i : ans.order) {\n        first = add(first,\
    \ jobs[i].first);\n        second = add(std::max(first, second), jobs[i].second);\n\
    \        ans.first_finish[i] = first;\n        ans.second_finish[i] = second;\n\
    \    }\n    ans.makespan = second;\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/TwoMachineFlowShop.hpp
  requiredBy:
  - tests/daily_partition_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/TwoMachineFlowShop.hpp
layout: document
title: "2\u6A5F\u68B0\u30D5\u30ED\u30FC\u30B7\u30E7\u30C3\u30D7\u306E\u6700\u77ED\u5B8C\
  \u4E86\u6642\u523B"
---

各仕事が機械 $1$、機械 $2$ の順に処理される。全仕事を終える時刻が最小となる実施順を求める。

## API

- `two_machine_flow_shop(jobs)`：各仕事を `FlowShopJob{first, second}` で指定する。
- `makespan` は全仕事の完了時刻、`order` は元の0始まりの仕事番号の実施順（両機械で同じ順）。`first_finish[i]`、`second_finish[i]` は元の仕事 $i$ の各機械での完了時刻。

## 使用例

第1工程が短い仕事1を先に置くと、両工程が時刻6で完了する。完了時刻配列は元の入力順。

~~~cpp
#include "daily/optimization/TwoMachineFlowShop.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const FlowShopJob jobs[]{ {4,1}, {1,4}};
    const auto r = two_machine_flow_shop(jobs);
    assert(r.makespan == 6 && r.order[0] == 1);
    assert(r.second_finish[0] == 6 && r.second_finish[1] == 5);
}
~~~

## 制約（適用条件）

- 各機械は同時に一つだけ処理できる。同じ仕事の二つの工程は重ねない。開始時刻の制約と工程の中断はない。
- 処理時間は符号なし64ビット（$0$ 可）。最小完了時刻が `uint64_t` で表せなければ `std::overflow_error`。仕事が0件なら完了時刻は0で、順序と完了時刻配列は空。
- Johnson則により、第1工程が第2工程以下の仕事を前半に、第1工程が長い仕事を後半に置く。前半は第1工程の昇順、後半は第2工程の降順。
  $N$ を仕事数として、時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$。
