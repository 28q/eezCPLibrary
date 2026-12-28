---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDoublesStreaks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDoublesStreaks.hpp
  bundledCode: "#line 2 \"daily/algorithm/RotatingDoublesStreaks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDoublesStreaks.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <deque>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RotatingDoublesRecord {\n    std::size_t streak;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> teams;\n};\ninline RotatingDoublesRecord rotating_doubles_streaks(std::size_t\
    \ players, std::span<const unsigned> sides) {\n    if (players < 5)\n        throw\
    \ std::invalid_argument(\"need five players\");\n    std::deque<std::size_t> q;\n\
    \    for (std::size_t i = 4; i < players; ++i)\n        q.push_back(i);\n    std::array<std::size_t,\
    \ 2> front{0, 1}, back{2, 3};\n    using T = std::pair<std::size_t, std::size_t>;\n\
    \    std::array<T, 2> arr{T{0, 2}, T{1, 3}};\n    RotatingDoublesRecord z{0, {}};\n\
    \    std::size_t len = 0;\n    unsigned prev = 2;\n    T held{};\n    auto flush\
    \ = [&]() {\n        if (!len)\n            return;\n        if (len > z.streak)\
    \ {\n            z.streak = len;\n            z.teams.clear();\n        }\n  \
    \      if (len == z.streak)\n            z.teams.push_back(held);\n    };\n  \
    \  for (auto s : sides) {\n        if (s > 1)\n            throw std::invalid_argument(\"\
    side\");\n        if (s != prev) {\n            flush();\n            prev = s;\n\
    \            len = 0;\n            held = arr[s];\n        }\n        ++len;\n\
    \        std::swap(front[s], back[s]);\n        auto t = 1 - s;\n        auto\
    \ fresh = q.front();\n        q.pop_front();\n        q.push_back(back[t]);\n\
    \        back[t] = front[t];\n        front[t] = fresh;\n        arr[t] = {back[t],\
    \ fresh};\n    }\n    flush();\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDoublesStreaks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDoublesStreaks.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <deque>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RotatingDoublesRecord {\n    std::size_t streak;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> teams;\n};\ninline RotatingDoublesRecord rotating_doubles_streaks(std::size_t\
    \ players, std::span<const unsigned> sides) {\n    if (players < 5)\n        throw\
    \ std::invalid_argument(\"need five players\");\n    std::deque<std::size_t> q;\n\
    \    for (std::size_t i = 4; i < players; ++i)\n        q.push_back(i);\n    std::array<std::size_t,\
    \ 2> front{0, 1}, back{2, 3};\n    using T = std::pair<std::size_t, std::size_t>;\n\
    \    std::array<T, 2> arr{T{0, 2}, T{1, 3}};\n    RotatingDoublesRecord z{0, {}};\n\
    \    std::size_t len = 0;\n    unsigned prev = 2;\n    T held{};\n    auto flush\
    \ = [&]() {\n        if (!len)\n            return;\n        if (len > z.streak)\
    \ {\n            z.streak = len;\n            z.teams.clear();\n        }\n  \
    \      if (len == z.streak)\n            z.teams.push_back(held);\n    };\n  \
    \  for (auto s : sides) {\n        if (s > 1)\n            throw std::invalid_argument(\"\
    side\");\n        if (s != prev) {\n            flush();\n            prev = s;\n\
    \            len = 0;\n            held = arr[s];\n        }\n        ++len;\n\
    \        std::swap(front[s], back[s]);\n        auto t = 1 - s;\n        auto\
    \ fresh = q.front();\n        q.pop_front();\n        q.push_back(back[t]);\n\
    \        back[t] = front[t];\n        front[t] = fresh;\n        arr[t] = {back[t],\
    \ fresh};\n    }\n    flush();\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingDoublesStreaks.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingDoublesStreaks.hpp
layout: document
title: "\u4E8C\u5BFE\u4E8C\u306E\u4EA4\u4EE3\u6226\u3067\u5F97\u70B9\u5074\u306E\u5217\
  \u3092\u518D\u751F\u3057\u3001\u6700\u9577\u9023\u7D9A\u5F97\u70B9\u306E\u4EBA\u6570\
  \u7D44\u3092\u6C42\u3081\u308B"
---

二色のチームが前後二人で対戦し、控えは一列に並ぶ。得点側は前後を交換し、失点側は後衛が列末へ、前衛が後衛へ、列先頭が新前衛へ移る。 最多連続得点数と、それを達成した組を発生順に返す。組内は現チームに入った順、同じ組の別の連続記録も区別する。

## API

`rotating_doubles_streaks(players,sides)`。5人以上。0,1は両色の最初の前衛、2,3は後衛、残りは控え。sidesは0または1。

~~~cpp
#include "daily/algorithm/RotatingDoublesStreaks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>s{0,0,1};auto z=rotating_doubles_streaks(5,s);assert(z.streak==2 && z.teams[0].first==0 && z.teams[0].second==2);
}
~~~

## 正当性と計算量

役割と、そのチームへの配属順を別々に保持する。得点側は配属順不変、失点側の新しい組では元前衛が先着者。得点側が切り替わると一つの連続区間が終わり、その開始時に記録した組で長さを比較できる。

選手数 $N$、得点数 $Q$ に対して時間 $O(N+Q)$、空間 $O(N+Q)$。
