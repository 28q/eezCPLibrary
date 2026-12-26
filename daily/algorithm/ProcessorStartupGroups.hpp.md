---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProcessorStartupGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProcessorStartupGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProcessorStartupGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProcessorStartupGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct StartupSlotPlan{std::uint64_t finish;std::vector<std::size_t>\
    \ owner;};\ninline std::optional<StartupSlotPlan> assign_startup_slots(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> processors,std::span<const std::uint32_t>\
    \ durations){\n    std::vector<std::size_t> proc(processors.size()),jobs(durations.size());std::iota(proc.begin(),proc.end(),std::size_t{0});std::iota(jobs.begin(),jobs.end(),std::size_t{0});\n\
    \    std::sort(proc.begin(),proc.end(),[&](auto i,auto j){return processors[i].first<processors[j].first;});\n\
    \    std::sort(jobs.begin(),jobs.end(),[&](auto i,auto j){return durations[i]>durations[j];});\n\
    \    StartupSlotPlan result{0,std::vector<std::size_t>(jobs.size())};std::size_t\
    \ pos=0;\n    for(auto p:proc){auto [start,cap]=processors[p];while(cap-- && pos<jobs.size()){\n\
    \        auto j=jobs[pos++];result.owner[j]=p;result.finish=std::max(result.finish,std::uint64_t(start)+durations[j]);}}\n\
    \    if(pos!=jobs.size())return std::nullopt;\n    return result;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProcessorStartupGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProcessorStartupGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct StartupSlotPlan{std::uint64_t finish;std::vector<std::size_t>\
    \ owner;};\ninline std::optional<StartupSlotPlan> assign_startup_slots(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> processors,std::span<const std::uint32_t>\
    \ durations){\n    std::vector<std::size_t> proc(processors.size()),jobs(durations.size());std::iota(proc.begin(),proc.end(),std::size_t{0});std::iota(jobs.begin(),jobs.end(),std::size_t{0});\n\
    \    std::sort(proc.begin(),proc.end(),[&](auto i,auto j){return processors[i].first<processors[j].first;});\n\
    \    std::sort(jobs.begin(),jobs.end(),[&](auto i,auto j){return durations[i]>durations[j];});\n\
    \    StartupSlotPlan result{0,std::vector<std::size_t>(jobs.size())};std::size_t\
    \ pos=0;\n    for(auto p:proc){auto [start,cap]=processors[p];while(cap-- && pos<jobs.size()){\n\
    \        auto j=jobs[pos++];result.owner[j]=p;result.finish=std::max(result.finish,std::uint64_t(start)+durations[j]);}}\n\
    \    if(pos!=jobs.size())return std::nullopt;\n    return result;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProcessorStartupGroups.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProcessorStartupGroups.hpp
layout: document
title: "\u8D77\u52D5\u5B8C\u4E86\u6642\u523B\u306E\u7570\u306A\u308B\u4E26\u5217\u67A0\
  \u306B\u4ED5\u4E8B\u3092\u914D\u308B"
---

各処理器には起動完了時刻と並列実行枠数がある。各仕事は一つの枠で起動完了と同時に始まり、指定時間後に終わる。各枠は一仕事に限る。 全仕事の最終完了時刻が最小となる割当を返す。

## API

`assign_startup_slots(processors,durations)`。処理器は `(起動完了時刻,枠数)`。結果の `owner` は仕事順の処理器添字、`finish` は最終時刻。空の仕事列は時刻 0。枠不足なら `nullopt`。時刻・処理時間・枠数は非負32ビット。

~~~cpp
#include "daily/algorithm/ProcessorStartupGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> proc{ {5,2},{8,1} }; std::vector<std::uint32_t> j{1,4,7};
    auto p=assign_startup_slots(proc,j); assert(p && p->finish==12);
}
~~~

## 正当性と計算量

使う枠は最も早く起動するものから埋めればよい。早い枠に短い仕事、遅い枠に長い仕事があるなら、二仕事を入れ替えても遅い方の終了時刻を超えない。よって早い枠から長い仕事を割り当てる。使わない枠を全展開する必要はない。

処理器数 $P$・仕事数 $N$ に対し時間 $O(P\log P+N\log N)$、空間 $O(P+N)$。
