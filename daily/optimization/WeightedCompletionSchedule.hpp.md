---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ranked_schedules_and_matroids.cpp
    title: tests/daily_ranked_schedules_and_matroids.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedCompletionSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedCompletionSchedule.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedCompletionSchedule.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/optimization/WeightedCompletionSchedule.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 4 \"\
    daily/optimization/WeightedCompletionSchedule.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#line 7 \"daily/optimization/WeightedCompletionSchedule.hpp\"\n#include\
    \ <limits>\n#include <numeric>\n#include <span>\n#line 11 \"daily/optimization/WeightedCompletionSchedule.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedCompletionJob\
    \ { std::int64_t duration,weight; };\nstruct WeightedCompletionResult {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t> completion;\n\
    };\n\n// Smith's rule for one machine with all jobs available at time 0.\ninline\
    \ WeightedCompletionResult weighted_completion_schedule(\n    std::span<const\
    \ WeightedCompletionJob> jobs) {\n    using U=std::uint64_t;\n    constexpr U\
    \ max=std::numeric_limits<U>::max();\n    for(auto j:jobs)if(j.duration<0 || j.weight<0)\n\
    \        throw std::invalid_argument(\"negative scheduling duration or weight\"\
    );\n    WeightedCompletionResult result{0,std::vector<std::size_t>(jobs.size()),std::vector<U>(jobs.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=jobs[i],b=jobs[j];\n        if (!a.weight ||\
    \ !b.weight) return !a.weight&&!b.weight?i<j:bool(a.weight);\n        const auto\
    \ cmp=rational_compare(a.duration,a.weight,b.duration,b.weight);\n        return\
    \ cmp==0?i<j:cmp<0;\n    });\n    U now=0;\n    for (auto i:result.order) {\n\
    \        auto j=jobs[i];\n        if (U(j.duration)>max-now) throw std::overflow_error(\"\
    weighted schedule completion\");\n        now+=U(j.duration);\n        result.completion[i]=now;\n\
    \        if (now && U(j.weight)>(max-result.cost)/now)\n            throw std::overflow_error(\"\
    weighted completion objective\");\n        result.cost+=now*U(j.weight);\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedCompletionSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedCompletionSchedule.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedCompletionJob\
    \ { std::int64_t duration,weight; };\nstruct WeightedCompletionResult {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t> completion;\n\
    };\n\n// Smith's rule for one machine with all jobs available at time 0.\ninline\
    \ WeightedCompletionResult weighted_completion_schedule(\n    std::span<const\
    \ WeightedCompletionJob> jobs) {\n    using U=std::uint64_t;\n    constexpr U\
    \ max=std::numeric_limits<U>::max();\n    for(auto j:jobs)if(j.duration<0 || j.weight<0)\n\
    \        throw std::invalid_argument(\"negative scheduling duration or weight\"\
    );\n    WeightedCompletionResult result{0,std::vector<std::size_t>(jobs.size()),std::vector<U>(jobs.size())};\n\
    \    std::iota(result.order.begin(),result.order.end(),std::size_t{0});\n    std::sort(result.order.begin(),result.order.end(),[&](auto\
    \ i,auto j){\n        const auto a=jobs[i],b=jobs[j];\n        if (!a.weight ||\
    \ !b.weight) return !a.weight&&!b.weight?i<j:bool(a.weight);\n        const auto\
    \ cmp=rational_compare(a.duration,a.weight,b.duration,b.weight);\n        return\
    \ cmp==0?i<j:cmp<0;\n    });\n    U now=0;\n    for (auto i:result.order) {\n\
    \        auto j=jobs[i];\n        if (U(j.duration)>max-now) throw std::overflow_error(\"\
    weighted schedule completion\");\n        now+=U(j.duration);\n        result.completion[i]=now;\n\
    \        if (now && U(j.weight)>(max-result.cost)/now)\n            throw std::overflow_error(\"\
    weighted completion objective\");\n        result.cost+=now*U(j.weight);\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/optimization/WeightedCompletionSchedule.hpp
  requiredBy:
  - tests/daily_ranked_schedules_and_matroids.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedCompletionSchedule.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u5B8C\u4E86\u6642\u523B\u306E\u7DCF\u548C\u3092\u6700\
  \u5C0F\u306B\u3059\u308B\u9806\u5E8F"
---

各仕事の処理時間と重みが与えられる。全仕事を1台で処理するとき、完了時刻に重みを掛けた値の総和を最小にする。

## API

- `weighted_completion_schedule(jobs)`：各仕事は `WeightedCompletionJob{duration,weight}`。
- `cost` は最小値、`order` は実施順の元の0始まりの仕事番号、`completion[i]` は元の仕事 $i$ の完了時刻。
- 時刻 $0$ から全仕事が開始可能。仕事の中断なし。処理時間・重みは非負。

## 使用例

両方が時刻0に開始可能なら、短く重い仕事1を先に置く。重み付き完了時刻の和は16。

~~~cpp
#include "daily/optimization/WeightedCompletionSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedCompletionJob jobs[]{ {5,1}, {1,10}};
    const auto r = weighted_completion_schedule(jobs);
    assert(r.cost == 16 && r.order[0] == 1);
    assert(r.completion[1] == 1 && r.completion[0] == 6);
}
~~~

## 制約（適用条件）

- 処理時間と重みは `int64_t` で、負なら `std::invalid_argument`。
  完了時刻や最小目的値が `uint64_t` を超える場合は `std::overflow_error`。重みがすべて0でも、完了時刻の範囲検査は行う。
- 正の重みの仕事を処理時間÷重みの昇順に並べ、重み0の仕事は後ろに置く。同率の仕事は元の入力順。
  比を整数演算だけで比較する。仕事数と処理時間・重みの最大値をそれぞれ $N,C$ とする。$N\ge2$、$C\ge2$ で時間 $O(N\log N\log C)$、領域 $O(N)$。$N\le1$ ならいずれも定数、$C\le1$ なら 1 回の比較が定数時間。

検索例：重み付き平均完了時刻の最小化、Smith則、weighted sum of completion times.
