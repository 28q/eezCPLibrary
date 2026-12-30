---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTowerSessions.hpp
    title: "\u4EA4\u4E92\u306B\u5148\u982D1\u30FB2\u9805\u3092\u524A\u9664\u3059\u308B\
      \u5947\u6570\u624B\u306E\u6700\u5C0F\u524A\u9664\u5024\u548C"
  - icon: ':warning:'
    path: daily/algorithm/CyclicIncreasingDayVacation.hpp
    title: "\u9023\u7D50\u3057\u305F 1,\u2026,L_i \u306E\u5468\u671F\u5217\u304B\u3089\
      \u56FA\u5B9A\u9577\u533A\u9593\u306E\u6700\u5927\u548C"
  - icon: ':warning:'
    path: daily/algorithm/DeferredTrapSkippedCosts.hpp
    title: "\u9AD8\u3005 K \u9805\u3092\u98DB\u3070\u3059\u3068\u4EE5\u964D\u306E\u52A0\
      \u7B97\u8CBB\u7528\u304C\u5897\u3048\u308B\u6700\u5C0F\u53D6\u5F97\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ExpiringBatchAppointments.hpp
    title: "\u6307\u5B9A\u6642\u523B\u306E\u5217\u3092\u6700\u5927\u5F85\u3061\u6642\
      \u9593\u30FB\u6709\u52B9\u671F\u9593\u30FB\u500B\u6570\u5236\u9650\u3067\u5206\
      \u5272\u3059\u308B\u6700\u5C0F\u7FA4\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingDequeHarvest.hpp
    title: "\u4E21\u7AEF\u304B\u3089\u53D6\u3063\u305F\u9806\u304C\u53B3\u5BC6\u5897\
      \u52A0\u306B\u306A\u308B\u6700\u9577\u306E\u53D6\u308A\u51FA\u3057\u5217"
  - icon: ':warning:'
    path: daily/algorithm/LengthMultipleRangeAlignment.hpp
    title: "\u533A\u9593\u9577\u306E\u500D\u6570\u3092\u5404\u70B9\u3078\u8DB3\u3057\
      \u3066\u4E09\u624B\u4EE5\u5185\u3067\u76EE\u6A19\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LinearPromotionSavings.hpp
    title: "\u6642\u523B\u3054\u3068\u306E\u5897\u52A0\u91CF\u3092\u6709\u6599\u3067\
      \u5909\u66F4\u3057\u3066\u76EE\u6A19\u5024\u306B\u5230\u9054\u3059\u308B\u6700\
      \u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LengthMultipleRangeAlignment.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthMultipleRangeAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthMultipleRangeAlignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LengthMultipleStep {\n  int left, right;\n  std::vector<std::int64_t>\
    \ delta;\n};\ninline std::vector<LengthMultipleStep> length_multiple_range_alignment(const\
    \ std::vector<int> &a,\n                                                     \
    \                  const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"unequal lengths\");\n  }\n\
    \  using L = std::int64_t;\n  int n = (int)a.size();\n  std::vector<L> diff(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    diff[i] = L(a[i]) - b[i];\n  }\n  std::vector<LengthMultipleStep>\
    \ out;\n  auto fix = [&](int l, std::vector<L> d) {\n    if (std::any_of(d.begin(),\
    \ d.end(), [](L x) { return x != 0; })) {\n      for (int j = 0; j < (int)d.size();\
    \ ++j) {\n        diff[l + j] += d[j];\n      }\n      out.push_back({l, l + (int)d.size(),\
    \ std::move(d)});\n    }\n  };\n  if (!n) {\n    return out;\n  }\n  if (n > 1)\
    \ {\n    std::vector<L> d(n - 1);\n    for (int i = 0; i < n - 1; ++i) {\n   \
    \   d[i] = (diff[i] % n) * (n - 1);\n    }\n    fix(0, std::move(d));\n  }\n \
    \ fix(n - 1, {-diff[n - 1]});\n  std::vector<L> d(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    d[i] = -diff[i];\n  }\n  fix(0, std::move(d));\n  return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IncreasingDequeHarvest.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDequeHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDequeHarvest.hpp.html\n\
    #line 9 \"daily/algorithm/IncreasingDequeHarvest.hpp\"\n#include <string>\n#line\
    \ 11 \"daily/algorithm/IncreasingDequeHarvest.hpp\"\n\nnamespace eez::daily {\n\
    inline std::string increasing_deque_harvest(const std::vector<int> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int l = 0, r = (int)a.size()\
    \ - 1;\n  std::int64_t prev = std::numeric_limits<std::int64_t>::min();\n  std::string\
    \ answer;\n  while (l <= r) {\n    bool L = a[l] > prev, R = a[r] > prev;\n  \
    \  if (!L && !R) {\n      break;\n    }\n    if (L && R && a[l] == a[r]) {\n \
    \     int x = l + 1, y = r - 1;\n      while (x <= r && a[x] > a[x - 1]) {\n \
    \       ++x;\n      }\n      while (y >= l && a[y] > a[y + 1]) {\n        --y;\n\
    \      }\n      if (x - l >= r - y) {\n        answer.append(x - l, 'L');\n  \
    \    } else {\n        answer.append(r - y, 'R');\n      }\n      break;\n   \
    \ }\n    if (L && (!R || a[l] < a[r])) {\n      prev = a[l++];\n      answer +=\
    \ 'L';\n    } else {\n      prev = a[r--];\n      answer += 'R';\n    }\n  }\n\
    \  return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingTowerSessions.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTowerSessions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTowerSessions.hpp.html\n\
    #line 5 \"daily/algorithm/AlternatingTowerSessions.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/AlternatingTowerSessions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AlternatingTowerPlan {\n  std::int64_t cost;\n  std::vector<int> takes;\n\
    };\ninline AlternatingTowerPlan alternating_tower_sessions(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  for (int x : a) {\n    if (x <\
    \ 0) {\n      throw std::invalid_argument(\"negative cost\");\n    }\n  }\n  std::vector<std::array<L,\
    \ 2>> d(n + 1);\n  std::vector<std::array<int, 2>> take(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    for (int p = 0; p < 2; ++p) {\n      d[i][p] = d[i + 1][1 -\
    \ p] + (p ? 0 : a[i]);\n      take[i][p] = 1;\n      if (i + 1 < n) {\n      \
    \  L c = d[i + 2][1 - p] + (p ? 0 : L(a[i]) + a[i + 1]);\n        if (c < d[i][p])\
    \ {\n          d[i][p] = c;\n          take[i][p] = 2;\n        }\n      }\n \
    \   }\n  }\n  std::vector<int> v;\n  for (int i = 0, p = 0; i < n; p ^= 1) {\n\
    \    int k = take[i][p];\n    v.push_back(k);\n    i += k;\n  }\n  return {d[0][0],\
    \ v};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeferredTrapSkippedCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeferredTrapSkippedCosts.hpp.html\n\
    #line 7 \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\n#include <numeric>\n\
    #line 13 \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TrapSkipPlan {\n  std::int64_t cost;\n  std::vector<int> skipped;\n\
    };\ninline TrapSkipPlan deferred_trap_skipped_costs(const std::vector<int> &a,\
    \ int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative skip budget\");\n  }\n  using\
    \ L = std::int64_t;\n  int n = (int)a.size();\n  k = std::min(k, n);\n  using\
    \ E = std::pair<L, int>;\n  std::vector<E> v;\n  for (int i = 0; i < n; ++i) {\n\
    \    v.emplace_back(L(a[i]) - (n - i - 1), i);\n  }\n  std::sort(v.begin(), v.end(),\
    \ std::greater<E>());\n  L base = std::accumulate(a.begin(), a.end(), L(0)), saved\
    \ = 0, best = base;\n  int used = 0;\n  for (int s = 1; s <= k; ++s) {\n    saved\
    \ += v[s - 1].first;\n    L c = base - saved - L(s) * (s - 1) / 2;\n    if (c\
    \ < best) {\n      best = c;\n      used = s;\n    }\n  }\n  std::vector<int>\
    \ ids;\n  for (int i = 0; i < used; ++i) {\n    ids.push_back(v[i].second);\n\
    \  }\n  std::sort(ids.begin(), ids.end());\n  return {best, ids};\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/LinearPromotionSavings.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinearPromotionSavings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinearPromotionSavings.hpp.html\n\
    #line 10 \"daily/algorithm/LinearPromotionSavings.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PromotionPlan {\n  std::int64_t days;\n  int final_grade;\n  std::vector<std::int64_t>\
    \ work;\n};\ninline PromotionPlan linear_promotion_savings(const std::vector<int>\
    \ &a,\n                                              const std::vector<int> &fees,\
    \ int target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty() || a.size() - 1 != fees.size() || target <\
    \ 0 ||\n      !std::is_sorted(a.begin(), a.end()) || a[0] <= 0) {\n    throw std::invalid_argument(\"\
    invalid wage ladder\");\n  }\n  for (int f : fees) {\n    if (f < 0) {\n     \
    \ throw std::invalid_argument(\"negative fee\");\n    }\n  }\n  L time = 0, cash\
    \ = 0, best = std::numeric_limits<L>::max(), last = 0;\n  int chosen = 0, n =\
    \ (int)a.size();\n  std::vector<L> work(n);\n  auto need = [](L c, int pay, int\
    \ rate) { return c >= pay ? L(0) : (pay - c + rate - 1) / rate; };\n  for (int\
    \ i = 0; i < n; ++i) {\n    L more = need(cash, target, a[i]);\n    if (time +\
    \ more < best) {\n      best = time + more;\n      chosen = i;\n      last = more;\n\
    \    }\n    if (i + 1 < n) {\n      L t = need(cash, fees[i], a[i]);\n      work[i]\
    \ = t;\n      time += t + 1;\n      cash += t * a[i] - fees[i];\n    }\n  }\n\
    \  work.resize(chosen + 1);\n  work.back() = last;\n  return {best, chosen, work};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicIncreasingDayVacation.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicIncreasingDayVacation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicIncreasingDayVacation.hpp.html\n\
    #line 10 \"daily/algorithm/CyclicIncreasingDayVacation.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CyclicVacationPlan {\n  std::int64_t reward;\n  int month, day;\n\
    };\ninline CyclicVacationPlan cyclic_increasing_day_vacation(const std::vector<int>\
    \ &a,\n                                                         std::int64_t days)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  auto tri = [](L x) { return x * (x + 1) / 2; };\n  L total\
    \ = 0, all = 0;\n  for (int x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive month\");\n    }\n    L add = tri(x);\n    if (all > std::numeric_limits<L>::max()\
    \ - add) {\n      throw std::overflow_error(\"cycle reward overflows\");\n   \
    \ }\n    all += add;\n    total += x;\n  }\n  if (days < 0 || days > total) {\n\
    \    throw std::invalid_argument(\"duration outside one cycle\");\n  }\n  if (!days)\
    \ {\n    return {0, -1, 0};\n  }\n  int n = (int)a.size(), left = 0;\n  L width\
    \ = 0, value = 0;\n  CyclicVacationPlan ans{-1, -1, 0};\n  for (int t = 0; t <\
    \ 2 * n; ++t) {\n    int m = t % n;\n    while (left < t && width + a[m] - a[left\
    \ % n] >= days) {\n      width -= a[left % n];\n      value -= tri(a[left % n]);\n\
    \      ++left;\n    }\n    width += a[m];\n    value += tri(a[m]);\n    if (width\
    \ >= days) {\n      L c = value - tri(width - days);\n      if (c > ans.reward)\
    \ {\n        ans = {c, m, a[m]};\n      }\n    }\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ExpiringBatchAppointments.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpiringBatchAppointments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExpiringBatchAppointments.hpp.html\n\
    #line 10 \"daily/algorithm/ExpiringBatchAppointments.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AppointmentBatch {\n  int left, right;\n  std::int64_t opened;\n};\n\
    inline std::vector<AppointmentBatch>\nexpiring_batch_appointments(const std::vector<int>\
    \ &a, int capacity, int lifetime, int wait) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (capacity\
    \ <= 0 || lifetime < 0 || wait < 0 || !std::is_sorted(a.begin(), a.end())) {\n\
    \    throw std::invalid_argument(\"invalid appointment settings\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<AppointmentBatch> out;\n  for (int i = 0;\
    \ i < n;) {\n    std::int64_t open = std::int64_t(a[i]) + wait;\n    int j = i;\n\
    \    while (j < n && j - i < capacity && a[j] <= open + lifetime) {\n      ++j;\n\
    \    }\n    out.push_back({i, j, open});\n    i = j;\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n#line 8 \"tests/sequence_transforms/range2_15.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #line 13 \"tests/sequence_transforms/range2_15.cpp\"\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static int harvest(const V &a, int l, int r, L last) {\n  if (l == r) {\n    return\
    \ 0;\n  }\n  int best = 0;\n  if (a[l] > last) {\n    best = 1 + harvest(a, l\
    \ + 1, r, a[l]);\n  }\n  if (a[r - 1] > last) {\n    best = std::max(best, 1 +\
    \ harvest(a, l, r - 1, a[r - 1]));\n  }\n  return best;\n}\nstatic L tower(const\
    \ V &a, int i, bool pay) {\n  if (i == (int)a.size()) {\n    return 0;\n  }\n\
    \  L best = tower(a, i + 1, !pay) + (pay ? a[i] : 0);\n  if (i + 1 < (int)a.size())\
    \ {\n    best = std::min(best, tower(a, i + 2, !pay) + (pay ? L(a[i]) + a[i +\
    \ 1] : 0));\n  }\n  return best;\n}\nstatic int batches(const V &a, int cap, int\
    \ life, int wait) {\n  int n = (int)a.size();\n  V dp(1 << n, n + 1);\n  dp[0]\
    \ = 0;\n  for (int mask = 1; mask < (1 << n); ++mask) {\n    for (int sub = mask;\
    \ sub; sub = (sub - 1) & mask) {\n      if (std::popcount((unsigned)sub) > cap)\
    \ {\n        continue;\n      }\n      int earliest = INT_MAX, latest = INT_MIN;\n\
    \      for (int i = 0; i < n; ++i) {\n        if (sub >> i & 1) {\n          earliest\
    \ = std::min(earliest, a[i] + wait);\n          latest = std::max(latest, a[i]\
    \ - life);\n        }\n      }\n      if (latest <= earliest) {\n        dp[mask]\
    \ = std::min(dp[mask], dp[mask ^ sub] + 1);\n      }\n    }\n  }\n  return dp.back();\n\
    }\nint main() {\n  std::mt19937 gen(153063);\n  int cnt = 0;\n  for (int rep =\
    \ 0; rep < 470; ++rep) {\n    int n = gen() % 9;\n    V a(n), b(n);\n    for (int\
    \ &x : a) {\n      x = int(gen() % 13) - 6;\n    }\n    for (int &x : b) {\n \
    \     x = int(gen() % 13) - 6;\n    }\n    auto plan = length_multiple_range_alignment(a,\
    \ b);\n    std::vector<L> w(a.begin(), a.end());\n    assert(plan.size() <= 3);\n\
    \    for (const auto &o : plan) {\n      assert(o.left >= 0 && o.left < o.right\
    \ && o.right <= n &&\n             (int)o.delta.size() == o.right - o.left);\n\
    \      for (int j = o.left; j < o.right; ++j) {\n        L x = o.delta[j - o.left];\n\
    \        assert(x % (o.right - o.left) == 0);\n        w[j] += x;\n      }\n \
    \   }\n    assert(std::equal(w.begin(), w.end(), b.begin()));\n    ++cnt;\n  \
    \  auto s = increasing_deque_harvest(a);\n    assert((int)s.size() == harvest(a,\
    \ 0, n, LLONG_MIN));\n    int l = 0, r = n;\n    L prev = LLONG_MIN;\n    for\
    \ (char side : s) {\n      assert(l < r && (side == 'L' || side == 'R'));\n  \
    \    int x = side == 'L' ? a[l++] : a[--r];\n      assert(x > prev);\n      prev\
    \ = x;\n    }\n    ++cnt;\n    int nk = gen() % (n + 2);\n    L best = LLONG_MAX;\n\
    \    int bs = INT_MAX;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n  \
    \    int skipped = 0;\n      L cost = 0;\n      for (int i = 0; i < n; ++i) {\n\
    \        if (mask >> i & 1) {\n          ++skipped;\n        } else {\n      \
    \    cost += a[i] + skipped;\n        }\n      }\n      if (skipped <= nk && (cost\
    \ < best || (cost == best && skipped < bs))) {\n        best = cost;\n       \
    \ bs = skipped;\n      }\n    }\n    auto trap = deferred_trap_skipped_costs(a,\
    \ nk);\n    assert(trap.cost == best && (int)trap.skipped.size() == bs &&\n  \
    \         std::is_sorted(trap.skipped.begin(), trap.skipped.end()));\n    int\
    \ skips = 0;\n    L replay = 0;\n    for (int i = 0; i < n; ++i) {\n      if (skips\
    \ < bs && trap.skipped[skips] == i) {\n        ++skips;\n      } else {\n    \
    \    replay += a[i] + skips;\n      }\n    }\n    assert(replay == best && skips\
    \ == bs);\n    ++cnt;\n    for (int &x : a) {\n      x = gen() % 7;\n    }\n \
    \   auto p = alternating_tower_sessions(a);\n    assert(p.cost == tower(a, 0,\
    \ true));\n    int i = 0;\n    p.cost *= -1;\n    for (int j = 0; j < (int)p.takes.size();\
    \ ++j) {\n      int k = p.takes[j];\n      assert(k >= 1 && k <= 2 && i + k <=\
    \ n);\n      if (!(j % 2)) {\n        p.cost += std::accumulate(a.begin() + i,\
    \ a.begin() + i + k, L(0));\n      }\n      i += k;\n    }\n    assert(i == n\
    \ && p.cost == 0);\n    ++cnt;\n    std::sort(b.begin(), b.end());\n    int cap\
    \ = gen() % 4 + 1, life = gen() % 5, wait = gen() % 5;\n    auto apps = expiring_batch_appointments(b,\
    \ cap, life, wait);\n    assert((int)apps.size() == batches(b, cap, life, wait));\n\
    \    int idx = 0;\n    for (auto [f, to, open] : apps) {\n      assert(f == idx\
    \ && to > f && to - f <= cap);\n      for (int j = f; j < to; ++j) {\n       \
    \ auto at = std::max<L>(open, b[j]);\n        assert(at <= open + life && at <=\
    \ L(b[j]) + wait);\n      }\n      idx = to;\n    }\n    assert(idx == n);\n \
    \   ++cnt;\n    if (n) {\n      V rate(n), fee(n - 1);\n      int v0 = 1 + gen()\
    \ % 3;\n      for (int &x : rate) {\n        v0 += gen() % 3;\n        x = v0;\n\
    \      }\n      for (int &x : fee) {\n        x = gen() % 14;\n      }\n     \
    \ int goal = gen() % 23;\n      auto saving = linear_promotion_savings(rate, fee,\
    \ goal);\n      std::set<std::pair<int, int>> states{{0, 0}};\n      int day =\
    \ 0;\n      while (\n          std::none_of(states.begin(), states.end(), [&](auto\
    \ st) { return st.second >= goal; })) {\n        std::set<std::pair<int, int>>\
    \ next;\n        for (auto [j, cash] : states) {\n          next.emplace(j, cash\
    \ + rate[j]);\n          if (j + 1 < n && cash >= fee[j]) {\n            next.emplace(j\
    \ + 1, cash - fee[j]);\n          }\n        }\n        states = next;\n     \
    \   ++day;\n      }\n      assert(saving.days == day && (int)saving.work.size()\
    \ == saving.final_grade + 1);\n      L cash = 0, days = saving.final_grade;\n\
    \      for (int j = 0; j <= saving.final_grade; ++j) {\n        days += saving.work[j];\n\
    \        cash += rate[j] * saving.work[j];\n        if (j < saving.final_grade)\
    \ {\n          assert(cash >= fee[j]);\n          cash -= fee[j];\n        }\n\
    \      }\n      assert(days == day && cash >= goal);\n      ++cnt;\n      V month(n),\
    \ expanded;\n      for (int &x : month) {\n        x = 1 + gen() % 6;\n      \
    \  for (int j = 1; j <= x; ++j) {\n          expanded.push_back(j);\n        }\n\
    \      }\n      int total = (int)expanded.size();\n      for (int period = 0;\
    \ period <= total; ++period) {\n        L want = 0;\n        for (int start =\
    \ 0; start < total; ++start) {\n          L val = 0;\n          for (int t = 0;\
    \ t < period; ++t) {\n            val += expanded[(start + t) % total];\n    \
    \      }\n          want = std::max(want, val);\n        }\n        auto va =\
    \ cyclic_increasing_day_vacation(month, period);\n        assert(va.reward ==\
    \ want);\n        if (period) {\n          int end = std::accumulate(month.begin(),\
    \ month.begin() + va.month, 0) + va.day - 1;\n          L actual = 0;\n      \
    \    for (int j = 0; j < period; ++j) {\n            actual += expanded[(end -\
    \ j + total) % total];\n          }\n          assert(actual == want);\n     \
    \   }\n        ++cnt;\n      }\n    }\n  }\n  auto p = length_multiple_range_alignment({INT_MIN,\
    \ INT_MAX}, {INT_MAX, INT_MIN});\n  std::vector<L> v = {INT_MIN, INT_MAX};\n \
    \ for (auto &t : p) {\n    for (int i = t.left; i < t.right; ++i) {\n      v[i]\
    \ += t.delta[i - t.left];\n    }\n  }\n  assert((v == std::vector<L>{INT_MAX,\
    \ INT_MIN}));\n  assert(cyclic_increasing_day_vacation({INT_MAX}, 1).reward ==\
    \ INT_MAX);\n  cnt += 2;\n  std::cout << cnt << \" range edit 15 oracle comparisons\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/LengthMultipleRangeAlignment.hpp\"\n#include \"\
    daily/algorithm/IncreasingDequeHarvest.hpp\"\n#include \"daily/algorithm/AlternatingTowerSessions.hpp\"\
    \n#include \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\n#include \"daily/algorithm/LinearPromotionSavings.hpp\"\
    \n#include \"daily/algorithm/CyclicIncreasingDayVacation.hpp\"\n#include \"daily/algorithm/ExpiringBatchAppointments.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nstatic int harvest(const\
    \ V &a, int l, int r, L last) {\n  if (l == r) {\n    return 0;\n  }\n  int best\
    \ = 0;\n  if (a[l] > last) {\n    best = 1 + harvest(a, l + 1, r, a[l]);\n  }\n\
    \  if (a[r - 1] > last) {\n    best = std::max(best, 1 + harvest(a, l, r - 1,\
    \ a[r - 1]));\n  }\n  return best;\n}\nstatic L tower(const V &a, int i, bool\
    \ pay) {\n  if (i == (int)a.size()) {\n    return 0;\n  }\n  L best = tower(a,\
    \ i + 1, !pay) + (pay ? a[i] : 0);\n  if (i + 1 < (int)a.size()) {\n    best =\
    \ std::min(best, tower(a, i + 2, !pay) + (pay ? L(a[i]) + a[i + 1] : 0));\n  }\n\
    \  return best;\n}\nstatic int batches(const V &a, int cap, int life, int wait)\
    \ {\n  int n = (int)a.size();\n  V dp(1 << n, n + 1);\n  dp[0] = 0;\n  for (int\
    \ mask = 1; mask < (1 << n); ++mask) {\n    for (int sub = mask; sub; sub = (sub\
    \ - 1) & mask) {\n      if (std::popcount((unsigned)sub) > cap) {\n        continue;\n\
    \      }\n      int earliest = INT_MAX, latest = INT_MIN;\n      for (int i =\
    \ 0; i < n; ++i) {\n        if (sub >> i & 1) {\n          earliest = std::min(earliest,\
    \ a[i] + wait);\n          latest = std::max(latest, a[i] - life);\n        }\n\
    \      }\n      if (latest <= earliest) {\n        dp[mask] = std::min(dp[mask],\
    \ dp[mask ^ sub] + 1);\n      }\n    }\n  }\n  return dp.back();\n}\nint main()\
    \ {\n  std::mt19937 gen(153063);\n  int cnt = 0;\n  for (int rep = 0; rep < 470;\
    \ ++rep) {\n    int n = gen() % 9;\n    V a(n), b(n);\n    for (int &x : a) {\n\
    \      x = int(gen() % 13) - 6;\n    }\n    for (int &x : b) {\n      x = int(gen()\
    \ % 13) - 6;\n    }\n    auto plan = length_multiple_range_alignment(a, b);\n\
    \    std::vector<L> w(a.begin(), a.end());\n    assert(plan.size() <= 3);\n  \
    \  for (const auto &o : plan) {\n      assert(o.left >= 0 && o.left < o.right\
    \ && o.right <= n &&\n             (int)o.delta.size() == o.right - o.left);\n\
    \      for (int j = o.left; j < o.right; ++j) {\n        L x = o.delta[j - o.left];\n\
    \        assert(x % (o.right - o.left) == 0);\n        w[j] += x;\n      }\n \
    \   }\n    assert(std::equal(w.begin(), w.end(), b.begin()));\n    ++cnt;\n  \
    \  auto s = increasing_deque_harvest(a);\n    assert((int)s.size() == harvest(a,\
    \ 0, n, LLONG_MIN));\n    int l = 0, r = n;\n    L prev = LLONG_MIN;\n    for\
    \ (char side : s) {\n      assert(l < r && (side == 'L' || side == 'R'));\n  \
    \    int x = side == 'L' ? a[l++] : a[--r];\n      assert(x > prev);\n      prev\
    \ = x;\n    }\n    ++cnt;\n    int nk = gen() % (n + 2);\n    L best = LLONG_MAX;\n\
    \    int bs = INT_MAX;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n  \
    \    int skipped = 0;\n      L cost = 0;\n      for (int i = 0; i < n; ++i) {\n\
    \        if (mask >> i & 1) {\n          ++skipped;\n        } else {\n      \
    \    cost += a[i] + skipped;\n        }\n      }\n      if (skipped <= nk && (cost\
    \ < best || (cost == best && skipped < bs))) {\n        best = cost;\n       \
    \ bs = skipped;\n      }\n    }\n    auto trap = deferred_trap_skipped_costs(a,\
    \ nk);\n    assert(trap.cost == best && (int)trap.skipped.size() == bs &&\n  \
    \         std::is_sorted(trap.skipped.begin(), trap.skipped.end()));\n    int\
    \ skips = 0;\n    L replay = 0;\n    for (int i = 0; i < n; ++i) {\n      if (skips\
    \ < bs && trap.skipped[skips] == i) {\n        ++skips;\n      } else {\n    \
    \    replay += a[i] + skips;\n      }\n    }\n    assert(replay == best && skips\
    \ == bs);\n    ++cnt;\n    for (int &x : a) {\n      x = gen() % 7;\n    }\n \
    \   auto p = alternating_tower_sessions(a);\n    assert(p.cost == tower(a, 0,\
    \ true));\n    int i = 0;\n    p.cost *= -1;\n    for (int j = 0; j < (int)p.takes.size();\
    \ ++j) {\n      int k = p.takes[j];\n      assert(k >= 1 && k <= 2 && i + k <=\
    \ n);\n      if (!(j % 2)) {\n        p.cost += std::accumulate(a.begin() + i,\
    \ a.begin() + i + k, L(0));\n      }\n      i += k;\n    }\n    assert(i == n\
    \ && p.cost == 0);\n    ++cnt;\n    std::sort(b.begin(), b.end());\n    int cap\
    \ = gen() % 4 + 1, life = gen() % 5, wait = gen() % 5;\n    auto apps = expiring_batch_appointments(b,\
    \ cap, life, wait);\n    assert((int)apps.size() == batches(b, cap, life, wait));\n\
    \    int idx = 0;\n    for (auto [f, to, open] : apps) {\n      assert(f == idx\
    \ && to > f && to - f <= cap);\n      for (int j = f; j < to; ++j) {\n       \
    \ auto at = std::max<L>(open, b[j]);\n        assert(at <= open + life && at <=\
    \ L(b[j]) + wait);\n      }\n      idx = to;\n    }\n    assert(idx == n);\n \
    \   ++cnt;\n    if (n) {\n      V rate(n), fee(n - 1);\n      int v0 = 1 + gen()\
    \ % 3;\n      for (int &x : rate) {\n        v0 += gen() % 3;\n        x = v0;\n\
    \      }\n      for (int &x : fee) {\n        x = gen() % 14;\n      }\n     \
    \ int goal = gen() % 23;\n      auto saving = linear_promotion_savings(rate, fee,\
    \ goal);\n      std::set<std::pair<int, int>> states{{0, 0}};\n      int day =\
    \ 0;\n      while (\n          std::none_of(states.begin(), states.end(), [&](auto\
    \ st) { return st.second >= goal; })) {\n        std::set<std::pair<int, int>>\
    \ next;\n        for (auto [j, cash] : states) {\n          next.emplace(j, cash\
    \ + rate[j]);\n          if (j + 1 < n && cash >= fee[j]) {\n            next.emplace(j\
    \ + 1, cash - fee[j]);\n          }\n        }\n        states = next;\n     \
    \   ++day;\n      }\n      assert(saving.days == day && (int)saving.work.size()\
    \ == saving.final_grade + 1);\n      L cash = 0, days = saving.final_grade;\n\
    \      for (int j = 0; j <= saving.final_grade; ++j) {\n        days += saving.work[j];\n\
    \        cash += rate[j] * saving.work[j];\n        if (j < saving.final_grade)\
    \ {\n          assert(cash >= fee[j]);\n          cash -= fee[j];\n        }\n\
    \      }\n      assert(days == day && cash >= goal);\n      ++cnt;\n      V month(n),\
    \ expanded;\n      for (int &x : month) {\n        x = 1 + gen() % 6;\n      \
    \  for (int j = 1; j <= x; ++j) {\n          expanded.push_back(j);\n        }\n\
    \      }\n      int total = (int)expanded.size();\n      for (int period = 0;\
    \ period <= total; ++period) {\n        L want = 0;\n        for (int start =\
    \ 0; start < total; ++start) {\n          L val = 0;\n          for (int t = 0;\
    \ t < period; ++t) {\n            val += expanded[(start + t) % total];\n    \
    \      }\n          want = std::max(want, val);\n        }\n        auto va =\
    \ cyclic_increasing_day_vacation(month, period);\n        assert(va.reward ==\
    \ want);\n        if (period) {\n          int end = std::accumulate(month.begin(),\
    \ month.begin() + va.month, 0) + va.day - 1;\n          L actual = 0;\n      \
    \    for (int j = 0; j < period; ++j) {\n            actual += expanded[(end -\
    \ j + total) % total];\n          }\n          assert(actual == want);\n     \
    \   }\n        ++cnt;\n      }\n    }\n  }\n  auto p = length_multiple_range_alignment({INT_MIN,\
    \ INT_MAX}, {INT_MAX, INT_MIN});\n  std::vector<L> v = {INT_MIN, INT_MAX};\n \
    \ for (auto &t : p) {\n    for (int i = t.left; i < t.right; ++i) {\n      v[i]\
    \ += t.delta[i - t.left];\n    }\n  }\n  assert((v == std::vector<L>{INT_MAX,\
    \ INT_MIN}));\n  assert(cyclic_increasing_day_vacation({INT_MAX}, 1).reward ==\
    \ INT_MAX);\n  cnt += 2;\n  std::cout << cnt << \" range edit 15 oracle comparisons\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LengthMultipleRangeAlignment.hpp
  - daily/algorithm/IncreasingDequeHarvest.hpp
  - daily/algorithm/AlternatingTowerSessions.hpp
  - daily/algorithm/DeferredTrapSkippedCosts.hpp
  - daily/algorithm/LinearPromotionSavings.hpp
  - daily/algorithm/CyclicIncreasingDayVacation.hpp
  - daily/algorithm/ExpiringBatchAppointments.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_15.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_15.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_15.cpp
- /library/tests/sequence_transforms/range2_15.cpp.html
title: tests/sequence_transforms/range2_15.cpp
---
