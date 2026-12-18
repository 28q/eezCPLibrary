---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_density_and_scheduling.cpp
    title: tests/daily_density_and_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct PreemptiveDeadlineJob { std::int64_t release,duration,deadline;\
    \ };\nstruct PreemptiveSchedulePiece { std::size_t job;std::int64_t start,end;\
    \ };\nstruct PreemptiveDeadlineResult {\n    std::optional<std::int64_t> max_lateness;\n\
    \    std::vector<std::int64_t> completion;\n    std::vector<PreemptiveSchedulePiece>\
    \ pieces;\n};\n\ninline PreemptiveDeadlineResult preemptive_deadline_schedule(\n\
    \    std::span<const PreemptiveDeadlineJob> jobs) {\n    using I=std::int64_t;\n\
    \    const auto n=jobs.size();\n    std::vector<I> rem,completion(n);\n    std::vector<std::size_t>\
    \ order(n);\n    for (auto j:jobs) {\n        if (j.release<0 || j.duration<0\
    \ || j.deadline<0)\n            throw std::invalid_argument(\"negative scheduling\
    \ time\");\n        rem.push_back(j.duration);\n    }\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto a,auto b) {\n        return\
    \ jobs[a].release<jobs[b].release;\n    });\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> pending;\n \
    \   std::vector<PreemptiveSchedulePiece> pieces;\n    I now=0;\n    std::size_t\
    \ next=0;\n    while (next<n || !pending.empty()) {\n        if (pending.empty())\
    \ now=std::max(now,jobs[order[next]].release);\n        while (next<n && jobs[order[next]].release<=now)\
    \ {\n            const auto i=order[next++];\n            if (rem[i]) pending.emplace(jobs[i].deadline,i);\n\
    \            else completion[i]=jobs[i].release;\n        }\n        if (pending.empty())\
    \ continue;\n        const auto i=pending.top().second;\n        I run=rem[i];\n\
    \        if (next<n) run=std::min(run,jobs[order[next]].release-now);\n      \
    \  if (run>std::numeric_limits<I>::max()-now)\n            throw std::overflow_error(\"\
    preemptive schedule completion\");\n        const auto end=now+run;\n        if\
    \ (!pieces.empty() && pieces.back().job==i && pieces.back().end==now)\n      \
    \      pieces.back().end=end;\n        else pieces.push_back({i,now,end});\n \
    \       rem[i]-=run;\n        now=end;\n        if (!rem[i]) {pending.pop();completion[i]=end;}\n\
    \    }\n    std::optional<I> lateness;\n    for (std::size_t i=0;i<n;++i) {\n\
    \        auto x=completion[i]-jobs[i].deadline;\n        if (!lateness || x>*lateness)\
    \ lateness=x;\n    }\n    return {lateness,std::move(completion),std::move(pieces)};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PreemptiveDeadlineJob {\
    \ std::int64_t release,duration,deadline; };\nstruct PreemptiveSchedulePiece {\
    \ std::size_t job;std::int64_t start,end; };\nstruct PreemptiveDeadlineResult\
    \ {\n    std::optional<std::int64_t> max_lateness;\n    std::vector<std::int64_t>\
    \ completion;\n    std::vector<PreemptiveSchedulePiece> pieces;\n};\n\ninline\
    \ PreemptiveDeadlineResult preemptive_deadline_schedule(\n    std::span<const\
    \ PreemptiveDeadlineJob> jobs) {\n    using I=std::int64_t;\n    const auto n=jobs.size();\n\
    \    std::vector<I> rem,completion(n);\n    std::vector<std::size_t> order(n);\n\
    \    for (auto j:jobs) {\n        if (j.release<0 || j.duration<0 || j.deadline<0)\n\
    \            throw std::invalid_argument(\"negative scheduling time\");\n    \
    \    rem.push_back(j.duration);\n    }\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto a,auto b) {\n        return\
    \ jobs[a].release<jobs[b].release;\n    });\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> pending;\n \
    \   std::vector<PreemptiveSchedulePiece> pieces;\n    I now=0;\n    std::size_t\
    \ next=0;\n    while (next<n || !pending.empty()) {\n        if (pending.empty())\
    \ now=std::max(now,jobs[order[next]].release);\n        while (next<n && jobs[order[next]].release<=now)\
    \ {\n            const auto i=order[next++];\n            if (rem[i]) pending.emplace(jobs[i].deadline,i);\n\
    \            else completion[i]=jobs[i].release;\n        }\n        if (pending.empty())\
    \ continue;\n        const auto i=pending.top().second;\n        I run=rem[i];\n\
    \        if (next<n) run=std::min(run,jobs[order[next]].release-now);\n      \
    \  if (run>std::numeric_limits<I>::max()-now)\n            throw std::overflow_error(\"\
    preemptive schedule completion\");\n        const auto end=now+run;\n        if\
    \ (!pieces.empty() && pieces.back().job==i && pieces.back().end==now)\n      \
    \      pieces.back().end=end;\n        else pieces.push_back({i,now,end});\n \
    \       rem[i]-=run;\n        now=end;\n        if (!rem[i]) {pending.pop();completion[i]=end;}\n\
    \    }\n    std::optional<I> lateness;\n    for (std::size_t i=0;i<n;++i) {\n\
    \        auto x=completion[i]-jobs[i].deadline;\n        if (!lateness || x>*lateness)\
    \ lateness=x;\n    }\n    return {lateness,std::move(completion),std::move(pieces)};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/PreemptiveDeadlineSchedule.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-19 02:11:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/PreemptiveDeadlineSchedule.hpp
layout: document
title: "\u4E2D\u65AD\u53EF\u80FD\u306A\u4ED5\u4E8B\u306E\u6700\u5927\u9045\u308C\u3092\
  \u6700\u5C0F\u5316"
---

開始可能時刻・処理時間・締切を持つ仕事列に対して、1台で中断と再開を許すとき、完了時刻から締切を引いた値の最大値を最小にする。

## API

- `preemptive_deadline_schedule(jobs)`：仕事は `PreemptiveDeadlineJob{release,duration,deadline}`。
- `max_lateness` は最大遅れ（負なら全仕事が締切より早く完了）、`completion[i]` は元の仕事 $i$ の完了時刻。`pieces` は時間順の実行片 `{job,start,end}`。
- 時間ゼロの仕事は開始可能時刻に完了する。仕事なしでは `max_lateness=nullopt`。

## 制約（適用条件）

- 時刻と処理時間は非負の符号付き64ビット。完了時刻はその範囲内。切り替えに費用や時間がかからない。
- 開始可能な仕事のうち締切最小のものを処理する。仕事数 $N$ に対して時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：リリース時刻のある中断可能スケジューリング、最大遅れ、preemptive earliest deadline first.
