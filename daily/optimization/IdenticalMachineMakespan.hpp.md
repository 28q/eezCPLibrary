---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_profiles_and_bounded_partitions.cpp
    title: tests/daily_profiles_and_bounded_partitions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/IdenticalMachineMakespan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IdenticalMachineMakespan.hpp
  bundledCode: "#line 2 \"daily/optimization/IdenticalMachineMakespan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/IdenticalMachineMakespan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MachineMakespanResult\
    \ {\n    std::uint64_t makespan;\n    std::vector<std::vector<std::size_t>> jobs;\n\
    };\n\ninline std::optional<MachineMakespanResult> identical_machine_makespan(\n\
    \    std::span<const std::uint64_t> duration,std::size_t machines) {\n    using\
    \ U=std::uint64_t;\n    const auto n=duration.size();\n    if (!n) return MachineMakespanResult{0,{}};\n\
    \    if (!machines) return std::nullopt;\n    machines=std::min(machines,n);\n\
    \    if (machines==n) {\n        MachineMakespanResult result{*std::max_element(duration.begin(),duration.end()),{}};\n\
    \        for (std::size_t i=0;i<n;++i) result.jobs.push_back({i});\n        return\
    \ result;\n    }\n    if (n>17) throw std::length_error(\"identical-machine subset\
    \ DP size\");\n    U total=0;\n    for(auto x:duration){\n        if(x>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"total task duration\");\n        total+=x;\n    }\n  \
    \  const auto size=std::size_t{1}<<n;\n    std::vector<U> load(size);\n    for\
    \ (std::size_t s=1;s<size;++s)\n        load[s]=load[s&(s-1)]+duration[std::countr_zero(s)];\n\
    \    std::vector<std::optional<U>> old(size),next(size);\n    std::vector<std::vector<std::size_t>>\
    \ choice(machines,std::vector<std::size_t>(size));\n    old[0]=0;\n    for (std::size_t\
    \ t=0;t<machines;++t) {\n        std::fill(next.begin(),next.end(),std::nullopt);\n\
    \        for (std::size_t s=1;s<size;++s) {\n            if (std::size_t(std::popcount(s))<=t)\
    \ continue;\n            const auto root=s&(std::size_t{0}-s),rest=s^root;\n \
    \           for (auto x=rest;;x=(x-1)&rest) {\n                if (old[rest^x])\
    \ {\n                    const auto cost=std::max(*old[rest^x],load[x|root]);\n\
    \                    if (!next[s] || cost<*next[s]) {next[s]=cost;choice[t][s]=x|root;}\n\
    \                }\n                if (!x) break;\n            }\n        }\n\
    \        old.swap(next);\n    }\n    MachineMakespanResult result{*old.back(),{}};\n\
    \    for (auto t=machines,s=size-1;t--;) {\n        const auto sub=choice[t][s];\n\
    \        s^=sub;\n        std::vector<std::size_t> group;\n        for (auto j=sub;j;j&=j-1)group.push_back(std::countr_zero(j));\n\
    \        result.jobs.push_back(std::move(group));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IdenticalMachineMakespan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/IdenticalMachineMakespan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MachineMakespanResult\
    \ {\n    std::uint64_t makespan;\n    std::vector<std::vector<std::size_t>> jobs;\n\
    };\n\ninline std::optional<MachineMakespanResult> identical_machine_makespan(\n\
    \    std::span<const std::uint64_t> duration,std::size_t machines) {\n    using\
    \ U=std::uint64_t;\n    const auto n=duration.size();\n    if (!n) return MachineMakespanResult{0,{}};\n\
    \    if (!machines) return std::nullopt;\n    machines=std::min(machines,n);\n\
    \    if (machines==n) {\n        MachineMakespanResult result{*std::max_element(duration.begin(),duration.end()),{}};\n\
    \        for (std::size_t i=0;i<n;++i) result.jobs.push_back({i});\n        return\
    \ result;\n    }\n    if (n>17) throw std::length_error(\"identical-machine subset\
    \ DP size\");\n    U total=0;\n    for(auto x:duration){\n        if(x>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"total task duration\");\n        total+=x;\n    }\n  \
    \  const auto size=std::size_t{1}<<n;\n    std::vector<U> load(size);\n    for\
    \ (std::size_t s=1;s<size;++s)\n        load[s]=load[s&(s-1)]+duration[std::countr_zero(s)];\n\
    \    std::vector<std::optional<U>> old(size),next(size);\n    std::vector<std::vector<std::size_t>>\
    \ choice(machines,std::vector<std::size_t>(size));\n    old[0]=0;\n    for (std::size_t\
    \ t=0;t<machines;++t) {\n        std::fill(next.begin(),next.end(),std::nullopt);\n\
    \        for (std::size_t s=1;s<size;++s) {\n            if (std::size_t(std::popcount(s))<=t)\
    \ continue;\n            const auto root=s&(std::size_t{0}-s),rest=s^root;\n \
    \           for (auto x=rest;;x=(x-1)&rest) {\n                if (old[rest^x])\
    \ {\n                    const auto cost=std::max(*old[rest^x],load[x|root]);\n\
    \                    if (!next[s] || cost<*next[s]) {next[s]=cost;choice[t][s]=x|root;}\n\
    \                }\n                if (!x) break;\n            }\n        }\n\
    \        old.swap(next);\n    }\n    MachineMakespanResult result{*old.back(),{}};\n\
    \    for (auto t=machines,s=size-1;t--;) {\n        const auto sub=choice[t][s];\n\
    \        s^=sub;\n        std::vector<std::size_t> group;\n        for (auto j=sub;j;j&=j-1)group.push_back(std::countr_zero(j));\n\
    \        result.jobs.push_back(std::move(group));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/IdenticalMachineMakespan.hpp
  requiredBy:
  - tests/daily_profiles_and_bounded_partitions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/IdenticalMachineMakespan.hpp
layout: document
title: "\u540C\u4E00\u6A5F\u68B0\u3078\u306E\u4ED5\u4E8B\u5272\u5F53\u306E\u6700\u77ED\
  \u5B8C\u4E86\u6642\u523B"
---

非負の処理時間を持つ仕事と同じ性能の機械の台数に対して、各仕事を1台に割り当てたとき、全機械の完了時刻の最大値を最小にする。

## API

- `identical_machine_makespan(duration,machines)`：最適な `makespan` と、機械ごとの元の0始まりの仕事番号グループ `jobs` を返す。
- 空の機械は返さない。空の仕事列なら費用 $0$。仕事があるのに機械が $0$ 台なら `nullopt`。

## 使用例

処理時間3・2・2の仕事を2台で処理する。時間3の仕事を単独に置けば、最大負荷は4。

~~~cpp
#include "daily/optimization/IdenticalMachineMakespan.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const std::uint64_t duration[]{3,2,2};
    const auto r = identical_machine_makespan(duration, 2);
    assert(r && r->makespan == 4 && r->jobs.size() == 2);
}
~~~

## 制約（適用条件）

- 仕事は途中の分割・別機械への移動なし。非空グループを作れる限り分けた方が悪化しないため、使用台数は機械数と仕事数の小さい方。
- $K\ge N$ なら、各仕事を別の機械に割り当てる。この場合は $N>17$ や、全仕事の処理時間の和が表せない場合も扱える。
  部分集合DPに進む $0<K<N$ の場合は、$N>17$ なら `std::length_error`、処理時間の和が `uint64_t` を超えるなら `std::overflow_error`。
- 部分集合DPは時間 $O(K3^N)$、空間 $O(K2^N)$。個別割当では時間と返却領域が $O(N)$。

検索例：同じ機械に仕事を自由に振り分け、最大負荷を最小化、identical parallel machine makespan.
