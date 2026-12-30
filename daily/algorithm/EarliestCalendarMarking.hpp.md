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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestCalendarMarking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestCalendarMarking.hpp
  bundledCode: "#line 2 \"daily/algorithm/EarliestCalendarMarking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestCalendarMarking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CalendarMarkAction {\n    int index;\n    bool\
    \ mark;\n}; // -1,false = idle\n// Each day: decrement any positive counter, mark\
    \ the day's named counter if it\n// is zero and unmarked, or idle. Return the\
    \ shortest prefix marking all counters.\ninline std::optional<std::vector<CalendarMarkAction>>\n\
    earliest_calendar_marking(std::span<const int> p, std::span<const int> calendar)\
    \ {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()) ||\n    \
    \    calendar.size() > std::size_t(std::numeric_limits<int>::max()))\n       \
    \ throw std::length_error(\"calendar length\");\n    const int n = int(p.size()),\
    \ m = int(calendar.size());\n    for (int x : p)\n        if (x < 0)\n       \
    \     return std::nullopt;\n    for (int v : calendar)\n        if (v < -1 ||\
    \ v >= n)\n            return std::nullopt;\n    auto check = [&](int end, std::vector<int>\
    \ &latest) {\n        latest.assign(n, -1);\n        for (int i = 0; i < end;\
    \ ++i)\n            if (calendar[i] >= 0)\n                latest[calendar[i]]\
    \ = i;\n        if (std::find(latest.begin(), latest.end(), -1) != latest.end())\n\
    \            return false;\n        std::int64_t credits = 0;\n        for (int\
    \ i = 0; i < end; ++i) {\n            const int s = calendar[i];\n           \
    \ if (s >= 0 && latest[s] == i) {\n                credits -= p[s];\n        \
    \        if (credits < 0)\n                    return false;\n            } else\n\
    \                ++credits;\n        }\n        return true;\n    };\n    std::vector<int>\
    \ latest;\n    if (!check(m, latest))\n        return std::nullopt;\n    int lo\
    \ = 0, hi = m;\n    while (lo < hi) {\n        int mid = lo + (hi - lo) / 2;\n\
    \        if (check(mid, latest))\n            hi = mid;\n        else\n      \
    \      lo = mid + 1;\n    }\n    check(lo, latest);\n    std::vector<int> order,\
    \ rem(p.begin(), p.end());\n    for (int i = 0; i < lo; ++i)\n        if (calendar[i]\
    \ >= 0 && latest[calendar[i]] == i)\n            order.push_back(calendar[i]);\n\
    \    std::vector<CalendarMarkAction> out(lo, {-1, false});\n    std::size_t t\
    \ = 0;\n    for (int i = 0; i < lo; ++i) {\n        const int s = calendar[i];\n\
    \        if (s >= 0 && latest[s] == i) {\n            out[i] = {s, true};\n  \
    \          continue;\n        }\n        while (t < order.size() && !rem[order[t]])\n\
    \            ++t;\n        if (t < order.size()) {\n            const auto v =\
    \ order[t];\n            --rem[v];\n            out[i] = {v, false};\n       \
    \ }\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestCalendarMarking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestCalendarMarking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CalendarMarkAction {\n    int index;\n    bool\
    \ mark;\n}; // -1,false = idle\n// Each day: decrement any positive counter, mark\
    \ the day's named counter if it\n// is zero and unmarked, or idle. Return the\
    \ shortest prefix marking all counters.\ninline std::optional<std::vector<CalendarMarkAction>>\n\
    earliest_calendar_marking(std::span<const int> p, std::span<const int> calendar)\
    \ {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()) ||\n    \
    \    calendar.size() > std::size_t(std::numeric_limits<int>::max()))\n       \
    \ throw std::length_error(\"calendar length\");\n    const int n = int(p.size()),\
    \ m = int(calendar.size());\n    for (int x : p)\n        if (x < 0)\n       \
    \     return std::nullopt;\n    for (int v : calendar)\n        if (v < -1 ||\
    \ v >= n)\n            return std::nullopt;\n    auto check = [&](int end, std::vector<int>\
    \ &latest) {\n        latest.assign(n, -1);\n        for (int i = 0; i < end;\
    \ ++i)\n            if (calendar[i] >= 0)\n                latest[calendar[i]]\
    \ = i;\n        if (std::find(latest.begin(), latest.end(), -1) != latest.end())\n\
    \            return false;\n        std::int64_t credits = 0;\n        for (int\
    \ i = 0; i < end; ++i) {\n            const int s = calendar[i];\n           \
    \ if (s >= 0 && latest[s] == i) {\n                credits -= p[s];\n        \
    \        if (credits < 0)\n                    return false;\n            } else\n\
    \                ++credits;\n        }\n        return true;\n    };\n    std::vector<int>\
    \ latest;\n    if (!check(m, latest))\n        return std::nullopt;\n    int lo\
    \ = 0, hi = m;\n    while (lo < hi) {\n        int mid = lo + (hi - lo) / 2;\n\
    \        if (check(mid, latest))\n            hi = mid;\n        else\n      \
    \      lo = mid + 1;\n    }\n    check(lo, latest);\n    std::vector<int> order,\
    \ rem(p.begin(), p.end());\n    for (int i = 0; i < lo; ++i)\n        if (calendar[i]\
    \ >= 0 && latest[calendar[i]] == i)\n            order.push_back(calendar[i]);\n\
    \    std::vector<CalendarMarkAction> out(lo, {-1, false});\n    std::size_t t\
    \ = 0;\n    for (int i = 0; i < lo; ++i) {\n        const int s = calendar[i];\n\
    \        if (s >= 0 && latest[s] == i) {\n            out[i] = {s, true};\n  \
    \          continue;\n        }\n        while (t < order.size() && !rem[order[t]])\n\
    \            ++t;\n        if (t < order.size()) {\n            const auto v =\
    \ order[t];\n            --rem[v];\n            out[i] = {v, false};\n       \
    \ }\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EarliestCalendarMarking.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EarliestCalendarMarking.hpp
layout: document
title: "\u4E00\u70B9\u5358\u4F4D\u6E1B\u7B97\u30FB\u6642\u523B\u5225\u6307\u5B9A0\u8981\
  \u7D20\u306E\u78BA\u5B9A\u306B\u3088\u308B\u6700\u5C0F\u5B8C\u4E86\u6642\u523B"
---

非負整数列と時刻ごとの指定添字が与えられる。各時刻に正の任意要素を1減らす、当日指定の0要素を確定する、または何もしない。全要素を確定する最短時刻を求める。 最短日程の全操作。

## API

`eez::daily::earliest_calendar_marking(p,calendar)`

calendar は添字または −1（印不可）。出力は index=-1 で待機、mark=true で印、その他は減算。不正・不能は std::nullopt。

**計算量：** 日数 $D$ として $O((N+D)\log(D+2))$ 時間、$O(N+D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EarliestCalendarMarking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0},d{1,-1,0};
    auto a=earliest_calendar_marking(p,d);
    assert(a && a->size()==3 && a->back().mark);
}
~~~

## 成立する理由

終点日を固定し、それぞれの印をその添字を指す最後の日に遅らせれば、事前の減算に使える機会は失われない。各印の締切までに必要な減算数が、そこまでの印以外の日数以下であれば、締切順に減算して間に合う。この成立条件で終点日を二分探索する。
