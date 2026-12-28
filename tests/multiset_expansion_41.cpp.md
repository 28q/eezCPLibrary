---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CappedFairGiftContributions.hpp
    title: "\u5404\u4EBA\u306E\u652F\u6255\u4E0A\u9650\u3092\u5B88\u308A\u3001\u5171\
      \u540C\u8CFC\u5165\u4EE3\u3092\u6700\u3082\u5747\u7B49\u306B\u5272\u308A\u632F\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CommonAgingServiceQueue.hpp
    title: "\u5F85\u3061\u6642\u9593\u306B\u6BD4\u4F8B\u3057\u3066\u512A\u5148\u5EA6\
      \u304C\u5897\u3059\u5F85\u3061\u884C\u5217\u3092\u51E6\u7406\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CommonPerformerChangeOrder.hpp
    title: "\u9023\u7D9A\u51FA\u6F14\u306B\u3088\u308B\u65E9\u7740\u66FF\u3048\u56DE\
      \u6570\u3092\u6700\u5C0F\u306B\u3059\u308B\u6F14\u76EE\u9806\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistrictWastedVoteLedger.hpp
    title: "\u5730\u533A\u5225\u306E\u6295\u7968\u8A18\u9332\u304B\u3089\u52DD\u8005\
      \u3068\u4F59\u5270\u7968\u30FB\u6B7B\u7968\u3092\u96C6\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DoublingDemandInventory.hpp
    title: "\u5404\u671F\u306B\u500D\u5897\u3059\u308B\u5728\u5EAB\u3067\u6307\u5B9A\
      \u6D88\u8CBB\u3092\u6E80\u305F\u305B\u308B\u304B\u3092\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExclusiveProjectSignups.hpp
    title: "\u8907\u6570\u56E3\u4F53\u3078\u306E\u91CD\u8907\u767B\u9332\u3092\u9664\
      \u304D\u3001\u56E3\u4F53\u5225\u306E\u6709\u52B9\u4EBA\u6570\u3092\u9806\u4F4D\
      \u3065\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LosingDistrictVoteCeiling.hpp
    title: "\u52DD\u5229\u5730\u533A\u6570\u306E\u4E0A\u9650\u3092\u5B88\u3063\u3066\
      \u96C6\u3081\u3089\u308C\u308B\u6700\u591A\u5F97\u7968\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReleasedTitleReadingOrder.hpp
    title: "\u6642\u523B\u4ED8\u304D\u3067\u5897\u3048\u308B\u672C\u3092\u984C\u540D\
      \u9806\u306B\u8AAD\u307F\u3001\u5404\u518A\u306E\u8AAD\u4E86\u6642\u523B\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RentalEventBilling.hpp
    title: "\u8CB8\u51FA\u30FB\u8FD4\u5374\u30FB\u640D\u50B7\u30A4\u30D9\u30F3\u30C8\
      \u304B\u3089\u5229\u7528\u8005\u3054\u3068\u306E\u8ACB\u6C42\u3092\u96C6\u8A08\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RollingFrequencyCutoff.hpp
    title: "\u76F4\u8FD1\u306E\u65E5\u8A8C\u304B\u3089\u540C\u7387\u3092\u542B\u3081\
      \u305F\u4E0A\u4F4D\u8A9E\u3092\u5217\u6319\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CappedFairGiftContributions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedFairGiftContributions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\ncapped_fair_gift_contributions(std::span<const\
    \ std::uint32_t> cap, std::uint64_t total) {\n  std::vector<std::size_t> order(cap.size());\n\
    \  std::iota(order.begin(), order.end(), std::size_t{0});\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](auto i, auto j) { return cap[i] != cap[j] ? cap[i]\
    \ > cap[j] : i < j; });\n  std::vector<std::uint32_t> out(cap.size());\n  auto\
    \ left = total;\n  for (auto n = cap.size(); n; --n) {\n    auto i = order[n -\
    \ 1];\n    if (left / n >= cap[i]) {\n      out[i] = cap[i];\n      left -= cap[i];\n\
    \      continue;\n    }\n    for (std::size_t j = 0; j < n; ++j) {\n      out[order[j]]\
    \ = static_cast<std::uint32_t>(left / n + (j < left % n));\n    }\n    left =\
    \ 0;\n    break;\n  }\n  if (left) {\n    return std::nullopt;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RollingFrequencyCutoff.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingFrequencyCutoff.hpp.html\n\
    #line 5 \"daily/algorithm/RollingFrequencyCutoff.hpp\"\n#include <deque>\n#include\
    \ <map>\n#include <set>\n#line 9 \"daily/algorithm/RollingFrequencyCutoff.hpp\"\
    \n#include <stdexcept>\n#include <string>\n#include <utility>\n#line 13 \"daily/algorithm/RollingFrequencyCutoff.hpp\"\
    \n\nnamespace eez::daily {\nclass RollingFrequencyCutoff {\n  using Count = std::int64_t;\n\
    \  using Day = std::map<std::string, Count>;\n  std::size_t days_, min_;\n  std::deque<Day>\
    \ history_;\n  Day total_;\n  std::set<std::pair<Count, std::string>> rank_;\n\
    \  void change(const std::string &w, Count delta) {\n    auto &old = total_[w];\n\
    \    if (old) {\n      rank_.erase({-old, w});\n    }\n    old += delta;\n   \
    \ if (old) {\n      rank_.insert({-old, w});\n    } else {\n      total_.erase(w);\n\
    \    }\n  }\n\npublic:\n  explicit RollingFrequencyCutoff(std::size_t days, std::size_t\
    \ min_length = 0)\n      : days_(days), min_(min_length) {\n    if (!days) {\n\
    \      throw std::invalid_argument(\"zero days\");\n    }\n  }\n  void add_day(std::span<const\
    \ std::string> words) {\n    if (history_.size() == days_) {\n      for (const\
    \ auto &[w, c] : history_.front()) {\n        change(w, -c);\n      }\n      history_.pop_front();\n\
    \    }\n    auto &d = history_.emplace_back();\n    for (const auto &w : words)\
    \ {\n      if (w.size() >= min_) {\n        ++d[w];\n      }\n    }\n    for (const\
    \ auto &[w, c] : d) {\n      change(w, c);\n    }\n  }\n  std::vector<std::pair<std::string,\
    \ std::int64_t>> top(std::size_t k) const {\n    std::vector<std::pair<std::string,\
    \ Count>> r;\n    for (const auto &[m, w] : rank_) {\n      if (!k || (r.size()\
    \ >= k && r.back().second != -m)) {\n        break;\n      }\n      r.emplace_back(w,\
    \ -m);\n    }\n    return r;\n  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RentalEventBilling.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RentalEventBilling.hpp.html\n\
    #line 9 \"daily/algorithm/RentalEventBilling.hpp\"\n\nnamespace eez::daily {\n\
    class RentalEventBilling {\npublic:\n  struct Tariff {\n    std::uint32_t price,\
    \ pickup, per_km;\n  };\n\nprivate:\n  struct Account {\n    std::optional<std::string>\
    \ car;\n    std::uint64_t bill = 0;\n    bool bad = false;\n  };\n  std::map<std::string,\
    \ Tariff> catalog_;\n  std::map<std::string, Account> accounts_;\n\npublic:\n\
    \  explicit RentalEventBilling(std::map<std::string, Tariff> catalog)\n      :\
    \ catalog_(std::move(catalog)) {}\n  void pickup(std::string name, const std::string\
    \ &model) {\n    auto c = catalog_.find(model);\n    if (c == catalog_.end())\
    \ {\n      throw std::invalid_argument(\"unknown model\");\n    }\n    auto &s\
    \ = accounts_[name];\n    if (s.car) {\n      s.bad = true;\n    } else {\n  \
    \    s.car = model;\n      s.bill += c->second.pickup;\n    }\n  }\n  void give_back(std::string\
    \ name, std::uint32_t km) {\n    auto &s = accounts_[name];\n    if (!s.car) {\n\
    \      s.bad = true;\n    } else {\n      s.bill += std::uint64_t(catalog_.at(*s.car).per_km)\
    \ * km;\n      s.car.reset();\n    }\n  }\n  void damage(std::string name, std::uint32_t\
    \ pct) {\n    if (pct > 100) {\n      throw std::invalid_argument(\"percentage\"\
    );\n    }\n    auto &s = accounts_[name];\n    if (!s.car) {\n      s.bad = true;\n\
    \    } else {\n      s.bill += (std::uint64_t(catalog_.at(*s.car).price) * pct\
    \ + 99) / 100;\n    }\n  }\n  std::map<std::string, std::optional<std::uint64_t>>\
    \ charges() const {\n    std::map<std::string, std::optional<std::uint64_t>> r;\n\
    \    for (const auto &[n, s] : accounts_) {\n      r[n] = s.bad || s.car ? std::nullopt\
    \ : std::optional{s.bill};\n    }\n    return r;\n  }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LosingDistrictVoteCeiling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LosingDistrictVoteCeiling.hpp.html\n\
    #line 11 \"daily/algorithm/LosingDistrictVoteCeiling.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::vector<std::uint32_t>>\nlosing_district_vote_ceiling(std::span<const\
    \ std::uint32_t> pop, std::size_t win_limit) {\n  std::vector<std::size_t> idx(pop.size());\n\
    \  std::iota(idx.begin(), idx.end(), std::size_t{0});\n  std::sort(idx.begin(),\
    \ idx.end(), [&](auto a, auto b) { return pop[a] > pop[b]; });\n  std::vector<std::uint32_t>\
    \ v(pop.size());\n  std::uint64_t total = 0;\n  for (std::size_t i = 0; i < idx.size();\
    \ ++i) {\n    auto j = idx[i];\n    if (!(pop[j] & 1)) {\n      throw std::invalid_argument(\"\
    positive odd population required\");\n    }\n    v[j] = i < win_limit ? pop[j]\
    \ : pop[j] / 2;\n    total += v[j];\n  }\n  return {total, std::move(v)};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/CommonPerformerChangeOrder.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonPerformerChangeOrder.hpp.html\n\
    #line 4 \"daily/algorithm/CommonPerformerChangeOrder.hpp\"\n#include <bit>\n#line\
    \ 11 \"daily/algorithm/CommonPerformerChangeOrder.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<int, std::vector<unsigned>>\ncommon_performer_change_order(std::span<const\
    \ std::uint64_t> masks) {\n  if (masks.size() > 18) {\n    throw std::length_error(\"\
    at most 18 routines\");\n  }\n  unsigned n = static_cast<unsigned>(masks.size());\n\
    \  if (!n) {\n    return {};\n  }\n  unsigned lim = 1u << n;\n  std::vector<int>\
    \ d(std::size_t(lim) * n, 1000000);\n  std::vector<unsigned char> par(d.size());\n\
    \  for (unsigned j = 0; j < n; ++j) {\n    d[(1u << j) * n + j] = 0;\n  }\n  for\
    \ (unsigned m = 1; m < lim; ++m) {\n    for (unsigned j = 0; j < n; ++j) {\n \
    \     if (m >> j & 1) {\n        for (unsigned k = 0; k < n; ++k) {\n        \
    \  if (!(m >> k & 1)) {\n            auto t = (m | (1u << k)) * n + k;\n     \
    \       auto c = d[m * n + j] + std::popcount(masks[j] & masks[k]);\n        \
    \    if (c < d[t]) {\n              d[t] = c;\n              par[t] = static_cast<unsigned\
    \ char>(j);\n            }\n          }\n        }\n      }\n    }\n  }\n  unsigned\
    \ m = lim - 1, j = 0;\n  for (unsigned i = 1; i < n; ++i) {\n    if (d[m * n +\
    \ i] < d[m * n + j]) {\n      j = i;\n    }\n  }\n  auto z = d[m * n + j];\n \
    \ std::vector<unsigned> order;\n  while (m) {\n    order.push_back(j);\n    auto\
    \ prev = par[m * n + j];\n    m ^= 1u << j;\n    j = prev;\n  }\n  std::reverse(order.begin(),\
    \ order.end());\n  return {z, std::move(order)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ExclusiveProjectSignups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExclusiveProjectSignups.hpp.html\n\
    #line 10 \"daily/algorithm/ExclusiveProjectSignups.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::string, std::size_t>>\nexclusive_project_signups(const\
    \ std::map<std::string, std::vector<std::string>> &sheets) {\n  std::map<std::string,\
    \ std::optional<std::string>> owner;\n  std::map<std::string, std::size_t> count;\n\
    \  for (const auto &[g, members] : sheets) {\n    count[g] = 0;\n    for (const\
    \ auto &s : members) {\n      auto [it, added] = owner.emplace(s, g);\n      if\
    \ (!added && it->second && *it->second != g) {\n        it->second.reset();\n\
    \      }\n    }\n  }\n  for (const auto &[name, group] : owner) {\n    if (group)\
    \ {\n      ++count[*group];\n    }\n  }\n  std::vector<std::pair<std::string,\
    \ std::size_t>> r(count.begin(), count.end());\n  std::sort(r.begin(), r.end(),\
    \ [](const auto &a, const auto &b) {\n    return a.second != b.second ? a.second\
    \ > b.second : a.first < b.first;\n  });\n  return r;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/CommonAgingServiceQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAgingServiceQueue.hpp.html\n\
    #line 10 \"daily/algorithm/CommonAgingServiceQueue.hpp\"\n\nnamespace eez::daily\
    \ {\nclass CommonAgingServiceQueue {\n  using Key = std::pair<std::int64_t, std::string>;\n\
    \  std::uint32_t rate_;\n  std::set<Key> q_;\n  std::map<std::string, std::int64_t>\
    \ mark_;\n\npublic:\n  explicit CommonAgingServiceQueue(std::uint32_t rate) :\
    \ rate_(rate) {\n    if (rate > 2147483647u) {\n      throw std::out_of_range(\"\
    rate\");\n    }\n  }\n  void arrive(std::uint32_t time, std::string name, std::uint32_t\
    \ base) {\n    if (time > 2147483647u || base > 2147483647u) {\n      throw std::out_of_range(\"\
    time/base\");\n    }\n    auto key = std::int64_t(rate_) * time - base;\n    if\
    \ (!mark_.emplace(name, key).second) {\n      throw std::invalid_argument(\"already\
    \ active\");\n    }\n    q_.emplace(key, std::move(name));\n  }\n  bool leave(const\
    \ std::string &name) {\n    auto it = mark_.find(name);\n    if (it == mark_.end())\
    \ {\n      return false;\n    }\n    q_.erase({it->second, it->first});\n    mark_.erase(it);\n\
    \    return true;\n  }\n  std::optional<std::string> serve() {\n    if (q_.empty())\
    \ {\n      return std::nullopt;\n    }\n    std::string who = q_.begin()->second;\n\
    \    leave(who);\n    return who;\n  }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ReleasedTitleReadingOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTitleReadingOrder.hpp.html\n\
    #line 7 \"daily/algorithm/ReleasedTitleReadingOrder.hpp\"\n#include <queue>\n\
    #line 11 \"daily/algorithm/ReleasedTitleReadingOrder.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ReleasedTitleBook {\n  std::uint32_t arrival;\n  std::string title;\n\
    \  std::uint32_t length;\n};\ninline std::vector<std::uint64_t>\nreleased_title_reading_order(std::span<const\
    \ ReleasedTitleBook> books) {\n  std::vector<std::size_t> idx(books.size());\n\
    \  std::iota(idx.begin(), idx.end(), std::size_t{0});\n  std::sort(idx.begin(),\
    \ idx.end(),\n            [&](auto i, auto j) { return books[i].arrival < books[j].arrival;\
    \ });\n  auto cmp = [&](auto i, auto j) {\n    return books[i].title != books[j].title\
    \ ? books[i].title > books[j].title : i > j;\n  };\n  std::priority_queue<std::size_t,\
    \ std::vector<std::size_t>, decltype(cmp)> q(cmp);\n  std::vector<std::uint64_t>\
    \ out(books.size());\n  std::uint64_t now = 0;\n  std::size_t i = 0;\n  while\
    \ (i < idx.size() || !q.empty()) {\n    if (q.empty()) {\n      now = std::max(now,\
    \ std::uint64_t(books[idx[i]].arrival));\n    }\n    while (i < idx.size() &&\
    \ books[idx[i]].arrival <= now) {\n      q.push(idx[i++]);\n    }\n    auto j\
    \ = q.top();\n    q.pop();\n    now += books[j].length;\n    out[j] = now;\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DistrictWastedVoteLedger.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistrictWastedVoteLedger.hpp.html\n\
    #line 7 \"daily/algorithm/DistrictWastedVoteLedger.hpp\"\n#include <tuple>\n#line\
    \ 10 \"daily/algorithm/DistrictWastedVoteLedger.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DistrictVoteLedger {\n  struct Row {\n    bool a_wins;\n    std::uint64_t\
    \ wasted_a, wasted_b;\n  };\n  std::vector<Row> district;\n  std::uint64_t gap_numerator\
    \ = 0, total = 0;\n};\ninline DistrictVoteLedger district_wasted_vote_ledger(\n\
    \    std::size_t n,\n    std::span<const std::tuple<std::size_t, std::uint32_t,\
    \ std::uint32_t>> precincts) {\n  using U = std::uint64_t;\n  std::vector<std::pair<U,\
    \ U>> v(n);\n  for (auto [d, a, b] : precincts) {\n    auto &z = v.at(d);\n  \
    \  z.first += a;\n    z.second += b;\n  }\n  DistrictVoteLedger out;\n  U wa =\
    \ 0, wb = 0;\n  for (auto [a, b] : v) {\n    if (a == b) {\n      throw std::invalid_argument(\"\
    tied district\");\n    }\n    auto total = a + b, win = total / 2 + 1;\n    bool\
    \ first = a > b;\n    auto x = first ? a - win : a, y = first ? b : b - win;\n\
    \    out.district.push_back({first, x, y});\n    out.total += total;\n    wa +=\
    \ x;\n    wb += y;\n  }\n  out.gap_numerator = wa >= wb ? wa - wb : wb - wa;\n\
    \  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DoublingDemandInventory.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingDemandInventory.hpp.html\n\
    #line 9 \"daily/algorithm/DoublingDemandInventory.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DoublingDemandResult {\n  std::optional<std::size_t> first_shortage;\n\
    \  std::uint32_t final_residue;\n};\ninline DoublingDemandResult doubling_demand_inventory(std::span<const\
    \ std::uint64_t> use,\n                                                      std::uint64_t\
    \ initial, std::uint32_t mod) {\n  if (!mod) {\n    throw std::invalid_argument(\"\
    positive modulus required\");\n  }\n  std::uint64_t h = 0;\n  for (auto d : use)\
    \ {\n    h = std::max(h, d);\n  }\n  auto x = std::min(h, initial);\n  std::uint64_t\
    \ r = initial % mod;\n  for (std::size_t i = 0; i < use.size(); ++i) {\n    auto\
    \ d = use[i];\n    if (x < d / 2 + (d & 1)) {\n      return {i, 0};\n    }\n \
    \   if (x >= d) {\n      x += std::min(h - x, x - d);\n    } else {\n      x -=\
    \ d - x;\n    }\n    r = (2 * r + mod - d % mod) % mod;\n  }\n  return {std::nullopt,\
    \ static_cast<std::uint32_t>(r)};\n}\n} // namespace eez::daily\n#line 12 \"tests/multiset_expansion_41.cpp\"\
    \n#include <array>\n#line 14 \"tests/multiset_expansion_41.cpp\"\n#include <cassert>\n\
    #include <cmath>\n#line 19 \"tests/multiset_expansion_41.cpp\"\n#include <functional>\n\
    #include <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n\
    #line 28 \"tests/multiset_expansion_41.cpp\"\n#include <random>\n#line 36 \"tests/multiset_expansion_41.cpp\"\
    \nusing namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing\
    \ W = uint32_t;\nstatic U checks;\nstatic void ck(bool x) {\n  ++checks;\n  assert(x);\n\
    }\nstatic mt19937 gen(412394);\nstatic unsigned R(unsigned k) { return gen() %\
    \ k; }\nint main() {\n  {\n\n    for (int t = 0; t < 600; ++t) {\n      unsigned\
    \ n = 1 + R(5);\n      vector<W> c(n), x(n), ord(n);\n      iota(ord.begin(),\
    \ ord.end(), 0);\n      for (auto &y : c) {\n        y = R(5);\n      }\n    \
    \  sort(ord.begin(), ord.end(),\n           [&](auto i, auto j) { return c[i]\
    \ != c[j] ? c[i] > c[j] : i < j; });\n      unsigned v = R(15);\n      optional<vector<W>>\
    \ best;\n      vector<int> key;\n      auto f = [&](auto &&self, unsigned i, unsigned\
    \ s) -> void {\n        if (i < n) {\n          for (x[i] = 0; x[i] <= c[i] &&\
    \ s + x[i] <= v; ++x[i]) {\n            self(self, i + 1, s + x[i]);\n       \
    \   }\n          return;\n        }\n        if (s != v) {\n          return;\n\
    \        }\n        vector<int> k;\n        for (auto y : x) {\n          k.push_back(abs(int(n\
    \ * y) - int(v)));\n        }\n        sort(k.rbegin(), k.rend());\n        for\
    \ (auto j : ord) {\n          k.push_back(-int(x[j]));\n        }\n        if\
    \ (!best || k < key) {\n          key = k;\n          best = x;\n        }\n \
    \     };\n      f(f, 0, 0);\n      ck(capped_fair_gift_contributions(c, v) ==\
    \ best);\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 170; ++t) {\n      unsigned\
    \ days = 1 + R(5), cut = R(4);\n      RollingFrequencyCutoff a(days, cut);\n \
    \     vector<vector<string>> h;\n      for (unsigned d = 0; d < 20; ++d) {\n \
    \       vector<string> w(R(20));\n        for (auto &x : w) {\n          x = string(1\
    \ + R(4), char('a' + R(4)));\n        }\n        a.add_day(w);\n        h.push_back(w);\n\
    \        map<string, long> cnt;\n        for (size_t j = h.size() > days ? h.size()\
    \ - days : 0; j < h.size(); ++j) {\n          for (auto &s : h[j]) {\n       \
    \     if (s.size() >= cut) {\n              ++cnt[s];\n            }\n       \
    \   }\n        }\n        vector<pair<string, int64_t>> v(cnt.begin(), cnt.end());\n\
    \        sort(v.begin(), v.end(), [](const auto &x, const auto &y) {\n       \
    \   return x.second != y.second ? x.second > y.second : x.first < y.first;\n \
    \       });\n        unsigned k = R(6);\n        if (!k) {\n          v.clear();\n\
    \        } else if (k < v.size()) {\n          auto stop = v[k - 1].second;\n\
    \          while (v.back().second < stop) {\n            v.pop_back();\n     \
    \     }\n        }\n        ck(a.top(k) == v);\n      }\n    }\n  }\n  {\n\n \
    \   for (unsigned t = 0; t < 600; ++t) {\n      map<string, RentalEventBilling::Tariff>\
    \ cars{{\"x\", {101, 3, 4}}, {\"y\", {95, 7, 2}}};\n      RentalEventBilling b(cars);\n\
    \      string name = \"p\";\n      vector<pair<char, W>> v(R(18));\n      for\
    \ (auto &[op, q] : v) {\n        op = \"pra\"[R(3)];\n        q = R(5);\n    \
    \    if (op == 'p') {\n          b.pickup(name, q % 2 ? \"x\" : \"y\");\n    \
    \    }\n        if (op == 'r') {\n          b.give_back(name, q);\n        }\n\
    \        if (op == 'a') {\n          b.damage(name, q);\n        }\n      }\n\
    \      map<string, optional<U>> ex;\n      if (!v.empty()) {\n        size_t i\
    \ = 0;\n        U z = 0;\n        bool ok = true;\n        while (i < v.size()\
    \ && ok) {\n          if (v[i].first != 'p') {\n            ok = false;\n    \
    \        break;\n          }\n          auto c = cars.at(v[i++].second % 2 ? \"\
    x\" : \"y\");\n          z += c.pickup;\n          while (i < v.size() && v[i].first\
    \ == 'a') {\n            auto price = c.price * v[i++].second;\n            z\
    \ += price / 100 + (price % 100 != 0);\n          }\n          if (i == v.size()\
    \ || v[i].first != 'r') {\n            ok = false;\n          } else {\n     \
    \       z += c.per_km * v[i++].second;\n          }\n        }\n        ex[name]\
    \ = ok ? optional{z} : nullopt;\n      }\n      ck(b.charges() == ex);\n    }\n\
    \  }\n  {\n\n    for (unsigned t = 0; t < 500; ++t) {\n      unsigned n = R(8),\
    \ k = R(n + 2);\n      vector<W> v(n);\n      for (auto &x : v) {\n        x =\
    \ 2 * R(3) + 1;\n      }\n      U best = 0;\n      for (unsigned m = 0; m < (1u\
    \ << n); ++m) {\n        if (unsigned(popcount(m)) <= k) {\n          U s = 0;\n\
    \          for (unsigned j = 0; j < n; ++j) {\n            s += (m >> j & 1) ?\
    \ v[j] : v[j] / 2;\n          }\n          best = max(best, s);\n        }\n \
    \     }\n      auto [z, w] = losing_district_vote_ceiling(v, k);\n      unsigned\
    \ win = 0;\n      for (unsigned j = 0; j < n; ++j) {\n        ck(w[j] <= v[j]);\n\
    \        win += w[j] > v[j] / 2;\n      }\n      ck(win <= k && z == best && accumulate(w.begin(),\
    \ w.end(), U{}) == z);\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 220; ++t)\
    \ {\n      unsigned n = R(8);\n      vector<U> v(n);\n      for (auto &x : v)\
    \ {\n        x = R(256);\n      }\n      vector<unsigned> w(n);\n      iota(w.begin(),\
    \ w.end(), 0);\n      auto score = [&](const auto &o) {\n        int s = 0;\n\
    \        for (unsigned i = 1; i < n; ++i) {\n          s += popcount(v[o[i]] &\
    \ v[o[i - 1]]);\n        }\n        return s;\n      };\n      int best = 999;\n\
    \      do {\n        best = min(best, score(w));\n      } while (next_permutation(w.begin(),\
    \ w.end()));\n      auto [z, q] = common_performer_change_order(v);\n      ck(q.size()\
    \ == n && z == best && score(q) == z);\n      sort(q.begin(), q.end());\n    \
    \  ck(q == w);\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 350; ++t) {\n\
    \      map<string, vector<string>> s;\n      for (unsigned n = R(10); n--;) {\n\
    \        auto &v = s[to_string(n)];\n        for (unsigned m = R(20); m--;) {\n\
    \          v.push_back(to_string(R(22)));\n        }\n      }\n      auto z =\
    \ exclusive_project_signups(s);\n      ck(z.size() == s.size());\n      for (size_t\
    \ i = 0; i < z.size(); ++i) {\n        auto &[g, count] = z[i];\n        size_t\
    \ expected = 0;\n        for (unsigned j = 0; j < 22; ++j) {\n          auto w\
    \ = to_string(j);\n          int n = 0;\n          for (auto &[h, v] : s) {\n\
    \            n += find(v.begin(), v.end(), w) != v.end();\n          }\n     \
    \     auto &v = s[g];\n          expected += n == 1 && find(v.begin(), v.end(),\
    \ w) != v.end();\n        }\n        ck(count == expected);\n        if (i) {\n\
    \          ck(z[i - 1].second > count || (z[i - 1].second == count && z[i - 1].first\
    \ < g));\n        }\n      }\n    }\n  }\n  {\n\n    for (unsigned t = 0; t <\
    \ 250; ++t) {\n      unsigned k = R(10);\n      CommonAgingServiceQueue q(k);\n\
    \      map<string, pair<unsigned, unsigned>> a;\n      for (unsigned time = 0;\
    \ time < 60; ++time) {\n        unsigned op = R(3);\n        if (!op) {\n    \
    \      auto nm = to_string(time);\n          auto p = R(20);\n          a[nm]\
    \ = {time, p};\n          q.arrive(time, nm, p);\n        } else if (op == 1)\
    \ {\n          auto nm = to_string(R(time + 1));\n          ck(q.leave(nm) ==\
    \ bool(a.erase(nm)));\n        } else {\n          optional<string> best;\n  \
    \        unsigned sc = 0;\n          for (auto &[nm, v] : a) {\n            auto\
    \ z = v.second + k * (time - v.first);\n            if (!best || z > sc) {\n \
    \             best = nm;\n              sc = z;\n            }\n          }\n\
    \          ck(q.serve() == best);\n          if (best) {\n            a.erase(*best);\n\
    \          }\n        }\n      }\n    }\n  }\n  {\n\n    for (unsigned t = 0;\
    \ t < 500; ++t) {\n      unsigned n = R(16);\n      vector<ReleasedTitleBook>\
    \ b;\n      for (unsigned i = 0; i < n; ++i) {\n        b.push_back({R(20), to_string(R(6)),\
    \ R(5)});\n      }\n      vector<U> w(n);\n      vector<bool> done(n);\n     \
    \ U now = 0;\n      for (unsigned k = 0; k < n;) {\n        unsigned best = n;\n\
    \        for (unsigned j = 0; j < n; ++j) {\n          if (!done[j] && b[j].arrival\
    \ <= now && (best == n || b[j].title < b[best].title)) {\n            best = j;\n\
    \          }\n        }\n        if (best == n) {\n          ++now;\n        }\
    \ else {\n          done[best] = true;\n          now += b[best].length;\n   \
    \       w[best] = now;\n          ++k;\n        }\n      }\n      ck(w == released_title_reading_order(b));\n\
    \    }\n  }\n  {\n\n    for (unsigned a = 0; a <= 16; ++a) {\n      for (unsigned\
    \ b = 0; b <= 16; ++b) {\n        if (a != b) {\n          vector<tuple<size_t,\
    \ W, W>> p{{0, a / 2, b / 2}, {0, a - a / 2, b - b / 2}};\n          auto z =\
    \ district_wasted_vote_ledger(1, p);\n          unsigned need = 0;\n         \
    \ while (need <= a + b - need) {\n            ++need;\n          }\n         \
    \ auto x = a - (a > b ? need : 0), y = b - (b > a ? need : 0);\n          ck(z.district[0].a_wins\
    \ == (a > b) && z.district[0].wasted_a == x &&\n             z.district[0].wasted_b\
    \ == y && z.total == a + b &&\n             z.gap_numerator == max(x, y) - min(x,\
    \ y));\n        }\n      }\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 2000;\
    \ ++t) {\n      U x = R(12), first = x;\n      unsigned m = 1 + R(11);\n     \
    \ vector<U> v(R(18));\n      for (auto &y : v) {\n        y = R(24);\n      }\n\
    \      optional<size_t> bad;\n      for (size_t j = 0; j < v.size(); ++j) {\n\
    \        x *= 2;\n        if (v[j] > x) {\n          bad = j;\n          break;\n\
    \        }\n        x -= v[j];\n      }\n      auto z = doubling_demand_inventory(v,\
    \ first, m);\n      ck(z.first_shortage == bad && (bad || z.final_residue == x\
    \ % m));\n    }\n    const U hi = numeric_limits<U>::max();\n    vector<U> v{hi,\
    \ hi};\n    auto z = doubling_demand_inventory(v, hi, 97);\n    ck(!z.first_shortage\
    \ && z.final_residue == hi % 97);\n  }\n  cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/CappedFairGiftContributions.hpp\"\n#include \"\
    daily/algorithm/RollingFrequencyCutoff.hpp\"\n#include \"daily/algorithm/RentalEventBilling.hpp\"\
    \n#include \"daily/algorithm/LosingDistrictVoteCeiling.hpp\"\n#include \"daily/algorithm/CommonPerformerChangeOrder.hpp\"\
    \n#include \"daily/algorithm/ExclusiveProjectSignups.hpp\"\n#include \"daily/algorithm/CommonAgingServiceQueue.hpp\"\
    \n#include \"daily/algorithm/ReleasedTitleReadingOrder.hpp\"\n#include \"daily/algorithm/DistrictWastedVoteLedger.hpp\"\
    \n#include \"daily/algorithm/DoublingDemandInventory.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <functional>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <random>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nstatic U checks;\n\
    static void ck(bool x) {\n  ++checks;\n  assert(x);\n}\nstatic mt19937 gen(412394);\n\
    static unsigned R(unsigned k) { return gen() % k; }\nint main() {\n  {\n\n   \
    \ for (int t = 0; t < 600; ++t) {\n      unsigned n = 1 + R(5);\n      vector<W>\
    \ c(n), x(n), ord(n);\n      iota(ord.begin(), ord.end(), 0);\n      for (auto\
    \ &y : c) {\n        y = R(5);\n      }\n      sort(ord.begin(), ord.end(),\n\
    \           [&](auto i, auto j) { return c[i] != c[j] ? c[i] > c[j] : i < j; });\n\
    \      unsigned v = R(15);\n      optional<vector<W>> best;\n      vector<int>\
    \ key;\n      auto f = [&](auto &&self, unsigned i, unsigned s) -> void {\n  \
    \      if (i < n) {\n          for (x[i] = 0; x[i] <= c[i] && s + x[i] <= v; ++x[i])\
    \ {\n            self(self, i + 1, s + x[i]);\n          }\n          return;\n\
    \        }\n        if (s != v) {\n          return;\n        }\n        vector<int>\
    \ k;\n        for (auto y : x) {\n          k.push_back(abs(int(n * y) - int(v)));\n\
    \        }\n        sort(k.rbegin(), k.rend());\n        for (auto j : ord) {\n\
    \          k.push_back(-int(x[j]));\n        }\n        if (!best || k < key)\
    \ {\n          key = k;\n          best = x;\n        }\n      };\n      f(f,\
    \ 0, 0);\n      ck(capped_fair_gift_contributions(c, v) == best);\n    }\n  }\n\
    \  {\n\n    for (unsigned t = 0; t < 170; ++t) {\n      unsigned days = 1 + R(5),\
    \ cut = R(4);\n      RollingFrequencyCutoff a(days, cut);\n      vector<vector<string>>\
    \ h;\n      for (unsigned d = 0; d < 20; ++d) {\n        vector<string> w(R(20));\n\
    \        for (auto &x : w) {\n          x = string(1 + R(4), char('a' + R(4)));\n\
    \        }\n        a.add_day(w);\n        h.push_back(w);\n        map<string,\
    \ long> cnt;\n        for (size_t j = h.size() > days ? h.size() - days : 0; j\
    \ < h.size(); ++j) {\n          for (auto &s : h[j]) {\n            if (s.size()\
    \ >= cut) {\n              ++cnt[s];\n            }\n          }\n        }\n\
    \        vector<pair<string, int64_t>> v(cnt.begin(), cnt.end());\n        sort(v.begin(),\
    \ v.end(), [](const auto &x, const auto &y) {\n          return x.second != y.second\
    \ ? x.second > y.second : x.first < y.first;\n        });\n        unsigned k\
    \ = R(6);\n        if (!k) {\n          v.clear();\n        } else if (k < v.size())\
    \ {\n          auto stop = v[k - 1].second;\n          while (v.back().second\
    \ < stop) {\n            v.pop_back();\n          }\n        }\n        ck(a.top(k)\
    \ == v);\n      }\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 600; ++t) {\n\
    \      map<string, RentalEventBilling::Tariff> cars{{\"x\", {101, 3, 4}}, {\"\
    y\", {95, 7, 2}}};\n      RentalEventBilling b(cars);\n      string name = \"\
    p\";\n      vector<pair<char, W>> v(R(18));\n      for (auto &[op, q] : v) {\n\
    \        op = \"pra\"[R(3)];\n        q = R(5);\n        if (op == 'p') {\n  \
    \        b.pickup(name, q % 2 ? \"x\" : \"y\");\n        }\n        if (op ==\
    \ 'r') {\n          b.give_back(name, q);\n        }\n        if (op == 'a') {\n\
    \          b.damage(name, q);\n        }\n      }\n      map<string, optional<U>>\
    \ ex;\n      if (!v.empty()) {\n        size_t i = 0;\n        U z = 0;\n    \
    \    bool ok = true;\n        while (i < v.size() && ok) {\n          if (v[i].first\
    \ != 'p') {\n            ok = false;\n            break;\n          }\n      \
    \    auto c = cars.at(v[i++].second % 2 ? \"x\" : \"y\");\n          z += c.pickup;\n\
    \          while (i < v.size() && v[i].first == 'a') {\n            auto price\
    \ = c.price * v[i++].second;\n            z += price / 100 + (price % 100 != 0);\n\
    \          }\n          if (i == v.size() || v[i].first != 'r') {\n          \
    \  ok = false;\n          } else {\n            z += c.per_km * v[i++].second;\n\
    \          }\n        }\n        ex[name] = ok ? optional{z} : nullopt;\n    \
    \  }\n      ck(b.charges() == ex);\n    }\n  }\n  {\n\n    for (unsigned t = 0;\
    \ t < 500; ++t) {\n      unsigned n = R(8), k = R(n + 2);\n      vector<W> v(n);\n\
    \      for (auto &x : v) {\n        x = 2 * R(3) + 1;\n      }\n      U best =\
    \ 0;\n      for (unsigned m = 0; m < (1u << n); ++m) {\n        if (unsigned(popcount(m))\
    \ <= k) {\n          U s = 0;\n          for (unsigned j = 0; j < n; ++j) {\n\
    \            s += (m >> j & 1) ? v[j] : v[j] / 2;\n          }\n          best\
    \ = max(best, s);\n        }\n      }\n      auto [z, w] = losing_district_vote_ceiling(v,\
    \ k);\n      unsigned win = 0;\n      for (unsigned j = 0; j < n; ++j) {\n   \
    \     ck(w[j] <= v[j]);\n        win += w[j] > v[j] / 2;\n      }\n      ck(win\
    \ <= k && z == best && accumulate(w.begin(), w.end(), U{}) == z);\n    }\n  }\n\
    \  {\n\n    for (unsigned t = 0; t < 220; ++t) {\n      unsigned n = R(8);\n \
    \     vector<U> v(n);\n      for (auto &x : v) {\n        x = R(256);\n      }\n\
    \      vector<unsigned> w(n);\n      iota(w.begin(), w.end(), 0);\n      auto\
    \ score = [&](const auto &o) {\n        int s = 0;\n        for (unsigned i =\
    \ 1; i < n; ++i) {\n          s += popcount(v[o[i]] & v[o[i - 1]]);\n        }\n\
    \        return s;\n      };\n      int best = 999;\n      do {\n        best\
    \ = min(best, score(w));\n      } while (next_permutation(w.begin(), w.end()));\n\
    \      auto [z, q] = common_performer_change_order(v);\n      ck(q.size() == n\
    \ && z == best && score(q) == z);\n      sort(q.begin(), q.end());\n      ck(q\
    \ == w);\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 350; ++t) {\n      map<string,\
    \ vector<string>> s;\n      for (unsigned n = R(10); n--;) {\n        auto &v\
    \ = s[to_string(n)];\n        for (unsigned m = R(20); m--;) {\n          v.push_back(to_string(R(22)));\n\
    \        }\n      }\n      auto z = exclusive_project_signups(s);\n      ck(z.size()\
    \ == s.size());\n      for (size_t i = 0; i < z.size(); ++i) {\n        auto &[g,\
    \ count] = z[i];\n        size_t expected = 0;\n        for (unsigned j = 0; j\
    \ < 22; ++j) {\n          auto w = to_string(j);\n          int n = 0;\n     \
    \     for (auto &[h, v] : s) {\n            n += find(v.begin(), v.end(), w) !=\
    \ v.end();\n          }\n          auto &v = s[g];\n          expected += n ==\
    \ 1 && find(v.begin(), v.end(), w) != v.end();\n        }\n        ck(count ==\
    \ expected);\n        if (i) {\n          ck(z[i - 1].second > count || (z[i -\
    \ 1].second == count && z[i - 1].first < g));\n        }\n      }\n    }\n  }\n\
    \  {\n\n    for (unsigned t = 0; t < 250; ++t) {\n      unsigned k = R(10);\n\
    \      CommonAgingServiceQueue q(k);\n      map<string, pair<unsigned, unsigned>>\
    \ a;\n      for (unsigned time = 0; time < 60; ++time) {\n        unsigned op\
    \ = R(3);\n        if (!op) {\n          auto nm = to_string(time);\n        \
    \  auto p = R(20);\n          a[nm] = {time, p};\n          q.arrive(time, nm,\
    \ p);\n        } else if (op == 1) {\n          auto nm = to_string(R(time + 1));\n\
    \          ck(q.leave(nm) == bool(a.erase(nm)));\n        } else {\n         \
    \ optional<string> best;\n          unsigned sc = 0;\n          for (auto &[nm,\
    \ v] : a) {\n            auto z = v.second + k * (time - v.first);\n         \
    \   if (!best || z > sc) {\n              best = nm;\n              sc = z;\n\
    \            }\n          }\n          ck(q.serve() == best);\n          if (best)\
    \ {\n            a.erase(*best);\n          }\n        }\n      }\n    }\n  }\n\
    \  {\n\n    for (unsigned t = 0; t < 500; ++t) {\n      unsigned n = R(16);\n\
    \      vector<ReleasedTitleBook> b;\n      for (unsigned i = 0; i < n; ++i) {\n\
    \        b.push_back({R(20), to_string(R(6)), R(5)});\n      }\n      vector<U>\
    \ w(n);\n      vector<bool> done(n);\n      U now = 0;\n      for (unsigned k\
    \ = 0; k < n;) {\n        unsigned best = n;\n        for (unsigned j = 0; j <\
    \ n; ++j) {\n          if (!done[j] && b[j].arrival <= now && (best == n || b[j].title\
    \ < b[best].title)) {\n            best = j;\n          }\n        }\n       \
    \ if (best == n) {\n          ++now;\n        } else {\n          done[best] =\
    \ true;\n          now += b[best].length;\n          w[best] = now;\n        \
    \  ++k;\n        }\n      }\n      ck(w == released_title_reading_order(b));\n\
    \    }\n  }\n  {\n\n    for (unsigned a = 0; a <= 16; ++a) {\n      for (unsigned\
    \ b = 0; b <= 16; ++b) {\n        if (a != b) {\n          vector<tuple<size_t,\
    \ W, W>> p{{0, a / 2, b / 2}, {0, a - a / 2, b - b / 2}};\n          auto z =\
    \ district_wasted_vote_ledger(1, p);\n          unsigned need = 0;\n         \
    \ while (need <= a + b - need) {\n            ++need;\n          }\n         \
    \ auto x = a - (a > b ? need : 0), y = b - (b > a ? need : 0);\n          ck(z.district[0].a_wins\
    \ == (a > b) && z.district[0].wasted_a == x &&\n             z.district[0].wasted_b\
    \ == y && z.total == a + b &&\n             z.gap_numerator == max(x, y) - min(x,\
    \ y));\n        }\n      }\n    }\n  }\n  {\n\n    for (unsigned t = 0; t < 2000;\
    \ ++t) {\n      U x = R(12), first = x;\n      unsigned m = 1 + R(11);\n     \
    \ vector<U> v(R(18));\n      for (auto &y : v) {\n        y = R(24);\n      }\n\
    \      optional<size_t> bad;\n      for (size_t j = 0; j < v.size(); ++j) {\n\
    \        x *= 2;\n        if (v[j] > x) {\n          bad = j;\n          break;\n\
    \        }\n        x -= v[j];\n      }\n      auto z = doubling_demand_inventory(v,\
    \ first, m);\n      ck(z.first_shortage == bad && (bad || z.final_residue == x\
    \ % m));\n    }\n    const U hi = numeric_limits<U>::max();\n    vector<U> v{hi,\
    \ hi};\n    auto z = doubling_demand_inventory(v, hi, 97);\n    ck(!z.first_shortage\
    \ && z.final_residue == hi % 97);\n  }\n  cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CappedFairGiftContributions.hpp
  - daily/algorithm/RollingFrequencyCutoff.hpp
  - daily/algorithm/RentalEventBilling.hpp
  - daily/algorithm/LosingDistrictVoteCeiling.hpp
  - daily/algorithm/CommonPerformerChangeOrder.hpp
  - daily/algorithm/ExclusiveProjectSignups.hpp
  - daily/algorithm/CommonAgingServiceQueue.hpp
  - daily/algorithm/ReleasedTitleReadingOrder.hpp
  - daily/algorithm/DistrictWastedVoteLedger.hpp
  - daily/algorithm/DoublingDemandInventory.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_41.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_41.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_41.cpp
- /library/tests/multiset_expansion_41.cpp.html
title: tests/multiset_expansion_41.cpp
---
