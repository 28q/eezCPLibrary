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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCooldownWaits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCooldownWaits.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedCooldownWaits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCooldownWaits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct OrderedWaitPlan {\n    std::int64_t\
    \ finish;\n    std::vector<std::int64_t> starts;\n};\n// Keep task order; unit\
    \ durations, release times and a task-specific cooldown\n// imposed AFTER each\
    \ occurrence on later occurrences of that same label.\ninline std::optional<OrderedWaitPlan>\
    \ ordered_cooldown_waits(std::span<const int> label,\n                       \
    \                                      std::span<const int> release,\n       \
    \                                                      std::span<const int> cooldown)\
    \ {\n    if (label.size() != release.size() || label.size() != cooldown.size())\n\
    \        return std::nullopt;\n    if (label.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"task length\");\n    OrderedWaitPlan out{0,\
    \ {}};\n    std::map<int, std::int64_t> ready;\n    for (std::size_t i = 0; i\
    \ < label.size(); ++i) {\n        if (release[i] < 0 || cooldown[i] < 0)\n   \
    \         return std::nullopt;\n        auto &next = ready[label[i]];\n      \
    \  const auto s = std::max({out.finish, next, std::int64_t(release[i])});\n  \
    \      out.starts.push_back(s);\n        out.finish = s + 1;\n        next = out.finish\
    \ + cooldown[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCooldownWaits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCooldownWaits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct OrderedWaitPlan {\n    std::int64_t\
    \ finish;\n    std::vector<std::int64_t> starts;\n};\n// Keep task order; unit\
    \ durations, release times and a task-specific cooldown\n// imposed AFTER each\
    \ occurrence on later occurrences of that same label.\ninline std::optional<OrderedWaitPlan>\
    \ ordered_cooldown_waits(std::span<const int> label,\n                       \
    \                                      std::span<const int> release,\n       \
    \                                                      std::span<const int> cooldown)\
    \ {\n    if (label.size() != release.size() || label.size() != cooldown.size())\n\
    \        return std::nullopt;\n    if (label.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"task length\");\n    OrderedWaitPlan out{0,\
    \ {}};\n    std::map<int, std::int64_t> ready;\n    for (std::size_t i = 0; i\
    \ < label.size(); ++i) {\n        if (release[i] < 0 || cooldown[i] < 0)\n   \
    \         return std::nullopt;\n        auto &next = ready[label[i]];\n      \
    \  const auto s = std::max({out.finish, next, std::int64_t(release[i])});\n  \
    \      out.starts.push_back(s);\n        out.finish = s + 1;\n        next = out.finish\
    \ + cooldown[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedCooldownWaits.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedCooldownWaits.hpp
layout: document
title: "\u540C\u7A2E\u8981\u7D20\u306E\u9078\u629E\u6642\u9593\u9593\u9694\u4E0B\u9650\
  \u4ED8\u304D\u306E\u6700\u5C0F\u7D42\u4E86\u6642\u523B"
---

単位時間の操作の種類列と、種類ごとの実行間隔の下限が与えられる。操作順を保って必要な待機時刻を挿入し、全操作の最小終了時刻を求める。 最短終了時刻と各仕事の開始時刻。

## API

`eez::daily::ordered_cooldown_waits(label,release,cooldown)`

時刻は 0 始まり。仕事は [s,s+1)、同種の次回は s+1+cooldown[i] 以降。空列は 0。不正値・長さ不一致は std::nullopt。

**計算量：** ラベル種類数 $U$ として $O(N\log(U+2))$ 時間、答え込み $O(N+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedCooldownWaits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{7,8,7},r{0,0,0},c{3,0,0};
    auto s=ordered_cooldown_waits(a,r,c);
    assert(s && s->finish==5 && s->starts[2]==4);
}
~~~

## 成立する理由

固定順序では次の開始時刻の下限は前回終了、自身の解禁、前の同種仕事からの待機期限の最大。各仕事を最早に置くとその終了・次の同種期限も最早になり、遅らせて得をする後続仕事はない。
