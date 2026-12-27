---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMachineDeadlineReward.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMachineDeadlineReward.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleMachineDeadlineReward.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMachineDeadlineReward.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMachineDeadlineReward.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RewardDeadlineJob {\n  int duration,\
    \ deadline, reward;\n};\nstruct DeadlineRewardPlan {\n  std::int64_t reward;\n\
    \  int finish;\n  std::vector<int> jobs;\n};\ninline DeadlineRewardPlan\nsingle_machine_deadline_reward(const\
    \ std::vector<RewardDeadlineJob> &jobs) {\n  using I = std::int64_t;\n  if (jobs.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    too many jobs\");\n  }\n  int n = int(jobs.size()), h = 0;\n  I available = 0;\n\
    \  std::vector<int> ix(n);\n  std::iota(ix.begin(), ix.end(), 0);\n  for (auto\
    \ j : jobs) {\n    if (j.duration <= 0 || j.deadline < 0) {\n      throw std::invalid_argument(\"\
    invalid job time\");\n    }\n    if (j.duration <= j.deadline && j.reward > 0)\
    \ {\n      h = std::max(h, j.deadline);\n      available += j.duration;\n    }\n\
    \  }\n  h = int(std::min<I>(h, available));\n  if (h > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"time horizon too large\");\n  }\n  std::sort(ix.begin(),\
    \ ix.end(), [&](int a, int b) {\n    return std::tie(jobs[a].deadline, a) < std::tie(jobs[b].deadline,\
    \ b);\n  });\n  std::vector<I> dp(h + 1, -1);\n  dp[0] = 0;\n  std::vector<std::vector<bool>>\
    \ take(n, std::vector<bool>(h + 1));\n  for (int t = 0; t < n; ++t) {\n    auto\
    \ j = jobs[ix[t]];\n    if (j.reward <= 0) {\n      continue;\n    }\n    for\
    \ (int f = std::min(j.deadline, h); f >= j.duration; --f) {\n      if (dp[f -\
    \ j.duration] >= 0 && dp[f] < dp[f - j.duration] + j.reward) {\n        dp[f]\
    \ = dp[f - j.duration] + j.reward;\n        take[t][f] = true;\n      }\n    }\n\
    \  }\n  int f = int(std::max_element(dp.begin(), dp.end()) - dp.begin());\n  DeadlineRewardPlan\
    \ q{dp[f], f, {}};\n  for (int t = n - 1; t >= 0; --t) {\n    if (take[t][f])\
    \ {\n      q.jobs.push_back(ix[t]);\n      f -= jobs[ix[t]].duration;\n    }\n\
    \  }\n  std::reverse(q.jobs.begin(), q.jobs.end());\n  return q;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleMachineDeadlineReward.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleMachineDeadlineReward.hpp
layout: document
title: "\u6240\u8981\u6642\u9593\u3068\u7DE0\u5207\u304C\u7570\u306A\u308B\u4ED5\u4E8B\
  \u304B\u3089\u671F\u9650\u5185\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
---

各仕事の所要時間、締切、完了報酬が与えられる。一台で同時に一件まで、時刻 0 から中断なしで処理するとき、締切内で終わる仕事の報酬の和を最大化する。

## API

`eez::daily::single_machine_deadline_reward(jobs)`

最大報酬と最も早い完了時刻、そのときの仕事番号順（0 始まり）を返す。 各仕事は {duration,deadline,reward}、所要時間は正、締切は非負。報酬の小さい仕事は選ばなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NH)$ 時間、$O(NH+N)$ 空間。$H$ は実行可能な正報酬の仕事の最大締切と所要時間総和の小さい方。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMachineDeadlineReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=single_machine_deadline_reward({ {2,2,3},{1,2,5},{1,3,8} }); assert(q.reward==13 && q.finish==2);
}
~~~

## 成立する理由

選んだ集合は締切の昇順で実行しても間に合う。隣接する締切の逆転を入れ替えても二件のうち遅い締切を超えないためである。この順に、正確な終了時刻ごとの最良報酬を 0–1 DP し、採用した時刻から逆に復元する。

**関連問題：** [典型90 011](https://atcoder.jp/contests/typical90/tasks/typical90_k)
