---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/FarthestSeatRoom.hpp
    title: "\u6700\u8FD1\u508D\u9078\u629E\u70B9\u304B\u3089\u306E\u8DDD\u96E2\u3092\
      \u6700\u5927\u306B\u3059\u308B\u7A7A\u70B9\u306E\u633F\u5165\u30FB\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/FirstExactBloomGap.hpp
    title: "\u4E21\u7AEF\u304C\u6709\u52B9\u3067\u5185\u90E8 K \u70B9\u304C\u7121\u52B9\
      \u306A\u533A\u9593\u306E\u521D\u51FA\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumGapCarryRaises.hpp
    title: "\u96A3\u63A5\u5DEE\u306E\u4E0B\u9650\u3092\u7DAD\u6301\u3059\u308B\u4E00\
      \u70B9\u52A0\u7B97\u3068\u533A\u9593\u548C"
  - icon: ':warning:'
    path: daily/algorithm/NeighborRatingRewards.hpp
    title: "\u96A3\u63A5\u3059\u308B\u5143\u306E\u5024\u306E\u5927\u5C0F\u95A2\u4FC2\
      \u3092\u4FDD\u3064\u6B63\u6574\u6570\u5217\u306E\u6700\u5C0F\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/RainDryLakeAssignment.hpp
    title: "\u540C\u5024\u306E\u9023\u7D9A\u51FA\u73FE\u9593\u3078\u306E\u7A7A\u304D\
      \u4F4D\u7F6E\u306E\u91CD\u8907\u306A\u3057\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/SharedIntervalActivation.hpp
    title: "\u5404\u533A\u9593\u306E\u9078\u629E\u6570\u4E0B\u9650\u3092\u6E80\u305F\
      \u3059\u6700\u5C0F\u70B9\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MinimumGapCarryRaises.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumGapCarryRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumGapCarryRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass MinimumGapCarryRaises\
    \ {\n  using L = std::int64_t;\n  static constexpr L nil = std::numeric_limits<L>::min();\n\
    \  int n_;\n  L bound_;\n  std::vector<L> offset_, pref_, sum_, high_, lazy_;\n\
    \  void setnode(std::size_t p, int l, int r, L x) {\n    sum_[p] = x * (r - l);\n\
    \    high_[p] = x;\n    lazy_[p] = x;\n  }\n  void push(std::size_t p, int l,\
    \ int r) {\n    if (lazy_[p] == nil || r - l <= 1) {\n      return;\n    }\n \
    \   int m = l + (r - l) / 2;\n    setnode(2 * p, l, m, lazy_[p]);\n    setnode(2\
    \ * p + 1, m, r, lazy_[p]);\n    lazy_[p] = nil;\n  }\n  void pull(std::size_t\
    \ p) {\n    sum_[p] = sum_[2 * p] + sum_[2 * p + 1];\n    high_[p] = std::max(high_[2\
    \ * p], high_[2 * p + 1]);\n  }\n  void build(std::size_t p, int l, int r, const\
    \ std::vector<int> &a) {\n    if (r - l == 1) {\n      setnode(p, l, r, L(a[l])\
    \ - offset_[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n    build(2\
    \ * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n  void assign(std::size_t\
    \ p, int l, int r, int ql, int qr, L x) {\n    if (qr <= l || r <= ql) {\n   \
    \   return;\n    }\n    if (ql <= l && r <= qr) {\n      setnode(p, l, r, x);\n\
    \      return;\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n    assign(2\
    \ * p, l, m, ql, qr, x);\n    assign(2 * p + 1, m, r, ql, qr, x);\n    pull(p);\n\
    \  }\n  L query(std::size_t p, int l, int r, int ql, int qr) {\n    if (qr <=\
    \ l || r <= ql) {\n      return 0;\n    }\n    if (ql <= l && r <= qr) {\n   \
    \   return sum_[p];\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n\
    \    return query(2 * p, l, m, ql, qr) + query(2 * p + 1, m, r, ql, qr);\n  }\n\
    \  int first(std::size_t p, int l, int r, L x) {\n    if (high_[p] < x) {\n  \
    \    return n_;\n    }\n    if (r - l == 1) {\n      return l;\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return high_[2 * p] >= x ? first(2\
    \ * p, l, m, x) : first(2 * p + 1, m, r, x);\n  }\n  void index(int i) const {\n\
    \    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid point\"\
    );\n    }\n  }\n\npublic:\n  MinimumGapCarryRaises(const std::vector<int> &a,\
    \ const std::vector<int> &gaps) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    if (gaps.size() != (a.empty() ? 0 : a.size() - 1)) {\n\
    \      throw std::invalid_argument(\"invalid gap count\");\n    }\n    bound_\
    \ = std::numeric_limits<L>::max() / (4 * L(std::max(1, n_)));\n    offset_.resize(n_);\n\
    \    pref_.resize(a.size() + 1);\n    for (int i = 0; i < n_; ++i) {\n      if\
    \ (i) {\n        if (L(a[i - 1]) + gaps[i - 1] > a[i]) {\n          throw std::invalid_argument(\"\
    initial gaps violated\");\n        }\n        offset_[i] = offset_[i - 1] + gaps[i\
    \ - 1];\n      }\n      L t = L(a[i]) - offset_[i];\n      if (offset_[i] < -bound_\
    \ || offset_[i] > bound_ || t < -bound_ || t > bound_) {\n        throw std::overflow_error(\"\
    safe sum domain exceeded\");\n      }\n      pref_[i + 1] = pref_[i] + offset_[i];\n\
    \    }\n    if (n_) {\n      sum_.resize(4 * a.size());\n      high_.resize(4\
    \ * a.size());\n      lazy_.assign(4 * a.size(), nil);\n      build(1, 0, n_,\
    \ a);\n    }\n  }\n  void increment(int i, L d) {\n    index(i);\n    if (d <\
    \ 0) {\n      throw std::invalid_argument(\"negative increment\");\n    }\n  \
    \  if (!d) {\n      return;\n    }\n    L old = query(1, 0, n_, i, i + 1);\n \
    \   if (d > bound_ - old) {\n      throw std::overflow_error(\"safe sum domain\
    \ exceeded\");\n    }\n    L x = old + d;\n    int r = first(1, 0, n_, x);\n \
    \   assign(1, 0, n_, i, r, x);\n  }\n  L sum(int l, int r) {\n    if (l < 0 ||\
    \ l > r || r > n_) {\n      throw std::out_of_range(\"invalid range\");\n    }\n\
    \    return l == r ? 0 : query(1, 0, n_, l, r) + pref_[r] - pref_[l];\n  }\n \
    \ L at(int i) {\n    index(i);\n    return sum(i, i + 1);\n  }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/SharedIntervalActivation.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIntervalActivation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIntervalActivation.hpp.html\n\
    #line 6 \"daily/algorithm/SharedIntervalActivation.hpp\"\n#include <iterator>\n\
    #line 8 \"daily/algorithm/SharedIntervalActivation.hpp\"\n#include <optional>\n\
    #include <set>\n#line 12 \"daily/algorithm/SharedIntervalActivation.hpp\"\n\n\
    namespace eez::daily {\nstruct ActivationQuota {\n  int left, right, count;\n\
    };\ninline std::optional<std::vector<int>> shared_interval_activation(int n,\n\
    \                                                                  std::vector<ActivationQuota>\
    \ a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  bool ok = true;\n  for (auto [l, r, q] : a) {\n    if (l\
    \ < 0 || l > r || r > n || q < 0) {\n      throw std::invalid_argument(\"invalid\
    \ quota\");\n    }\n    ok &= q <= r - l;\n  }\n  if (!ok) {\n    return std::nullopt;\n\
    \  }\n  std::sort(a.begin(), a.end(), [](auto x, auto y) { return x.right < y.right;\
    \ });\n  std::vector<int> bit(n + 1), chosen;\n  std::set<int> free;\n  for (int\
    \ i = 0; i < n; ++i) {\n    free.emplace_hint(free.end(), i);\n  }\n  auto pref\
    \ = [&](int r) {\n    int s = 0;\n    for (; r; r -= r & -r) {\n      s += bit[r];\n\
    \    }\n    return s;\n  };\n  for (auto [l, r, q] : a) {\n    int missing = q\
    \ - (pref(r) - pref(l));\n    while (missing-- > 0) {\n      auto it = std::prev(free.lower_bound(r));\n\
    \      int t = *it;\n      free.erase(it);\n      chosen.push_back(t);\n     \
    \ for (int j = t + 1; j <= n; j += j & -j) {\n        ++bit[j];\n      }\n   \
    \ }\n  }\n  std::sort(chosen.begin(), chosen.end());\n  return chosen;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/RainDryLakeAssignment.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html\n\
    #line 7 \"daily/algorithm/RainDryLakeAssignment.hpp\"\n#include <map>\n#line 12\
    \ \"daily/algorithm/RainDryLakeAssignment.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::optional<std::vector<int>> rain_dry_lake_assignment(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative lake\"\
    );\n    }\n  }\n  std::set<int> dry;\n  std::map<int, int> last;\n  std::vector<int>\
    \ out(a.size(), -1);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!a[i])\
    \ {\n      out[i] = 0;\n      dry.insert(i);\n      continue;\n    }\n    auto\
    \ [p, new_lake] = last.emplace(a[i], i);\n    if (!new_lake) {\n      auto use\
    \ = dry.upper_bound(p->second);\n      if (use == dry.end()) {\n        return\
    \ std::nullopt;\n      }\n      out[*use] = a[i];\n      dry.erase(use);\n   \
    \   p->second = i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FarthestSeatRoom.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestSeatRoom.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestSeatRoom.hpp.html\n\
    #line 11 \"daily/algorithm/FarthestSeatRoom.hpp\"\n#include <tuple>\n#line 13\
    \ \"daily/algorithm/FarthestSeatRoom.hpp\"\n\nnamespace eez::daily {\nclass FarthestSeatRoom\
    \ {\n  int n_;\n  std::set<int> occ_;\n  using Gap = std::tuple<int, int, int,\
    \ int>;\n  std::set<Gap> gaps_;\n  Gap key(int l, int r) const {\n    int place\
    \ = l < 0 ? 0 : r == n_ ? n_ - 1 : l + (r - l) / 2;\n    int d = l < 0 ? r - place\
    \ : r == n_ ? place - l : std::min(place - l, r - place);\n    return {-d, place,\
    \ l, r};\n  }\n  void change(int l, int r, bool insert) {\n    if (r - l <= 1)\
    \ {\n      return;\n    }\n    auto g = key(l, r);\n    if (insert) {\n      gaps_.insert(g);\n\
    \    } else {\n      gaps_.erase(g);\n    }\n  }\n\npublic:\n  explicit FarthestSeatRoom(int\
    \ n) : n_(n) {\n    if (n < 0) {\n      throw std::invalid_argument(\"negative\
    \ seats\");\n    }\n    if (n > std::numeric_limits<int>::max() / 2) {\n     \
    \ throw std::length_error(\"too many seats\");\n    }\n    change(-1, n, true);\n\
    \  }\n  std::optional<int> seat() {\n    if (gaps_.empty()) {\n      return std::nullopt;\n\
    \    }\n    auto [neg, s, l, r] = *gaps_.begin();\n    (void)neg;\n    gaps_.erase(gaps_.begin());\n\
    \    occ_.insert(s);\n    change(l, s, true);\n    change(s, r, true);\n    return\
    \ s;\n  }\n  void leave(int s) {\n    auto it = occ_.find(s);\n    if (it == occ_.end())\
    \ {\n      throw std::invalid_argument(\"seat not occupied\");\n    }\n    auto\
    \ next = std::next(it);\n    int l = it == occ_.begin() ? -1 : *std::prev(it),\
    \ r = next == occ_.end() ? n_ : *next;\n    change(l, s, false);\n    change(s,\
    \ r, false);\n    occ_.erase(it);\n    change(l, r, true);\n  }\n  std::vector<int>\
    \ occupied() const { return {occ_.begin(), occ_.end()}; }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/NeighborRatingRewards.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborRatingRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborRatingRewards.hpp.html\n\
    #line 8 \"daily/algorithm/NeighborRatingRewards.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/NeighborRatingRewards.hpp\"\n\nnamespace eez::daily {\n\
    struct NeighborRewards {\n  std::int64_t total;\n  std::vector<int> amount;\n\
    };\ninline NeighborRewards neighbor_rating_rewards(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> v(n, 1);\n  for (int i = 1; i < n; ++i) {\n\
    \    if (a[i] > a[i - 1]) {\n      v[i] = v[i - 1] + 1;\n    }\n  }\n  for (int\
    \ i = n - 2; i >= 0; --i) {\n    if (a[i] > a[i + 1]) {\n      v[i] = std::max(v[i],\
    \ v[i + 1] + 1);\n    }\n  }\n  return {std::accumulate(v.begin(), v.end(), std::int64_t(0)),\
    \ v};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FirstExactBloomGap.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExactBloomGap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExactBloomGap.hpp.html\n\
    #line 12 \"daily/algorithm/FirstExactBloomGap.hpp\"\n\nnamespace eez::daily {\n\
    struct ExactBloomGap {\n  int day, left, right;\n};\ninline std::optional<ExactBloomGap>\
    \ first_exact_bloom_gap(const std::vector<int> &a, int k) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative gap\");\n  }\n  std::set<int> s;\n  std::optional<ExactBloomGap> first;\n\
    \  int n = (int)a.size();\n  for (int i = 0; i < n; ++i) {\n    int x = a[i];\n\
    \    if (x < 0 || x >= n) {\n      throw std::invalid_argument(\"invalid flower\
    \ position\");\n    }\n    auto [it, ok] = s.insert(x);\n    if (!ok) {\n    \
    \  throw std::invalid_argument(\"duplicate flower\");\n    }\n    if (first) {\n\
    \      continue;\n    }\n    if (it != s.begin()) {\n      int l = *std::prev(it);\n\
    \      if (x - l - 1 == k) {\n        first = ExactBloomGap{i + 1, l, x};\n  \
    \    }\n    }\n    auto nx = std::next(it);\n    if (!first && nx != s.end() &&\
    \ *nx - x - 1 == k) {\n      first = ExactBloomGap{i + 1, x, *nx};\n    }\n  }\n\
    \  return first;\n}\n} // namespace eez::daily\n#line 7 \"tests/sequence_transforms/range2_12.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #line 12 \"tests/sequence_transforms/range2_12.cpp\"\n#include <random>\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static int quotas(int n, const std::vector<ActivationQuota> &a) {\n  int best\
    \ = n + 1;\n  for (unsigned mask = 0; mask < (1u << n); ++mask) {\n    bool ok\
    \ = true;\n    for (auto [l, r, k] : a) {\n      int s = 0;\n      for (int j\
    \ = l; j < r; ++j) {\n        s += (mask >> j) & 1;\n      }\n      ok &= s >=\
    \ k;\n    }\n    if (ok) {\n      best = std::min(best, std::popcount(mask));\n\
    \    }\n  }\n  return best;\n}\nstatic bool dry(const V &a, int day = 0, unsigned\
    \ mask = 0) {\n  if (day == (int)a.size()) {\n    return true;\n  }\n  if (a[day])\
    \ {\n    unsigned b = 1u << a[day];\n    return !(mask & b) && dry(a, day + 1,\
    \ mask | b);\n  }\n  for (int i = 1; i <= 4; ++i) {\n    if (dry(a, day + 1, mask\
    \ & ~(1u << i))) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic\
    \ int reward(const V &a) {\n  int n = (int)a.size(), best = n * (n + 1) / 2;\n\
    \  V v;\n  auto f = [&](auto &&self, int sum) -> void {\n    if (sum > best) {\n\
    \      return;\n    }\n    if ((int)v.size() == n) {\n      best = sum;\n    \
    \  return;\n    }\n    int j = (int)v.size();\n    for (int x = 1; x <= n; ++x)\
    \ {\n      if (!j || ((a[j] <= a[j - 1] || x > v.back()) && (a[j] >= a[j - 1]\
    \ || x < v.back()))) {\n        v.push_back(x);\n        self(self, sum + x);\n\
    \        v.pop_back();\n      }\n    }\n  };\n  f(f, 0);\n  return best;\n}\n\
    int main() {\n  std::mt19937 g(8211223);\n  int count = 0;\n  for (int rep = 0;\
    \ rep < 500; ++rep) {\n    int n = g() % 10;\n    V a(n), k(n ? n - 1 : 0);\n\
    \    if (n) {\n      a[0] = int(g() % 9) - 4;\n    }\n    for (int i = 1; i <\
    \ n; ++i) {\n      k[i - 1] = int(g() % 7) - 3;\n      a[i] = a[i - 1] + k[i -\
    \ 1] + int(g() % 7);\n    }\n    MinimumGapCarryRaises d(a, k);\n    std::vector<L>\
    \ v(a.begin(), a.end());\n    for (int step = 0; step < 15; ++step) {\n      if\
    \ (n) {\n        int i = g() % n, x = g() % 12;\n        v[i] += x;\n        for\
    \ (int j = i + 1; j < n; ++j) {\n          v[j] = std::max(v[j], v[j - 1] + k[j\
    \ - 1]);\n        }\n        d.increment(i, x);\n        for (int j = 0; j < n;\
    \ ++j) {\n          assert(d.at(j) == v[j]);\n        }\n      }\n      int l\
    \ = g() % (n + 1), r = g() % (n + 1);\n      if (l > r) {\n        std::swap(l,\
    \ r);\n      }\n      assert(d.sum(l, r) == std::accumulate(v.begin() + l, v.begin()\
    \ + r, L(0)));\n      ++count;\n    }\n    std::vector<ActivationQuota> tasks;\n\
    \    for (int step = 0; step < 6; ++step) {\n      int l = g() % (n + 1), r =\
    \ g() % (n + 1);\n      if (l > r) {\n        std::swap(l, r);\n      }\n    \
    \  int w = g() % (r - l + 2);\n      tasks.push_back({l, r, w});\n      auto plan\
    \ = shared_interval_activation(n, tasks);\n      int best = quotas(n, tasks);\n\
    \      assert(bool(plan) == (best <= n));\n      if (plan) {\n        assert((int)plan->size()\
    \ == best && std::is_sorted(plan->begin(), plan->end()) &&\n               std::adjacent_find(plan->begin(),\
    \ plan->end()) == plan->end());\n        for (auto [x, y, z] : tasks) {\n    \
    \      int s = 0;\n          for (int j : *plan) {\n            assert(j >= 0\
    \ && j < n);\n            s += j >= x && j < y;\n          }\n          assert(s\
    \ >= z);\n        }\n      }\n      ++count;\n    }\n    V rain(n);\n    for (int\
    \ &x : rain) {\n      x = g() % 5;\n    }\n    auto rd = rain_dry_lake_assignment(rain);\n\
    \    assert(bool(rd) == dry(rain));\n    if (rd) {\n      std::set<int> full;\n\
    \      for (int j = 0; j < n; ++j) {\n        if (rain[j]) {\n          assert((*rd)[j]\
    \ == -1 && !full.count(rain[j]));\n          full.insert(rain[j]);\n        }\
    \ else {\n          full.erase((*rd)[j]);\n        }\n      }\n    }\n    ++count;\n\
    \    FarthestSeatRoom room(n);\n    std::set<int> occ;\n    for (int step = 0;\
    \ step < 25; ++step) {\n      if (!occ.empty() && g() % 3 == 0) {\n        auto\
    \ it = occ.begin();\n        std::advance(it, g() % occ.size());\n        room.leave(*it);\n\
    \        occ.erase(it);\n      } else {\n        int longest = -1, s = -1;\n \
    \       for (int i = 0; i < n; ++i) {\n          if (!occ.count(i)) {\n      \
    \      int near = n;\n            for (int j : occ) {\n              near = std::min(near,\
    \ std::abs(j - i));\n            }\n            if (near > longest) {\n      \
    \        longest = near;\n              s = i;\n            }\n          }\n \
    \       }\n        auto place = room.seat();\n        assert(place.value_or(-1)\
    \ == s);\n        if (s >= 0) {\n          occ.insert(s);\n        }\n      }\n\
    \      assert(room.occupied() == V(occ.begin(), occ.end()));\n      ++count;\n\
    \    }\n    int rn = g() % 7;\n    V rate(rn);\n    for (auto &x : rate) {\n \
    \     x = g() % 4;\n    }\n    auto rewards = neighbor_rating_rewards(rate);\n\
    \    assert(rewards.total == reward(rate) &&\n           rewards.total == std::accumulate(rewards.amount.begin(),\
    \ rewards.amount.end(), L(0)));\n    for (int i = 0; i < rn; ++i) {\n      assert(rewards.amount[i]\
    \ >= 1);\n      if (i && rate[i] != rate[i - 1]) {\n        assert((rate[i] >\
    \ rate[i - 1]) == (rewards.amount[i] > rewards.amount[i - 1]) &&\n           \
    \    rewards.amount[i] != rewards.amount[i - 1]);\n      }\n    }\n    ++count;\n\
    \    V ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n    std::shuffle(ord.begin(),\
    \ ord.end(), g);\n    for (int gap = 0; gap <= n; ++gap) {\n      std::vector<bool>\
    \ opened(n);\n      int day = 0;\n      std::vector<std::pair<int, int>> pairs;\n\
    \      for (int j = 0; j < n && !day; ++j) {\n        opened[ord[j]] = true;\n\
    \        for (int l = 0; l + gap + 1 < n; ++l) {\n          int r = l + gap +\
    \ 1;\n          if (opened[l] && opened[r] &&\n              std::none_of(opened.begin()\
    \ + l + 1, opened.begin() + r, [](bool v) { return v; })) {\n            day =\
    \ j + 1;\n            pairs.emplace_back(l, r);\n          }\n        }\n    \
    \  }\n      auto p = first_exact_bloom_gap(ord, gap);\n      assert(bool(p) ==\
    \ (day > 0));\n      if (p) {\n        assert(p->day == day &&\n             \
    \  std::find(pairs.begin(), pairs.end(), std::pair(p->left, p->right)) != pairs.end());\n\
    \      }\n      ++count;\n    }\n  }\n  assert(shared_interval_activation(7, {{1,\
    \ 4, 2}, {2, 6, 3}, {5, 7, 2}})->size() == 4);\n  assert(!rain_dry_lake_assignment({1,\
    \ 2, 0, 1, 2}));\n  assert(neighbor_rating_rewards({1, 2, 2}).total == 4);\n \
    \ assert(!first_exact_bloom_gap({0, 1, 2}, 1));\n  count += 4;\n  MinimumGapCarryRaises\
    \ d({0}, {});\n  bool e = false;\n  try {\n    d.increment(0, LLONG_MAX);\n  }\
    \ catch (const std::overflow_error &) {\n    e = true;\n  }\n  assert(e && d.at(0)\
    \ == 0);\n  ++count;\n  std::cout << count << \" range edit 12 oracle comparisons\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/MinimumGapCarryRaises.hpp\"\n#include \"daily/algorithm/SharedIntervalActivation.hpp\"\
    \n#include \"daily/algorithm/RainDryLakeAssignment.hpp\"\n#include \"daily/algorithm/FarthestSeatRoom.hpp\"\
    \n#include \"daily/algorithm/NeighborRatingRewards.hpp\"\n#include \"daily/algorithm/FirstExactBloomGap.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\nusing namespace eez::daily;\nusing V =\
    \ std::vector<int>;\nusing L = std::int64_t;\nstatic int quotas(int n, const std::vector<ActivationQuota>\
    \ &a) {\n  int best = n + 1;\n  for (unsigned mask = 0; mask < (1u << n); ++mask)\
    \ {\n    bool ok = true;\n    for (auto [l, r, k] : a) {\n      int s = 0;\n \
    \     for (int j = l; j < r; ++j) {\n        s += (mask >> j) & 1;\n      }\n\
    \      ok &= s >= k;\n    }\n    if (ok) {\n      best = std::min(best, std::popcount(mask));\n\
    \    }\n  }\n  return best;\n}\nstatic bool dry(const V &a, int day = 0, unsigned\
    \ mask = 0) {\n  if (day == (int)a.size()) {\n    return true;\n  }\n  if (a[day])\
    \ {\n    unsigned b = 1u << a[day];\n    return !(mask & b) && dry(a, day + 1,\
    \ mask | b);\n  }\n  for (int i = 1; i <= 4; ++i) {\n    if (dry(a, day + 1, mask\
    \ & ~(1u << i))) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic\
    \ int reward(const V &a) {\n  int n = (int)a.size(), best = n * (n + 1) / 2;\n\
    \  V v;\n  auto f = [&](auto &&self, int sum) -> void {\n    if (sum > best) {\n\
    \      return;\n    }\n    if ((int)v.size() == n) {\n      best = sum;\n    \
    \  return;\n    }\n    int j = (int)v.size();\n    for (int x = 1; x <= n; ++x)\
    \ {\n      if (!j || ((a[j] <= a[j - 1] || x > v.back()) && (a[j] >= a[j - 1]\
    \ || x < v.back()))) {\n        v.push_back(x);\n        self(self, sum + x);\n\
    \        v.pop_back();\n      }\n    }\n  };\n  f(f, 0);\n  return best;\n}\n\
    int main() {\n  std::mt19937 g(8211223);\n  int count = 0;\n  for (int rep = 0;\
    \ rep < 500; ++rep) {\n    int n = g() % 10;\n    V a(n), k(n ? n - 1 : 0);\n\
    \    if (n) {\n      a[0] = int(g() % 9) - 4;\n    }\n    for (int i = 1; i <\
    \ n; ++i) {\n      k[i - 1] = int(g() % 7) - 3;\n      a[i] = a[i - 1] + k[i -\
    \ 1] + int(g() % 7);\n    }\n    MinimumGapCarryRaises d(a, k);\n    std::vector<L>\
    \ v(a.begin(), a.end());\n    for (int step = 0; step < 15; ++step) {\n      if\
    \ (n) {\n        int i = g() % n, x = g() % 12;\n        v[i] += x;\n        for\
    \ (int j = i + 1; j < n; ++j) {\n          v[j] = std::max(v[j], v[j - 1] + k[j\
    \ - 1]);\n        }\n        d.increment(i, x);\n        for (int j = 0; j < n;\
    \ ++j) {\n          assert(d.at(j) == v[j]);\n        }\n      }\n      int l\
    \ = g() % (n + 1), r = g() % (n + 1);\n      if (l > r) {\n        std::swap(l,\
    \ r);\n      }\n      assert(d.sum(l, r) == std::accumulate(v.begin() + l, v.begin()\
    \ + r, L(0)));\n      ++count;\n    }\n    std::vector<ActivationQuota> tasks;\n\
    \    for (int step = 0; step < 6; ++step) {\n      int l = g() % (n + 1), r =\
    \ g() % (n + 1);\n      if (l > r) {\n        std::swap(l, r);\n      }\n    \
    \  int w = g() % (r - l + 2);\n      tasks.push_back({l, r, w});\n      auto plan\
    \ = shared_interval_activation(n, tasks);\n      int best = quotas(n, tasks);\n\
    \      assert(bool(plan) == (best <= n));\n      if (plan) {\n        assert((int)plan->size()\
    \ == best && std::is_sorted(plan->begin(), plan->end()) &&\n               std::adjacent_find(plan->begin(),\
    \ plan->end()) == plan->end());\n        for (auto [x, y, z] : tasks) {\n    \
    \      int s = 0;\n          for (int j : *plan) {\n            assert(j >= 0\
    \ && j < n);\n            s += j >= x && j < y;\n          }\n          assert(s\
    \ >= z);\n        }\n      }\n      ++count;\n    }\n    V rain(n);\n    for (int\
    \ &x : rain) {\n      x = g() % 5;\n    }\n    auto rd = rain_dry_lake_assignment(rain);\n\
    \    assert(bool(rd) == dry(rain));\n    if (rd) {\n      std::set<int> full;\n\
    \      for (int j = 0; j < n; ++j) {\n        if (rain[j]) {\n          assert((*rd)[j]\
    \ == -1 && !full.count(rain[j]));\n          full.insert(rain[j]);\n        }\
    \ else {\n          full.erase((*rd)[j]);\n        }\n      }\n    }\n    ++count;\n\
    \    FarthestSeatRoom room(n);\n    std::set<int> occ;\n    for (int step = 0;\
    \ step < 25; ++step) {\n      if (!occ.empty() && g() % 3 == 0) {\n        auto\
    \ it = occ.begin();\n        std::advance(it, g() % occ.size());\n        room.leave(*it);\n\
    \        occ.erase(it);\n      } else {\n        int longest = -1, s = -1;\n \
    \       for (int i = 0; i < n; ++i) {\n          if (!occ.count(i)) {\n      \
    \      int near = n;\n            for (int j : occ) {\n              near = std::min(near,\
    \ std::abs(j - i));\n            }\n            if (near > longest) {\n      \
    \        longest = near;\n              s = i;\n            }\n          }\n \
    \       }\n        auto place = room.seat();\n        assert(place.value_or(-1)\
    \ == s);\n        if (s >= 0) {\n          occ.insert(s);\n        }\n      }\n\
    \      assert(room.occupied() == V(occ.begin(), occ.end()));\n      ++count;\n\
    \    }\n    int rn = g() % 7;\n    V rate(rn);\n    for (auto &x : rate) {\n \
    \     x = g() % 4;\n    }\n    auto rewards = neighbor_rating_rewards(rate);\n\
    \    assert(rewards.total == reward(rate) &&\n           rewards.total == std::accumulate(rewards.amount.begin(),\
    \ rewards.amount.end(), L(0)));\n    for (int i = 0; i < rn; ++i) {\n      assert(rewards.amount[i]\
    \ >= 1);\n      if (i && rate[i] != rate[i - 1]) {\n        assert((rate[i] >\
    \ rate[i - 1]) == (rewards.amount[i] > rewards.amount[i - 1]) &&\n           \
    \    rewards.amount[i] != rewards.amount[i - 1]);\n      }\n    }\n    ++count;\n\
    \    V ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n    std::shuffle(ord.begin(),\
    \ ord.end(), g);\n    for (int gap = 0; gap <= n; ++gap) {\n      std::vector<bool>\
    \ opened(n);\n      int day = 0;\n      std::vector<std::pair<int, int>> pairs;\n\
    \      for (int j = 0; j < n && !day; ++j) {\n        opened[ord[j]] = true;\n\
    \        for (int l = 0; l + gap + 1 < n; ++l) {\n          int r = l + gap +\
    \ 1;\n          if (opened[l] && opened[r] &&\n              std::none_of(opened.begin()\
    \ + l + 1, opened.begin() + r, [](bool v) { return v; })) {\n            day =\
    \ j + 1;\n            pairs.emplace_back(l, r);\n          }\n        }\n    \
    \  }\n      auto p = first_exact_bloom_gap(ord, gap);\n      assert(bool(p) ==\
    \ (day > 0));\n      if (p) {\n        assert(p->day == day &&\n             \
    \  std::find(pairs.begin(), pairs.end(), std::pair(p->left, p->right)) != pairs.end());\n\
    \      }\n      ++count;\n    }\n  }\n  assert(shared_interval_activation(7, {{1,\
    \ 4, 2}, {2, 6, 3}, {5, 7, 2}})->size() == 4);\n  assert(!rain_dry_lake_assignment({1,\
    \ 2, 0, 1, 2}));\n  assert(neighbor_rating_rewards({1, 2, 2}).total == 4);\n \
    \ assert(!first_exact_bloom_gap({0, 1, 2}, 1));\n  count += 4;\n  MinimumGapCarryRaises\
    \ d({0}, {});\n  bool e = false;\n  try {\n    d.increment(0, LLONG_MAX);\n  }\
    \ catch (const std::overflow_error &) {\n    e = true;\n  }\n  assert(e && d.at(0)\
    \ == 0);\n  ++count;\n  std::cout << count << \" range edit 12 oracle comparisons\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/MinimumGapCarryRaises.hpp
  - daily/algorithm/SharedIntervalActivation.hpp
  - daily/algorithm/RainDryLakeAssignment.hpp
  - daily/algorithm/FarthestSeatRoom.hpp
  - daily/algorithm/NeighborRatingRewards.hpp
  - daily/algorithm/FirstExactBloomGap.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_12.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_12.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_12.cpp
- /library/tests/sequence_transforms/range2_12.cpp.html
title: tests/sequence_transforms/range2_12.cpp
---
