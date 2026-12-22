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
    - https://28q.github.io/eezCPLibrary/daily/optimization/ParallelUnitJobSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParallelUnitJobSchedule.hpp
  bundledCode: "#line 2 \"daily/optimization/ParallelUnitJobSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ParallelUnitJobSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct ParallelUnitJob { std::int64_t\
    \ release,deadline; };\nstruct ScheduledUnitJob { std::size_t id,machine;std::int64_t\
    \ start; };\n\ninline std::vector<ScheduledUnitJob> parallel_unit_job_schedule(\n\
    \    std::span<const ParallelUnitJob> jobs,std::size_t machines) {\n    using\
    \ I=std::int64_t;\n    std::vector<std::size_t> tasks;\n    for (std::size_t i=0;i<jobs.size();++i)\
    \ {\n        if (jobs[i].release>jobs[i].deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        if (jobs[i].release<jobs[i].deadline) tasks.push_back(i);\n\
    \    }\n    if (!machines) return {};\n    std::sort(tasks.begin(),tasks.end(),[&](auto\
    \ l,auto r){return jobs[l].release<jobs[r].release;});\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> due;\n    I\
    \ now=tasks.empty()?0:jobs[tasks.front()].release;\n    std::vector<ScheduledUnitJob>\
    \ result;\n    for (std::size_t i=0;i<tasks.size() || !due.empty();) {\n     \
    \   if (due.empty()) now=std::max(now,jobs[tasks[i]].release);\n        while\
    \ (i<tasks.size() && jobs[tasks[i]].release<=now) {\n            const auto j=tasks[i++];\n\
    \            due.emplace(jobs[j].deadline,j);\n        }\n        while (!due.empty()\
    \ && due.top().first<=now) due.pop();\n        if (due.empty()) continue;\n  \
    \      for (std::size_t m=0;m<machines && !due.empty();++m) {\n            result.push_back({due.top().second,m,now});\n\
    \            due.pop();\n        }\n        ++now; // Every selected job has deadline>now.\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParallelUnitJobSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ParallelUnitJobSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct ParallelUnitJob { std::int64_t\
    \ release,deadline; };\nstruct ScheduledUnitJob { std::size_t id,machine;std::int64_t\
    \ start; };\n\ninline std::vector<ScheduledUnitJob> parallel_unit_job_schedule(\n\
    \    std::span<const ParallelUnitJob> jobs,std::size_t machines) {\n    using\
    \ I=std::int64_t;\n    std::vector<std::size_t> tasks;\n    for (std::size_t i=0;i<jobs.size();++i)\
    \ {\n        if (jobs[i].release>jobs[i].deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        if (jobs[i].release<jobs[i].deadline) tasks.push_back(i);\n\
    \    }\n    if (!machines) return {};\n    std::sort(tasks.begin(),tasks.end(),[&](auto\
    \ l,auto r){return jobs[l].release<jobs[r].release;});\n    using Entry=std::pair<I,std::size_t>;\n\
    \    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> due;\n    I\
    \ now=tasks.empty()?0:jobs[tasks.front()].release;\n    std::vector<ScheduledUnitJob>\
    \ result;\n    for (std::size_t i=0;i<tasks.size() || !due.empty();) {\n     \
    \   if (due.empty()) now=std::max(now,jobs[tasks[i]].release);\n        while\
    \ (i<tasks.size() && jobs[tasks[i]].release<=now) {\n            const auto j=tasks[i++];\n\
    \            due.emplace(jobs[j].deadline,j);\n        }\n        while (!due.empty()\
    \ && due.top().first<=now) due.pop();\n        if (due.empty()) continue;\n  \
    \      for (std::size_t m=0;m<machines && !due.empty();++m) {\n            result.push_back({due.top().second,m,now});\n\
    \            due.pop();\n        }\n        ++now; // Every selected job has deadline>now.\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/ParallelUnitJobSchedule.hpp
  requiredBy:
  - tests/daily_profiles_and_bounded_partitions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/ParallelUnitJobSchedule.hpp
layout: document
title: "\u540C\u4E00\u306E\u4E26\u5217\u6A5F\u68B0\u3067\u7DE0\u5207\u5185\u306B\u3067\
  \u304D\u308B\u5358\u4F4D\u9577\u30B8\u30E7\u30D6\u306E\u6700\u5927\u6570"
---

開始可能時刻と締切を持つ単位長の仕事列に対して、同じ機械を複数台使い、締切内に完了できる仕事の最大数と各開始時刻を求める。

## API

- `parallel_unit_job_schedule(jobs,machines)`：各仕事は `ParallelUnitJob{release,deadline}`。時刻は `int64_t` の整数。開始時刻 $t$ が $release\leq t<deadline$ のとき、区間 $[t,t+1)$ に処理できる。
- 結果は元の仕事番号・機械番号・開始時刻の組 `{id,machine,start}`。番号は0始まり。時刻順に返し、同時刻では機械番号を0から振る。締切が同じ候補は元の仕事番号順。
- 空の処理可能区間は選ばない。逆転した区間は `std::invalid_argument`。機械数0では空の結果だが、仕事の区間は検査する。時刻は負も可。

## 使用例

締切が1の2件を時刻0に別々の機械で処理すると、3件目も時刻1に処理できる。

~~~cpp
#include "daily/optimization/ParallelUnitJobSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const ParallelUnitJob jobs[]{ {0,1}, {0,1}, {0,2}};
    const auto r = parallel_unit_job_schedule(jobs, 2);
    assert(r.size() == 3 && r[0].start == 0 && r[1].start == 0);
    assert(r[2].id == 2 && r[2].start == 1);
}
~~~

## 計算量

- 仕事数 $N$ で時間 $O(N\log N)$、空間 $O(N)$。候補のない時間区間は飛ばす。

検索例：単位時間の仕事を複数台に割り振り締切内の個数を最大化、parallel unit job scheduling.
