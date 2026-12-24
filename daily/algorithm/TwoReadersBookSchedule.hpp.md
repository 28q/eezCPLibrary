---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoReadersBookSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoReadersBookSchedule.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoReadersBookSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoReadersBookSchedule.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    namespace eez::daily {\nstruct TwoReadersBookSchedule {\n    std::uint64_t finish{};\n\
    \    std::array<std::vector<std::uint64_t>, 2> start;\n};\n// Both readers process\
    \ every book once. A book cannot be shared or interrupted.\ninline TwoReadersBookSchedule\
    \ schedule_two_readers(std::span<const std::uint32_t> duration) {\n    if (duration.size()\
    \ > std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    more than UINT32_MAX books\");\n    TwoReadersBookSchedule out;\n    if (duration.empty())\n\
    \        return out;\n    const auto top = static_cast<std::size_t>(std::max_element(duration.begin(),\
    \ duration.end()) -\n                                              duration.begin());\n\
    \    const std::uint64_t longest = duration[top];\n    for (auto &s : out.start)\n\
    \        s.resize(duration.size());\n    std::uint64_t prefix = 0;\n    for (std::size_t\
    \ i = 0; i < duration.size(); ++i)\n        if (i != top) {\n            out.start[0][i]\
    \ = longest + prefix;\n            out.start[1][i] = prefix;\n            prefix\
    \ += duration[i];\n        }\n    out.start[1][top] = std::max(prefix, longest);\n\
    \    out.finish = out.start[1][top] + longest;\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoReadersBookSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoReadersBookSchedule.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    namespace eez::daily {\nstruct TwoReadersBookSchedule {\n    std::uint64_t finish{};\n\
    \    std::array<std::vector<std::uint64_t>, 2> start;\n};\n// Both readers process\
    \ every book once. A book cannot be shared or interrupted.\ninline TwoReadersBookSchedule\
    \ schedule_two_readers(std::span<const std::uint32_t> duration) {\n    if (duration.size()\
    \ > std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    more than UINT32_MAX books\");\n    TwoReadersBookSchedule out;\n    if (duration.empty())\n\
    \        return out;\n    const auto top = static_cast<std::size_t>(std::max_element(duration.begin(),\
    \ duration.end()) -\n                                              duration.begin());\n\
    \    const std::uint64_t longest = duration[top];\n    for (auto &s : out.start)\n\
    \        s.resize(duration.size());\n    std::uint64_t prefix = 0;\n    for (std::size_t\
    \ i = 0; i < duration.size(); ++i)\n        if (i != top) {\n            out.start[0][i]\
    \ = longest + prefix;\n            out.start[1][i] = prefix;\n            prefix\
    \ += duration[i];\n        }\n    out.start[1][top] = std::max(prefix, longest);\n\
    \    out.finish = out.start[1][top] + longest;\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoReadersBookSchedule.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:45:49+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoReadersBookSchedule.hpp
layout: document
title: "2 \u4EBA\u304C\u540C\u3058\u672C\u3092\u5171\u6709\u305B\u305A\u5168\u518A\
  \u3092\u8AAD\u3080\u6700\u77ED\u65E5\u7A0B"
---

一冊ずつしかない本の所要時間 $a_i$ が与えられる。2 人が各本を 1 回ずつ最初から最後まで読み、同じ人の 2 冊または同じ本の 2 人の読書時間が重ならないようにする。全てを読み終える最短時刻と実際の日程を求める。

## API

`eez::daily::schedule_two_readers(duration)` は `finish` と、各人・各本の開始時刻 `start[r][i]` を返す。読書区間は半開。長さ 0 の本は一瞬で処理でき、空の入力の終了時刻は 0。所要時間は `uint32_t`、終了・開始時刻は `uint64_t`。冊数が $2^{32}-1$ を超えると `length_error`。[CSES 1631: Reading Books](https://cses.fi/problemset/task/1631) の最短時間に加え、元の添字で復元する。

~~~cpp
#include "daily/algorithm/TwoReadersBookSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint32_t> t{7, 1, 2};
    auto p = eez::daily::schedule_two_readers(t);
    assert(p.finish == 14);
    assert(p.start[0][0] == 0 && p.start[1][0] == 7);
}
~~~

## 正当性と計算量

全冊の所要時間の和を $S$、最長の一冊の所要時間を $L$ とする。各人は少なくとも $S$、最長本を 2 人が順に読むには少なくとも $2L$ の時間が必要である。

1 人目は最長本を先に、2 人目は残りの本を先に読む。残りの本は両者とも同じ順で読み、各本の 2 人の開始時刻の差は $L$ なので重ならない。2 人目が最長本を始めるのは、自分が他の本を読み終え、かつ 1 人目が最長本を返した時刻 $\max(S-L,L)$。これで下界 $\max(S,2L)$ を達成する。

冊数 $N$ として時間 $O(N)$、返却する日程 $O(N)$、それ以外の追加空間 $O(1)$。
