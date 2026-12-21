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
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/PreemptiveDeadlineSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PreemptiveDeadlineSchedule.hpp
  bundledCode: "#line 2 \"daily/optimization/PreemptiveDeadlineSchedule.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/optimization/PreemptiveDeadlineSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PreemptiveDeadlineSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/PreemptiveDeadlineSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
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
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/PreemptiveDeadlineSchedule.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/PreemptiveDeadlineSchedule.hpp
layout: document
title: "\u4E2D\u65AD\u53EF\u80FD\u306A\u4ED5\u4E8B\u306E\u6700\u5927\u9045\u308C\u3092\
  \u6700\u5C0F\u5316"
---

開始可能時刻・処理時間・締切を持つ仕事列に対して、1台で全仕事を中断可能として処理し、最大遅れの最小値と実施計画を求める。

仕事 $i$ の遅れは、完了時刻 $C_i$ から締切 $d_i$ を引いた $C_i-d_i$ とする。締切を過ぎる計画も許し、締切は完了可能性の制約ではない。

## API

- `eez::daily::preemptive_deadline_schedule(jobs)`：`PreemptiveDeadlineJob{release,duration,deadline}` の列を渡す。
- `max_lateness` は最小化した最大遅れ。負なら全仕事が締切より前に完了する。仕事なしでは `nullopt`。
- `completion[i]` は元の0始まりの仕事 $i$ の完了時刻。`pieces` は実行片 `{job,start,end}` を時刻順に並べた列。各片は半開区間で、空き時間は含めない。
- 処理時間0の仕事は `release` 時点で完了し、実行片は作らない。開始可能時刻・処理時間・締切のいずれかが負なら `invalid_argument`、完了時刻が `int64_t` の上限を越えれば `overflow_error`。

## 計算量

切り替えに費用や時間がかからないものとする。開始可能な未完了の仕事のうち締切が最も早いものを実行する。
仕事数 $N>0$ で時間 $O(N\log N)$、空間 $O(N)$。実行片の個数も $O(N)$。

~~~cpp
#include "daily/optimization/PreemptiveDeadlineSchedule.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array jobs{PreemptiveDeadlineJob{0, 8, 20}, PreemptiveDeadlineJob{1, 2, 3}};
    const auto schedule = preemptive_deadline_schedule(jobs);
    assert(schedule.max_lateness == 0 && schedule.pieces.size() == 3);
    assert(schedule.completion[0] == 10 && schedule.completion[1] == 3);
}
~~~
