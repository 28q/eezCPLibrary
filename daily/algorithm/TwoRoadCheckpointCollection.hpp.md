---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoadCheckpointCollection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoadCheckpointCollection.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoRoadCheckpointCollection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoadCheckpointCollection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CollectionRoadRun {\n    int road;\n    std::size_t\
    \ left, right;\n};\nstruct CheckpointCollectionPlan {\n    std::int64_t gain;\n\
    \    std::vector<CollectionRoadRun> runs;\n};\n// Traverse increasing roads from\
    \ start to end, switching only at shared values.\n// Every visited number, including\
    \ a shared checkpoint, scores once.\ninline std::optional<CheckpointCollectionPlan>\n\
    two_road_checkpoint_collection(std::span<const int> a, std::span<const int> b)\
    \ {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()) ||\n    \
    \    b.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    road length\");\n    for (std::size_t i = 1; i < a.size(); ++i)\n        if (a[i]\
    \ <= a[i - 1])\n            return std::nullopt;\n    for (std::size_t i = 1;\
    \ i < b.size(); ++i)\n        if (b[i] <= b[i - 1])\n            return std::nullopt;\n\
    \    CheckpointCollectionPlan out{0, {}};\n    std::size_t l = 0, r = 0, i = 0,\
    \ j = 0;\n    std::int64_t x = 0, y = 0;\n    auto settle = [&]() {\n        const\
    \ bool first = x >= y;\n        out.gain += std::max(x, y);\n        const auto\
    \ s = first ? l : r, t = first ? i : j;\n        if (s < t)\n            out.runs.push_back({first\
    \ ? 0 : 1, s, t});\n        l = i;\n        r = j;\n        x = y = 0;\n    };\n\
    \    while (i < a.size() && j < b.size()) {\n        if (a[i] < b[j]) {\n    \
    \        x += a[i++];\n        } else if (b[j] < a[i]) {\n            y += b[j++];\n\
    \        } else {\n            x += a[i++];\n            y += b[j++];\n      \
    \      settle();\n        }\n    }\n    while (i < a.size())\n        x += a[i++];\n\
    \    while (j < b.size())\n        y += b[j++];\n    settle();\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRoadCheckpointCollection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoadCheckpointCollection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CollectionRoadRun {\n    int road;\n    std::size_t\
    \ left, right;\n};\nstruct CheckpointCollectionPlan {\n    std::int64_t gain;\n\
    \    std::vector<CollectionRoadRun> runs;\n};\n// Traverse increasing roads from\
    \ start to end, switching only at shared values.\n// Every visited number, including\
    \ a shared checkpoint, scores once.\ninline std::optional<CheckpointCollectionPlan>\n\
    two_road_checkpoint_collection(std::span<const int> a, std::span<const int> b)\
    \ {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()) ||\n    \
    \    b.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    road length\");\n    for (std::size_t i = 1; i < a.size(); ++i)\n        if (a[i]\
    \ <= a[i - 1])\n            return std::nullopt;\n    for (std::size_t i = 1;\
    \ i < b.size(); ++i)\n        if (b[i] <= b[i - 1])\n            return std::nullopt;\n\
    \    CheckpointCollectionPlan out{0, {}};\n    std::size_t l = 0, r = 0, i = 0,\
    \ j = 0;\n    std::int64_t x = 0, y = 0;\n    auto settle = [&]() {\n        const\
    \ bool first = x >= y;\n        out.gain += std::max(x, y);\n        const auto\
    \ s = first ? l : r, t = first ? i : j;\n        if (s < t)\n            out.runs.push_back({first\
    \ ? 0 : 1, s, t});\n        l = i;\n        r = j;\n        x = y = 0;\n    };\n\
    \    while (i < a.size() && j < b.size()) {\n        if (a[i] < b[j]) {\n    \
    \        x += a[i++];\n        } else if (b[j] < a[i]) {\n            y += b[j++];\n\
    \        } else {\n            x += a[i++];\n            y += b[j++];\n      \
    \      settle();\n        }\n    }\n    while (i < a.size())\n        x += a[i++];\n\
    \    while (j < b.size())\n        y += b[j++];\n    settle();\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRoadCheckpointCollection.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRoadCheckpointCollection.hpp
layout: document
title: "\u72ED\u7FA9\u5897\u52A0\u4E8C\u5217\u306E\u5171\u901A\u5024\u3067\u306E\u9077\
  \u79FB\u306B\u3088\u308B\u7D4C\u8DEF\u91CD\u307F\u6700\u5927\u5316"
---

狭義増加する二列のどちらかの先頭から右へ進み、同じ値の位置でのみ他方の列へ移動できる。いずれかの末尾までに通った値の総和を最大化する。 最大総和と各列を読んだ半開区間の列。

## API

`eez::daily::two_road_checkpoint_collection(a,b)`

共通点は二重に数えない。road=0 は A、1 は B。負数可、片方が空ならその空列を選んでもよい。非増加入力は std::nullopt。各列長≤INT_MAX。

**計算量：** $O(N+M)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoRoadCheckpointCollection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{2,4,5,8,10},b{4,6,8,9};
    auto s=two_road_checkpoint_collection(a,b);
    assert(s && s->gain==30);
}
~~~

## 成立する理由

連続する共通点の間では、どちらか一方の列を全て通る以外にない。各共通点で自由に乗り換えられるため、両列の区間和の大きい方を独立に選ぶ。二点同時走査で共通点と各区間和を求める。
