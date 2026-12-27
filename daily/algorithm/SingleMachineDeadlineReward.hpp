// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMachineDeadlineReward.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMachineDeadlineReward.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct RewardDeadlineJob {
  int duration, deadline, reward;
};
struct DeadlineRewardPlan {
  std::int64_t reward;
  int finish;
  std::vector<int> jobs;
};
inline DeadlineRewardPlan
single_machine_deadline_reward(const std::vector<RewardDeadlineJob> &jobs) {
  using I = std::int64_t;
  if (jobs.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many jobs");
  }
  int n = int(jobs.size()), h = 0;
  I available = 0;
  std::vector<int> ix(n);
  std::iota(ix.begin(), ix.end(), 0);
  for (auto j : jobs) {
    if (j.duration <= 0 || j.deadline < 0) {
      throw std::invalid_argument("invalid job time");
    }
    if (j.duration <= j.deadline && j.reward > 0) {
      h = std::max(h, j.deadline);
      available += j.duration;
    }
  }
  h = int(std::min<I>(h, available));
  if (h > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("time horizon too large");
  }
  std::sort(ix.begin(), ix.end(), [&](int a, int b) {
    return std::tie(jobs[a].deadline, a) < std::tie(jobs[b].deadline, b);
  });
  std::vector<I> dp(h + 1, -1);
  dp[0] = 0;
  std::vector<std::vector<bool>> take(n, std::vector<bool>(h + 1));
  for (int t = 0; t < n; ++t) {
    auto j = jobs[ix[t]];
    if (j.reward <= 0) {
      continue;
    }
    for (int f = std::min(j.deadline, h); f >= j.duration; --f) {
      if (dp[f - j.duration] >= 0 && dp[f] < dp[f - j.duration] + j.reward) {
        dp[f] = dp[f - j.duration] + j.reward;
        take[t][f] = true;
      }
    }
  }
  int f = int(std::max_element(dp.begin(), dp.end()) - dp.begin());
  DeadlineRewardPlan q{dp[f], f, {}};
  for (int t = n - 1; t >= 0; --t) {
    if (take[t][f]) {
      q.jobs.push_back(ix[t]);
      f -= jobs[ix[t]].duration;
    }
  }
  std::reverse(q.jobs.begin(), q.jobs.end());
  return q;
}
} // namespace eez::daily
