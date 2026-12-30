---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ContiguousRobotBudget.hpp
    title: "max C[i]+\u533A\u9593\u9577\xD7sum R[i] \u304C\u4E0A\u9650\u4EE5\u4E0B\
      \u306E\u6700\u9577\u533A\u9593"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicPrefixHarvest.hpp
    title: "\u5468\u671F\u7684\u306A\u63A5\u982D\u8F9E\u52A0\u7B97\u304B\u56FA\u5B9A\
      \u70B9\u6570\u306E\u52A0\u7B97\u3068\u5168\u4EE3\u51650\u3092\u9078\u3076\u6700\
      \u5927\u5F97\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/PrefixRecordTrainGroups.hpp
    title: "\u63A5\u982D\u8F9E\u6700\u5C0F\u5024\u5217\u306E\u6975\u5927\u540C\u5024\
      \u533A\u9593\u3092\u70B9\u6E1B\u7B97\u3067\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/SingleEditTurningPoints.hpp
    title: "\u4E00\u70B9\u7F6E\u63DB\u3067\u53B3\u5BC6\u306A\u5C71\u3068\u8C37\u3092\
      \u6700\u5C11\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrideMonotoneReplacements.hpp
    title: "i \u3068 i+K \u306E\u5024\u304C\u975E\u6E1B\u5C11\u306B\u306A\u308B\u6700\
      \u5C0F\u4E00\u70B9\u7F6E\u63DB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/WaterTankFirstArrivals.hpp
    title: "\u5DE6\u7AEF\u304B\u3089\u6CE8\u6C34\u3057\u305F\u3068\u304D\u5404\u4ED5\
      \u5207\u308A\u3092\u521D\u3081\u3066\u8D8A\u3048\u308B\u6642\u523B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PrefixRecordTrainGroups.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRecordTrainGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRecordTrainGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass PrefixRecordTrainGroups {\n  std::vector<int> a_;\n  std::set<int>\
    \ leaders_;\n  void valid(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= a_.size()) {\n      throw std::out_of_range(\"invalid position\");\n    }\n\
    \  }\n\npublic:\n  explicit PrefixRecordTrainGroups(const std::vector<int> &a)\
    \ : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n      if (leaders_.empty() || a[i] <\
    \ a[*leaders_.rbegin()]) {\n        leaders_.emplace_hint(leaders_.end(), i);\n\
    \      }\n    }\n  }\n  void decrease_to(int i, int cap) {\n    valid(i);\n  \
    \  if (cap > a_[i]) {\n      throw std::invalid_argument(\"not a decrease\");\n\
    \    }\n    a_[i] = cap;\n    auto it = leaders_.lower_bound(i);\n    if (it !=\
    \ leaders_.begin() && a_[*std::prev(it)] <= cap) {\n      return;\n    }\n   \
    \ it = leaders_.insert(it, i);\n    for (++it; it != leaders_.end() && a_[*it]\
    \ >= cap;) {\n      it = leaders_.erase(it);\n    }\n  }\n  int group_count()\
    \ const { return static_cast<int>(leaders_.size()); }\n  int speed(int i) const\
    \ {\n    valid(i);\n    return a_[*std::prev(leaders_.upper_bound(i))];\n  }\n\
    \  std::vector<int> leaders() const { return {leaders_.begin(), leaders_.end()};\
    \ }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleEditTurningPoints.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleEditTurningPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleEditTurningPoints.hpp.html\n\
    #line 9 \"daily/algorithm/SingleEditTurningPoints.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TurningPointEdit {\n  int count, index, value;\n};\ninline TurningPointEdit\
    \ single_edit_turning_points(std::vector<int> a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  auto turn = [&](int i) {\n    return i > 0 && i + 1 < n &&\n\
    \           ((a[i] > a[i - 1] && a[i] > a[i + 1]) || (a[i] < a[i - 1] && a[i]\
    \ < a[i + 1]));\n  };\n  int initial = 0;\n  for (int i = 1; i + 1 < n; ++i) {\n\
    \    initial += turn(i);\n  }\n  TurningPointEdit answer{initial, -1, 0};\n  for\
    \ (int i = 0; i < n; ++i) {\n    int old = a[i], before = turn(i - 1) + turn(i)\
    \ + turn(i + 1);\n    for (int j : {i - 1, i + 1}) {\n      if (j >= 0 && j <\
    \ n) {\n        a[i] = a[j];\n        int val = initial - before + turn(i - 1)\
    \ + turn(i) + turn(i + 1);\n        if (val < answer.count) {\n          answer\
    \ = {val, i, a[i]};\n        }\n      }\n    }\n    a[i] = old;\n  }\n  return\
    \ answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StrideMonotoneReplacements.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideMonotoneReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrideMonotoneReplacements.hpp.html\n\
    #line 9 \"daily/algorithm/StrideMonotoneReplacements.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StrideRepair {\n  int changed;\n  std::vector<int> values;\n};\ninline\
    \ StrideRepair stride_monotone_replacements(const std::vector<int> &a, int k)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive stride\");\n  }\n  int n\
    \ = (int)a.size();\n  auto result = a;\n  int kept = 0;\n  for (int s = 0; s <\
    \ std::min(k, n); ++s) {\n    std::vector<int> ix, tops, ends, prev;\n    int\
    \ len = (n - 1 - s) / k + 1;\n    for (int j = 0; j < len; ++j) {\n      int i\
    \ = s + j * k;\n      ix.push_back(i);\n      int p = (int)(std::upper_bound(tops.begin(),\
    \ tops.end(), a[i]) - tops.begin());\n      prev.push_back(p ? ends[p - 1] : -1);\n\
    \      if (p == (int)tops.size()) {\n        tops.push_back(a[i]);\n        ends.push_back(j);\n\
    \      } else {\n        tops[p] = a[i];\n        ends[p] = j;\n      }\n    }\n\
    \    std::vector<int> keep;\n    for (int j = ends.back(); j >= 0; j = prev[j])\
    \ {\n      keep.push_back(j);\n    }\n    std::reverse(keep.begin(), keep.end());\n\
    \    kept += (int)keep.size();\n    int t = 0;\n    for (int j = 0; j < len; ++j)\
    \ {\n      while (t + 1 < (int)keep.size() && keep[t + 1] <= j) {\n        ++t;\n\
    \      }\n      result[ix[j]] = a[ix[keep[t]]];\n    }\n  }\n  return {n - kept,\
    \ result};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WaterTankFirstArrivals.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WaterTankFirstArrivals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WaterTankFirstArrivals.hpp.html\n\
    #line 6 \"daily/algorithm/WaterTankFirstArrivals.hpp\"\n#include <cstdint>\n#line\
    \ 9 \"daily/algorithm/WaterTankFirstArrivals.hpp\"\n#include <utility>\n#line\
    \ 11 \"daily/algorithm/WaterTankFirstArrivals.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::int64_t> water_tank_first_arrivals(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<int,\
    \ int>> st;\n  std::int64_t total = 0;\n  std::vector<std::int64_t> ans;\n  for\
    \ (int h : a) {\n    if (h < 0) {\n      throw std::invalid_argument(\"negative\
    \ wall\");\n    }\n    int count = 1;\n    while (!st.empty() && st.back().first\
    \ <= h) {\n      auto [x, m] = st.back();\n      st.pop_back();\n      count +=\
    \ m;\n      total -= std::int64_t(x) * m;\n    }\n    st.emplace_back(h, count);\n\
    \    total += std::int64_t(h) * count;\n    ans.push_back(total + 1);\n  }\n \
    \ return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ContiguousRobotBudget.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContiguousRobotBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContiguousRobotBudget.hpp.html\n\
    #line 7 \"daily/algorithm/ContiguousRobotBudget.hpp\"\n#include <deque>\n#line\
    \ 12 \"daily/algorithm/ContiguousRobotBudget.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<int, int> contiguous_robot_budget(const std::vector<int> &a,\n\
    \                                                   const std::vector<int> &running,\n\
    \                                                   std::int64_t budget) {\n \
    \ if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != running.size() || budget < 0) {\n    throw std::invalid_argument(\"invalid\
    \ budget or length\");\n  }\n  std::deque<int> q;\n  std::pair<int, int> best{0,\
    \ 0};\n  std::int64_t sum = 0;\n  int l = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if (a[i] < 0 || running[i] < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n    while (!q.empty() && a[q.back()] <= a[i]) {\n  \
    \    q.pop_back();\n    }\n    q.push_back(i);\n    sum += running[i];\n    while\
    \ (l <= i && (a[q.front()] > budget || sum > (budget - a[q.front()]) / (i - l\
    \ + 1))) {\n      if (q.front() == l) {\n        q.pop_front();\n      }\n   \
    \   sum -= running[l++];\n    }\n    if (i + 1 - l > best.second - best.first)\
    \ {\n      best = {l, i + 1};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/PeriodicPrefixHarvest.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPrefixHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPrefixHarvest.hpp.html\n\
    #line 10 \"daily/algorithm/PeriodicPrefixHarvest.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PrefixHarvestPlan {\n  std::int64_t score, first_day;\n};\ninline\
    \ PrefixHarvestPlan periodic_prefix_harvest(const std::vector<int> &a,\n     \
    \                                            const std::vector<int> &widths,\n\
    \                                                 std::int64_t days) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty() || widths.empty()\
    \ || days < 0) {\n    throw std::invalid_argument(\"empty input or negative days\"\
    );\n  }\n  int n = (int)a.size();\n  for (int w : widths) {\n    if (w <= 0 ||\
    \ w > n) {\n      throw std::invalid_argument(\"invalid width\");\n    }\n  }\n\
    \  std::vector<std::int64_t> v(a.begin(), a.end());\n  PrefixHarvestPlan best{0,\
    \ 0};\n  for (std::int64_t d = 1; d <= std::min(days, 2 * std::int64_t(n) + 1);\
    \ ++d) {\n    int fixed = 0;\n    for (int i = 0; i < n; ++i) {\n      fixed +=\
    \ v[i] == i + 1;\n    }\n    auto val = fixed + (days - d) / 2;\n    if (!best.first_day\
    \ || val > best.score) {\n      best = {val, d};\n    }\n    int w = widths[static_cast<std::size_t>(d\
    \ - 1) % widths.size()];\n    for (int i = 0; i < w; ++i) {\n      ++v[i];\n \
    \   }\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 7 \"tests/sequence_transforms/range2_11.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <random>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static int turning(const V &a) {\n  int cnt = 0;\n  for (int i = 1; i + 1 < (int)a.size();\
    \ ++i) {\n    cnt += (a[i - 1] < a[i] && a[i + 1] < a[i]) || (a[i - 1] > a[i]\
    \ && a[i + 1] > a[i]);\n  }\n  return cnt;\n}\nstatic int repair(const V &a, int\
    \ k) {\n  int n = (int)a.size(), best = 0;\n  for (int m = 0; m < (1 << n); ++m)\
    \ {\n    int kept = 0;\n    bool ok = true;\n    for (int i = 0; i < n; ++i) {\n\
    \      if (m >> i & 1) {\n        ++kept;\n        for (int j = i + k; j < n;\
    \ j += k) {\n          if (m >> j & 1) {\n            ok &= a[i] <= a[j];\n  \
    \        }\n        }\n      }\n    }\n    if (ok) {\n      best = std::max(best,\
    \ kept);\n    }\n  }\n  return n - best;\n}\nstatic std::vector<L> water(const\
    \ V &a) {\n  int n = (int)a.size();\n  V v(n + 1);\n  std::vector<L> t(n);\n \
    \ for (int d = 1; n && !t.back(); ++d) {\n    ++v[0];\n    for (int j = 1; j <=\
    \ n; ++j) {\n      if (v[j - 1] > v[j] && v[j - 1] > a[j - 1]) {\n        --v[j\
    \ - 1];\n        ++v[j];\n        if (!t[j - 1]) {\n          t[j - 1] = d;\n\
    \        }\n      }\n    }\n    assert(d < 1000);\n  }\n  return t;\n}\nstatic\
    \ L farm(V a, const V &w, int d, int day = 0) {\n  if (day == d) {\n    return\
    \ 0;\n  }\n  int s = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    s +=\
    \ a[i] == i + 1;\n  }\n  auto got = s + farm(V(a.size(), 0), w, d, day + 1);\n\
    \  for (int i = 0; i < w[day % w.size()]; ++i) {\n    ++a[i];\n  }\n  return std::max(got,\
    \ farm(a, w, d, day + 1));\n}\nint main() {\n  int count = 0;\n  std::mt19937\
    \ g(119911);\n  for (int rep = 0; rep < 640; ++rep) {\n    int n = g() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n   \
    \ auto x = a;\n    int naive = turning(x);\n    for (int i = 0; i < n; ++i) {\n\
    \      auto old = x[i];\n      for (int y = -5; y <= 5; ++y) {\n        x[i] =\
    \ y;\n        naive = std::min(naive, turning(x));\n      }\n      x[i] = old;\n\
    \    }\n    auto t = single_edit_turning_points(a);\n    assert(t.count == naive);\n\
    \    if (t.index != -1) {\n      x[t.index] = t.value;\n    }\n    assert(turning(x)\
    \ == naive);\n    ++count;\n    for (int k = 1; k <= n + 1; ++k) {\n      auto\
    \ s = stride_monotone_replacements(a, k);\n      assert(s.changed == repair(a,\
    \ k));\n      int delta = 0;\n      for (int j = 0; j < n; ++j) {\n        delta\
    \ += a[j] != s.values[j];\n        if (j + k < n) {\n          assert(s.values[j]\
    \ <= s.values[j + k]);\n        }\n      }\n      assert(delta == s.changed);\n\
    \      ++count;\n    }\n    PrefixRecordTrainGroups p(a);\n    V v = a;\n    for\
    \ (int j = 0; j < 19; ++j) {\n      if (n) {\n        int i = g() % n;\n     \
    \   v[i] -= g() % 5;\n        p.decrease_to(i, v[i]);\n      }\n      V leaders;\n\
    \      int low = 0;\n      for (int i = 0; i < n; ++i) {\n        if (!i || v[i]\
    \ < low) {\n          low = v[i];\n          leaders.push_back(i);\n        }\n\
    \        assert(p.speed(i) == low);\n      }\n      assert(p.group_count() ==\
    \ (int)leaders.size() && p.leaders() == leaders);\n      ++count;\n    }\n   \
    \ V heights(n), cost(n), run(n);\n    for (int i = 0; i < n; ++i) {\n      heights[i]\
    \ = g() % 6;\n      cost[i] = g() % 9;\n      run[i] = g() % 8;\n    }\n    assert(water_tank_first_arrivals(heights)\
    \ == water(heights));\n    ++count;\n    L b = g() % 140;\n    std::pair<int,\
    \ int> best{0, 0};\n    for (int i = 0; i < n; ++i) {\n      int charge = 0;\n\
    \      L sum = 0;\n      for (int j = i; j < n; ++j) {\n        charge = std::max(charge,\
    \ cost[j]);\n        sum += run[j];\n        if (charge + (j - i + 1) * sum <=\
    \ b && j - i + 1 > best.second - best.first) {\n          best = {i, j + 1};\n\
    \        }\n      }\n    }\n    assert(contiguous_robot_budget(cost, run, b) ==\
    \ best);\n    ++count;\n    if (n) {\n      int m = g() % 6 + 1, d = g() % 10;\n\
    \      V w(m);\n      for (int &z : w) {\n        z = g() % n + 1;\n      }\n\
    \      auto v2 = periodic_prefix_harvest(a, w, d);\n      assert(v2.score == farm(a,\
    \ w, d));\n      if (d) {\n        assert(v2.first_day >= 1 && v2.first_day <=\
    \ d);\n        int got = 0;\n        auto tmp = a;\n        for (int day = 0;\
    \ day < d; ++day) {\n          if (day + 1 == v2.first_day ||\n              (day\
    \ + 1 > v2.first_day && (day + 1 - v2.first_day) % 2 == 0)) {\n            for\
    \ (int j = 0; j < n; ++j) {\n              got += tmp[j] == j + 1;\n         \
    \   }\n            tmp.assign(n, 0);\n          } else {\n            for (int\
    \ j = 0; j < w[day % m]; ++j) {\n              ++tmp[j];\n            }\n    \
    \      }\n        }\n        assert(got == v2.score);\n      }\n      ++count;\n\
    \    }\n  }\n  assert((water_tank_first_arrivals({3, 1, 4, 1, 5}) == std::vector<L>{4,\
    \ 5, 13, 14, 26}));\n  assert((water_tank_first_arrivals(V(6, 1000000000)) ==\n\
    \          std::vector<L>{1000000001, 2000000001, 3000000001LL, 4000000001LL,\
    \ 5000000001LL,\n                         6000000001LL}));\n  assert((water_tank_first_arrivals(\n\
    \              {748, 169, 586, 329, 972, 529, 432, 519, 408, 587, 138, 249, 656,\
    \ 114, 632}) ==\n          std::vector<L>{749, 918, 1921, 2250, 4861, 5390, 5822,\
    \ 6428, 6836, 7796, 7934, 8294,\n                         10109, 10223, 11373}));\n\
    \  count += 3;\n  assert(periodic_prefix_harvest({1, 2, 3}, {1, 3, 2, 3}, 4).score\
    \ == 4);\n  assert(periodic_prefix_harvest({6, 1, 2, 4, 1, 5}, {6, 6}, 3).score\
    \ == 3);\n  assert(periodic_prefix_harvest({0, 5, 0, 5, 0}, {5}, 1).score == 0);\n\
    \  assert(periodic_prefix_harvest({1}, {1}, 1).score == 1);\n  assert(periodic_prefix_harvest({1,\
    \ 2, 3}, {1, 3, 2, 3}, 6).score == 5);\n  count += 5;\n  V big(100000, INT_MAX);\n\
    \  auto v = contiguous_robot_budget(big, big, LLONG_MAX);\n  assert(v.second -\
    \ v.first == 65536);\n  assert(periodic_prefix_harvest({1}, {1}, LLONG_MAX).score\
    \ == LLONG_MAX / 2 + 1);\n  count += 2;\n  std::cout << count << \" range edit\
    \ 11 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/PrefixRecordTrainGroups.hpp\"\n#include \"daily/algorithm/SingleEditTurningPoints.hpp\"\
    \n#include \"daily/algorithm/StrideMonotoneReplacements.hpp\"\n#include \"daily/algorithm/WaterTankFirstArrivals.hpp\"\
    \n#include \"daily/algorithm/ContiguousRobotBudget.hpp\"\n#include \"daily/algorithm/PeriodicPrefixHarvest.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <random>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static int turning(const V &a) {\n  int cnt = 0;\n  for (int i = 1; i + 1 < (int)a.size();\
    \ ++i) {\n    cnt += (a[i - 1] < a[i] && a[i + 1] < a[i]) || (a[i - 1] > a[i]\
    \ && a[i + 1] > a[i]);\n  }\n  return cnt;\n}\nstatic int repair(const V &a, int\
    \ k) {\n  int n = (int)a.size(), best = 0;\n  for (int m = 0; m < (1 << n); ++m)\
    \ {\n    int kept = 0;\n    bool ok = true;\n    for (int i = 0; i < n; ++i) {\n\
    \      if (m >> i & 1) {\n        ++kept;\n        for (int j = i + k; j < n;\
    \ j += k) {\n          if (m >> j & 1) {\n            ok &= a[i] <= a[j];\n  \
    \        }\n        }\n      }\n    }\n    if (ok) {\n      best = std::max(best,\
    \ kept);\n    }\n  }\n  return n - best;\n}\nstatic std::vector<L> water(const\
    \ V &a) {\n  int n = (int)a.size();\n  V v(n + 1);\n  std::vector<L> t(n);\n \
    \ for (int d = 1; n && !t.back(); ++d) {\n    ++v[0];\n    for (int j = 1; j <=\
    \ n; ++j) {\n      if (v[j - 1] > v[j] && v[j - 1] > a[j - 1]) {\n        --v[j\
    \ - 1];\n        ++v[j];\n        if (!t[j - 1]) {\n          t[j - 1] = d;\n\
    \        }\n      }\n    }\n    assert(d < 1000);\n  }\n  return t;\n}\nstatic\
    \ L farm(V a, const V &w, int d, int day = 0) {\n  if (day == d) {\n    return\
    \ 0;\n  }\n  int s = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    s +=\
    \ a[i] == i + 1;\n  }\n  auto got = s + farm(V(a.size(), 0), w, d, day + 1);\n\
    \  for (int i = 0; i < w[day % w.size()]; ++i) {\n    ++a[i];\n  }\n  return std::max(got,\
    \ farm(a, w, d, day + 1));\n}\nint main() {\n  int count = 0;\n  std::mt19937\
    \ g(119911);\n  for (int rep = 0; rep < 640; ++rep) {\n    int n = g() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n   \
    \ auto x = a;\n    int naive = turning(x);\n    for (int i = 0; i < n; ++i) {\n\
    \      auto old = x[i];\n      for (int y = -5; y <= 5; ++y) {\n        x[i] =\
    \ y;\n        naive = std::min(naive, turning(x));\n      }\n      x[i] = old;\n\
    \    }\n    auto t = single_edit_turning_points(a);\n    assert(t.count == naive);\n\
    \    if (t.index != -1) {\n      x[t.index] = t.value;\n    }\n    assert(turning(x)\
    \ == naive);\n    ++count;\n    for (int k = 1; k <= n + 1; ++k) {\n      auto\
    \ s = stride_monotone_replacements(a, k);\n      assert(s.changed == repair(a,\
    \ k));\n      int delta = 0;\n      for (int j = 0; j < n; ++j) {\n        delta\
    \ += a[j] != s.values[j];\n        if (j + k < n) {\n          assert(s.values[j]\
    \ <= s.values[j + k]);\n        }\n      }\n      assert(delta == s.changed);\n\
    \      ++count;\n    }\n    PrefixRecordTrainGroups p(a);\n    V v = a;\n    for\
    \ (int j = 0; j < 19; ++j) {\n      if (n) {\n        int i = g() % n;\n     \
    \   v[i] -= g() % 5;\n        p.decrease_to(i, v[i]);\n      }\n      V leaders;\n\
    \      int low = 0;\n      for (int i = 0; i < n; ++i) {\n        if (!i || v[i]\
    \ < low) {\n          low = v[i];\n          leaders.push_back(i);\n        }\n\
    \        assert(p.speed(i) == low);\n      }\n      assert(p.group_count() ==\
    \ (int)leaders.size() && p.leaders() == leaders);\n      ++count;\n    }\n   \
    \ V heights(n), cost(n), run(n);\n    for (int i = 0; i < n; ++i) {\n      heights[i]\
    \ = g() % 6;\n      cost[i] = g() % 9;\n      run[i] = g() % 8;\n    }\n    assert(water_tank_first_arrivals(heights)\
    \ == water(heights));\n    ++count;\n    L b = g() % 140;\n    std::pair<int,\
    \ int> best{0, 0};\n    for (int i = 0; i < n; ++i) {\n      int charge = 0;\n\
    \      L sum = 0;\n      for (int j = i; j < n; ++j) {\n        charge = std::max(charge,\
    \ cost[j]);\n        sum += run[j];\n        if (charge + (j - i + 1) * sum <=\
    \ b && j - i + 1 > best.second - best.first) {\n          best = {i, j + 1};\n\
    \        }\n      }\n    }\n    assert(contiguous_robot_budget(cost, run, b) ==\
    \ best);\n    ++count;\n    if (n) {\n      int m = g() % 6 + 1, d = g() % 10;\n\
    \      V w(m);\n      for (int &z : w) {\n        z = g() % n + 1;\n      }\n\
    \      auto v2 = periodic_prefix_harvest(a, w, d);\n      assert(v2.score == farm(a,\
    \ w, d));\n      if (d) {\n        assert(v2.first_day >= 1 && v2.first_day <=\
    \ d);\n        int got = 0;\n        auto tmp = a;\n        for (int day = 0;\
    \ day < d; ++day) {\n          if (day + 1 == v2.first_day ||\n              (day\
    \ + 1 > v2.first_day && (day + 1 - v2.first_day) % 2 == 0)) {\n            for\
    \ (int j = 0; j < n; ++j) {\n              got += tmp[j] == j + 1;\n         \
    \   }\n            tmp.assign(n, 0);\n          } else {\n            for (int\
    \ j = 0; j < w[day % m]; ++j) {\n              ++tmp[j];\n            }\n    \
    \      }\n        }\n        assert(got == v2.score);\n      }\n      ++count;\n\
    \    }\n  }\n  assert((water_tank_first_arrivals({3, 1, 4, 1, 5}) == std::vector<L>{4,\
    \ 5, 13, 14, 26}));\n  assert((water_tank_first_arrivals(V(6, 1000000000)) ==\n\
    \          std::vector<L>{1000000001, 2000000001, 3000000001LL, 4000000001LL,\
    \ 5000000001LL,\n                         6000000001LL}));\n  assert((water_tank_first_arrivals(\n\
    \              {748, 169, 586, 329, 972, 529, 432, 519, 408, 587, 138, 249, 656,\
    \ 114, 632}) ==\n          std::vector<L>{749, 918, 1921, 2250, 4861, 5390, 5822,\
    \ 6428, 6836, 7796, 7934, 8294,\n                         10109, 10223, 11373}));\n\
    \  count += 3;\n  assert(periodic_prefix_harvest({1, 2, 3}, {1, 3, 2, 3}, 4).score\
    \ == 4);\n  assert(periodic_prefix_harvest({6, 1, 2, 4, 1, 5}, {6, 6}, 3).score\
    \ == 3);\n  assert(periodic_prefix_harvest({0, 5, 0, 5, 0}, {5}, 1).score == 0);\n\
    \  assert(periodic_prefix_harvest({1}, {1}, 1).score == 1);\n  assert(periodic_prefix_harvest({1,\
    \ 2, 3}, {1, 3, 2, 3}, 6).score == 5);\n  count += 5;\n  V big(100000, INT_MAX);\n\
    \  auto v = contiguous_robot_budget(big, big, LLONG_MAX);\n  assert(v.second -\
    \ v.first == 65536);\n  assert(periodic_prefix_harvest({1}, {1}, LLONG_MAX).score\
    \ == LLONG_MAX / 2 + 1);\n  count += 2;\n  std::cout << count << \" range edit\
    \ 11 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PrefixRecordTrainGroups.hpp
  - daily/algorithm/SingleEditTurningPoints.hpp
  - daily/algorithm/StrideMonotoneReplacements.hpp
  - daily/algorithm/WaterTankFirstArrivals.hpp
  - daily/algorithm/ContiguousRobotBudget.hpp
  - daily/algorithm/PeriodicPrefixHarvest.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_11.cpp
- /library/tests/sequence_transforms/range2_11.cpp.html
title: tests/sequence_transforms/range2_11.cpp
---
