---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_64.cpp
    title: tests/sequence_transforms/range2_64.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/RainDryLakeAssignment.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> rain_dry_lake_assignment(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative lake\"\
    );\n    }\n  }\n  std::set<int> dry;\n  std::map<int, int> last;\n  std::vector<int>\
    \ out(a.size(), -1);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!a[i])\
    \ {\n      out[i] = 0;\n      dry.insert(i);\n      continue;\n    }\n    auto\
    \ [p, new_lake] = last.emplace(a[i], i);\n    if (!new_lake) {\n      auto use\
    \ = dry.upper_bound(p->second);\n      if (use == dry.end()) {\n        return\
    \ std::nullopt;\n      }\n      out[*use] = a[i];\n      dry.erase(use);\n   \
    \   p->second = i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> rain_dry_lake_assignment(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative lake\"\
    );\n    }\n  }\n  std::set<int> dry;\n  std::map<int, int> last;\n  std::vector<int>\
    \ out(a.size(), -1);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!a[i])\
    \ {\n      out[i] = 0;\n      dry.insert(i);\n      continue;\n    }\n    auto\
    \ [p, new_lake] = last.emplace(a[i], i);\n    if (!new_lake) {\n      auto use\
    \ = dry.upper_bound(p->second);\n      if (use == dry.end()) {\n        return\
    \ std::nullopt;\n      }\n      out[*use] = a[i];\n      dry.erase(use);\n   \
    \   p->second = i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RainDryLakeAssignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  - tests/sequence_transforms/range2_64.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RainDryLakeAssignment.hpp
layout: document
title: "\u4E8C\u5EA6\u306E\u964D\u96E8\u306E\u9593\u306B\u6E56\u3092\u4E7E\u304B\u3059\
  \u65E5\u3092\u5272\u308A\u5F53\u3066\u308B"
---

正数がその湖への降雨、零が任意の湖を一つ乾かせる日を表す。水が残る湖へ再び雨が降らないよう、晴れの日の排水先を決める。

目録上はより一般的な [初期・最終状態を指定する排水](LakeDrainCompletion.hpp.html) に統合しました。このガイドと従来のAPIは引き続き使用できます。一般版では初期を全て空、最終を「一度でも雨が降った池だけ満水」とすれば同じ可否になります。各池の最後の降雨以降の排水は不要なので、実行可能な予定から省けるためです。

## API

`eez::daily::rain_dry_lake_assignment(weather)`

実現する日別の割当。雨日は `-1`、使わない晴天は `0`、使う晴天は湖番号。不能なら `nullopt`。 列中の負数は `invalid_argument`。湖番号は正で同じ番号が再登場してよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RainDryLakeAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rain_dry_lake_assignment({1,2,0,0,2,1}); assert(p && (*p)[2]==2 && (*p)[3]==1);
}
~~~

## 成立する理由

同じ湖の連続した雨を一組の締切要求とみなす。再び雨が降るたび、直前の雨より後の未使用晴天のうち最も早い日を割り当てる。より遅い日を使った解と交換すれば、後続要求に残る日は不利にならない。

**関連問題：** [LC1488](https://leetcode.com/problems/avoid-flood-in-the-city/)
