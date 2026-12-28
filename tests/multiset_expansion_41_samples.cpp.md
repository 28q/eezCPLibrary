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
    \ static_cast<std::uint32_t>(r)};\n}\n} // namespace eez::daily\n#line 12 \"tests/multiset_expansion_41_samples.cpp\"\
    \n#include <array>\n#line 14 \"tests/multiset_expansion_41_samples.cpp\"\n#include\
    \ <cassert>\n#include <cmath>\n#line 19 \"tests/multiset_expansion_41_samples.cpp\"\
    \n#include <functional>\n#include <iomanip>\n#include <iostream>\n#include <limits>\n\
    #include <list>\n#line 28 \"tests/multiset_expansion_41_samples.cpp\"\n#include\
    \ <random>\n#line 36 \"tests/multiset_expansion_41_samples.cpp\"\nusing namespace\
    \ std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\n\
    int main(int argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  string\
    \ id = argv[1];\n  cout << setprecision(16);\n  if (id == \"ka_fairdivision\"\
    ) {\n    unsigned T;\n    cin >> T;\n    while (T--) {\n      unsigned p, n;\n\
    \      cin >> p >> n;\n      vector<W> c(n);\n      for (auto &x : c) {\n    \
    \    cin >> x;\n      }\n      auto z = capped_fair_gift_contributions(c, p);\n\
    \      if (!z) {\n        cout << \"IMPOSSIBLE\";\n      } else {\n        for\
    \ (auto x : *z) {\n          cout << x << \" \";\n        }\n      }\n      cout\
    \ << \"\\n\";\n    }\n    return 0;\n  }\n  if (id == \"ka_trendingtopic\") {\n\
    \    RollingFrequencyCutoff a(7, 4);\n    string s;\n    while (cin >> s) {\n\
    \      if (s == \"<text>\") {\n        vector<string> w;\n        while (cin >>\
    \ s && s != \"</text>\") {\n          w.push_back(s);\n        }\n        a.add_day(w);\n\
    \      } else {\n        unsigned n;\n        cin >> n >> s;\n        cout <<\
    \ \"<top \" << n << \">\\n\";\n        for (auto &[w, k] : a.top(n)) {\n     \
    \     cout << w << \" \" << k << \"\\n\";\n        }\n        cout << \"</top>\\\
    n\";\n      }\n    }\n    return 0;\n  }\n  if (id == \"ka_administrativeproblems\"\
    ) {\n    unsigned T;\n    cin >> T;\n    while (T--) {\n      unsigned n, m;\n\
    \      cin >> n >> m;\n      map<string, RentalEventBilling::Tariff> cars;\n \
    \     while (n--) {\n        string z;\n        RentalEventBilling::Tariff p;\n\
    \        cin >> z >> p.price >> p.pickup >> p.per_km;\n        cars[z] = p;\n\
    \      }\n      RentalEventBilling b(cars);\n      while (m--) {\n        unsigned\
    \ time;\n        string name;\n        char op;\n        cin >> time >> name >>\
    \ op;\n        if (op == 'p') {\n          string model;\n          cin >> model;\n\
    \          b.pickup(name, model);\n        } else {\n          W q;\n        \
    \  cin >> q;\n          if (op == 'a') {\n            b.damage(name, q);\n   \
    \       } else {\n            b.give_back(name, q);\n          }\n        }\n\
    \      }\n      for (auto &[n, z] : b.charges()) {\n        cout << n << \" \"\
    ;\n        if (z) {\n          cout << *z;\n        } else {\n          cout <<\
    \ \"INCONSISTENT\";\n        }\n        cout << \"\\n\";\n      }\n    }\n   \
    \ return 0;\n  }\n  if (id == \"ka_electionparadox\") {\n    unsigned n;\n   \
    \ cin >> n;\n    vector<W> v(n);\n    for (auto &x : v) {\n      cin >> x;\n \
    \   }\n    cout << losing_district_vote_ceiling(v, n / 2).first;\n    return 0;\n\
    \  }\n  if (id == \"ka_dancerecital\") {\n    unsigned n;\n    cin >> n;\n   \
    \ vector<U> v(n);\n    for (auto &x : v) {\n      string s;\n      cin >> s;\n\
    \      for (char c : s) {\n        x |= U{1} << (c - 'A');\n      }\n    }\n \
    \   cout << common_performer_change_order(v).first;\n    return 0;\n  }\n  if\
    \ (id == \"ka_opensource\") {\n    string z, g;\n    map<string, vector<string>>\
    \ s;\n    while (getline(cin, z) && z != \"0\") {\n      if (z == \"1\") {\n \
    \       for (auto &[name, n] : exclusive_project_signups(s)) {\n          cout\
    \ << name << \" \" << n << \"\\n\";\n        }\n        s.clear();\n      } else\
    \ if (!z.empty() && z[0] >= 'A' && z[0] <= 'Z') {\n        g = z;\n        s[g];\n\
    \      } else {\n        s[g].push_back(z);\n      }\n    }\n    return 0;\n \
    \ }\n  if (id == \"ka_clinic\") {\n    unsigned n, k;\n    cin >> n >> k;\n  \
    \  CommonAgingServiceQueue q(k);\n    while (n--) {\n      unsigned op, t;\n \
    \     cin >> op >> t;\n      if (op == 2) {\n        cout << q.serve().value_or(\"\
    doctor takes a break\") << \"\\n\";\n      } else {\n        string s;\n     \
    \   cin >> s;\n        if (op == 1) {\n          unsigned v;\n          cin >>\
    \ v;\n          q.arrive(t, s, v);\n        } else {\n          q.leave(s);\n\
    \        }\n      }\n    }\n    return 0;\n  }\n  if (id == \"ka_janeeyre\") {\n\
    \    unsigned n, m, k;\n    cin >> n >> m >> k;\n    vector<ReleasedTitleBook>\
    \ b{{0, \"Jane Eyre\", k}};\n    for (unsigned j = 0; j < n + m; ++j) {\n    \
    \  ReleasedTitleBook z{};\n      if (j >= n) {\n        cin >> z.arrival;\n  \
    \    }\n      cin >> quoted(z.title) >> z.length;\n      b.push_back(z);\n   \
    \ }\n    cout << released_title_reading_order(b)[0];\n    return 0;\n  }\n  if\
    \ (id == \"ka_gerrymandering\") {\n    unsigned n, d;\n    cin >> n >> d;\n  \
    \  vector<tuple<size_t, W, W>> v(n);\n    for (auto &[i, a, b] : v) {\n      cin\
    \ >> i >> a >> b;\n      --i;\n    }\n    auto z = district_wasted_vote_ledger(d,\
    \ v);\n    for (auto r : z.district) {\n      cout << (r.a_wins ? 'A' : 'B') <<\
    \ \" \" << r.wasted_a << \" \" << r.wasted_b << \"\\n\";\n    }\n    cout << fixed\
    \ << setprecision(10) << double(z.gap_numerator) / z.total;\n    return 0;\n \
    \ }\n  if (id == \"ka_disastrousdoubling\") {\n    unsigned n;\n    cin >> n;\n\
    \    vector<U> v(n);\n    for (auto &x : v) {\n      cin >> x;\n    }\n    auto\
    \ z = doubling_demand_inventory(v, 1, 1000000007);\n    if (z.first_shortage)\
    \ {\n      cout << \"error\";\n    } else {\n      cout << z.final_residue;\n\
    \    }\n    return 0;\n  }\n  return 2;\n}\n"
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
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  string id =\
    \ argv[1];\n  cout << setprecision(16);\n  if (id == \"ka_fairdivision\") {\n\
    \    unsigned T;\n    cin >> T;\n    while (T--) {\n      unsigned p, n;\n   \
    \   cin >> p >> n;\n      vector<W> c(n);\n      for (auto &x : c) {\n       \
    \ cin >> x;\n      }\n      auto z = capped_fair_gift_contributions(c, p);\n \
    \     if (!z) {\n        cout << \"IMPOSSIBLE\";\n      } else {\n        for\
    \ (auto x : *z) {\n          cout << x << \" \";\n        }\n      }\n      cout\
    \ << \"\\n\";\n    }\n    return 0;\n  }\n  if (id == \"ka_trendingtopic\") {\n\
    \    RollingFrequencyCutoff a(7, 4);\n    string s;\n    while (cin >> s) {\n\
    \      if (s == \"<text>\") {\n        vector<string> w;\n        while (cin >>\
    \ s && s != \"</text>\") {\n          w.push_back(s);\n        }\n        a.add_day(w);\n\
    \      } else {\n        unsigned n;\n        cin >> n >> s;\n        cout <<\
    \ \"<top \" << n << \">\\n\";\n        for (auto &[w, k] : a.top(n)) {\n     \
    \     cout << w << \" \" << k << \"\\n\";\n        }\n        cout << \"</top>\\\
    n\";\n      }\n    }\n    return 0;\n  }\n  if (id == \"ka_administrativeproblems\"\
    ) {\n    unsigned T;\n    cin >> T;\n    while (T--) {\n      unsigned n, m;\n\
    \      cin >> n >> m;\n      map<string, RentalEventBilling::Tariff> cars;\n \
    \     while (n--) {\n        string z;\n        RentalEventBilling::Tariff p;\n\
    \        cin >> z >> p.price >> p.pickup >> p.per_km;\n        cars[z] = p;\n\
    \      }\n      RentalEventBilling b(cars);\n      while (m--) {\n        unsigned\
    \ time;\n        string name;\n        char op;\n        cin >> time >> name >>\
    \ op;\n        if (op == 'p') {\n          string model;\n          cin >> model;\n\
    \          b.pickup(name, model);\n        } else {\n          W q;\n        \
    \  cin >> q;\n          if (op == 'a') {\n            b.damage(name, q);\n   \
    \       } else {\n            b.give_back(name, q);\n          }\n        }\n\
    \      }\n      for (auto &[n, z] : b.charges()) {\n        cout << n << \" \"\
    ;\n        if (z) {\n          cout << *z;\n        } else {\n          cout <<\
    \ \"INCONSISTENT\";\n        }\n        cout << \"\\n\";\n      }\n    }\n   \
    \ return 0;\n  }\n  if (id == \"ka_electionparadox\") {\n    unsigned n;\n   \
    \ cin >> n;\n    vector<W> v(n);\n    for (auto &x : v) {\n      cin >> x;\n \
    \   }\n    cout << losing_district_vote_ceiling(v, n / 2).first;\n    return 0;\n\
    \  }\n  if (id == \"ka_dancerecital\") {\n    unsigned n;\n    cin >> n;\n   \
    \ vector<U> v(n);\n    for (auto &x : v) {\n      string s;\n      cin >> s;\n\
    \      for (char c : s) {\n        x |= U{1} << (c - 'A');\n      }\n    }\n \
    \   cout << common_performer_change_order(v).first;\n    return 0;\n  }\n  if\
    \ (id == \"ka_opensource\") {\n    string z, g;\n    map<string, vector<string>>\
    \ s;\n    while (getline(cin, z) && z != \"0\") {\n      if (z == \"1\") {\n \
    \       for (auto &[name, n] : exclusive_project_signups(s)) {\n          cout\
    \ << name << \" \" << n << \"\\n\";\n        }\n        s.clear();\n      } else\
    \ if (!z.empty() && z[0] >= 'A' && z[0] <= 'Z') {\n        g = z;\n        s[g];\n\
    \      } else {\n        s[g].push_back(z);\n      }\n    }\n    return 0;\n \
    \ }\n  if (id == \"ka_clinic\") {\n    unsigned n, k;\n    cin >> n >> k;\n  \
    \  CommonAgingServiceQueue q(k);\n    while (n--) {\n      unsigned op, t;\n \
    \     cin >> op >> t;\n      if (op == 2) {\n        cout << q.serve().value_or(\"\
    doctor takes a break\") << \"\\n\";\n      } else {\n        string s;\n     \
    \   cin >> s;\n        if (op == 1) {\n          unsigned v;\n          cin >>\
    \ v;\n          q.arrive(t, s, v);\n        } else {\n          q.leave(s);\n\
    \        }\n      }\n    }\n    return 0;\n  }\n  if (id == \"ka_janeeyre\") {\n\
    \    unsigned n, m, k;\n    cin >> n >> m >> k;\n    vector<ReleasedTitleBook>\
    \ b{{0, \"Jane Eyre\", k}};\n    for (unsigned j = 0; j < n + m; ++j) {\n    \
    \  ReleasedTitleBook z{};\n      if (j >= n) {\n        cin >> z.arrival;\n  \
    \    }\n      cin >> quoted(z.title) >> z.length;\n      b.push_back(z);\n   \
    \ }\n    cout << released_title_reading_order(b)[0];\n    return 0;\n  }\n  if\
    \ (id == \"ka_gerrymandering\") {\n    unsigned n, d;\n    cin >> n >> d;\n  \
    \  vector<tuple<size_t, W, W>> v(n);\n    for (auto &[i, a, b] : v) {\n      cin\
    \ >> i >> a >> b;\n      --i;\n    }\n    auto z = district_wasted_vote_ledger(d,\
    \ v);\n    for (auto r : z.district) {\n      cout << (r.a_wins ? 'A' : 'B') <<\
    \ \" \" << r.wasted_a << \" \" << r.wasted_b << \"\\n\";\n    }\n    cout << fixed\
    \ << setprecision(10) << double(z.gap_numerator) / z.total;\n    return 0;\n \
    \ }\n  if (id == \"ka_disastrousdoubling\") {\n    unsigned n;\n    cin >> n;\n\
    \    vector<U> v(n);\n    for (auto &x : v) {\n      cin >> x;\n    }\n    auto\
    \ z = doubling_demand_inventory(v, 1, 1000000007);\n    if (z.first_shortage)\
    \ {\n      cout << \"error\";\n    } else {\n      cout << z.final_residue;\n\
    \    }\n    return 0;\n  }\n  return 2;\n}\n"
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
  path: tests/multiset_expansion_41_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_41_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_41_samples.cpp
- /library/tests/multiset_expansion_41_samples.cpp.html
title: tests/multiset_expansion_41_samples.cpp
---
