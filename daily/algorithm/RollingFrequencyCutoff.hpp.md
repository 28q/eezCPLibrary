---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RollingFrequencyCutoff.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingFrequencyCutoff.hpp
  bundledCode: "#line 2 \"daily/algorithm/RollingFrequencyCutoff.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingFrequencyCutoff.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <map>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RollingFrequencyCutoff {\n\
    \  using Count = std::int64_t;\n  using Day = std::map<std::string, Count>;\n\
    \  std::size_t days_, min_;\n  std::deque<Day> history_;\n  Day total_;\n  std::set<std::pair<Count,\
    \ std::string>> rank_;\n  void change(const std::string &w, Count delta) {\n \
    \   auto &old = total_[w];\n    if (old) {\n      rank_.erase({-old, w});\n  \
    \  }\n    old += delta;\n    if (old) {\n      rank_.insert({-old, w});\n    }\
    \ else {\n      total_.erase(w);\n    }\n  }\n\npublic:\n  explicit RollingFrequencyCutoff(std::size_t\
    \ days, std::size_t min_length = 0)\n      : days_(days), min_(min_length) {\n\
    \    if (!days) {\n      throw std::invalid_argument(\"zero days\");\n    }\n\
    \  }\n  void add_day(std::span<const std::string> words) {\n    if (history_.size()\
    \ == days_) {\n      for (const auto &[w, c] : history_.front()) {\n        change(w,\
    \ -c);\n      }\n      history_.pop_front();\n    }\n    auto &d = history_.emplace_back();\n\
    \    for (const auto &w : words) {\n      if (w.size() >= min_) {\n        ++d[w];\n\
    \      }\n    }\n    for (const auto &[w, c] : d) {\n      change(w, c);\n   \
    \ }\n  }\n  std::vector<std::pair<std::string, std::int64_t>> top(std::size_t\
    \ k) const {\n    std::vector<std::pair<std::string, Count>> r;\n    for (const\
    \ auto &[m, w] : rank_) {\n      if (!k || (r.size() >= k && r.back().second !=\
    \ -m)) {\n        break;\n      }\n      r.emplace_back(w, -m);\n    }\n    return\
    \ r;\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingFrequencyCutoff.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RollingFrequencyCutoff.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <map>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RollingFrequencyCutoff {\n\
    \  using Count = std::int64_t;\n  using Day = std::map<std::string, Count>;\n\
    \  std::size_t days_, min_;\n  std::deque<Day> history_;\n  Day total_;\n  std::set<std::pair<Count,\
    \ std::string>> rank_;\n  void change(const std::string &w, Count delta) {\n \
    \   auto &old = total_[w];\n    if (old) {\n      rank_.erase({-old, w});\n  \
    \  }\n    old += delta;\n    if (old) {\n      rank_.insert({-old, w});\n    }\
    \ else {\n      total_.erase(w);\n    }\n  }\n\npublic:\n  explicit RollingFrequencyCutoff(std::size_t\
    \ days, std::size_t min_length = 0)\n      : days_(days), min_(min_length) {\n\
    \    if (!days) {\n      throw std::invalid_argument(\"zero days\");\n    }\n\
    \  }\n  void add_day(std::span<const std::string> words) {\n    if (history_.size()\
    \ == days_) {\n      for (const auto &[w, c] : history_.front()) {\n        change(w,\
    \ -c);\n      }\n      history_.pop_front();\n    }\n    auto &d = history_.emplace_back();\n\
    \    for (const auto &w : words) {\n      if (w.size() >= min_) {\n        ++d[w];\n\
    \      }\n    }\n    for (const auto &[w, c] : d) {\n      change(w, c);\n   \
    \ }\n  }\n  std::vector<std::pair<std::string, std::int64_t>> top(std::size_t\
    \ k) const {\n    std::vector<std::pair<std::string, Count>> r;\n    for (const\
    \ auto &[m, w] : rank_) {\n      if (!k || (r.size() >= k && r.back().second !=\
    \ -m)) {\n        break;\n      }\n      r.emplace_back(w, -m);\n    }\n    return\
    \ r;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RollingFrequencyCutoff.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RollingFrequencyCutoff.hpp
layout: document
title: "\u30B9\u30E9\u30A4\u30C9\u7A93\u5185\u306E\u983B\u5EA6\u4E0A\u4F4D K \u30E9\
  \u30D9\u30EB\u5217\u6319\uFF08\u5883\u754C\u540C\u983B\u5EA6\u3092\u542B\u3080\uFF09"
---

日ごとの語の多重集合と窓幅に対し、窓より古い日誌を除外する。 最短文字数を満たす語を出現数降順・同数なら辞書順で返し、境界と同数の語もすべて含める。

## API

<code>RollingFrequencyCutoff(days,min_length)</code> に <code>add_day(words)</code> で追加し、<code>top(k)</code> を照会する。日数は正。文字数はバイト数。

~~~cpp
#include "daily/algorithm/RollingFrequencyCutoff.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RollingFrequencyCutoff f(2);std::vector<std::string>w{"aa","bb"};f.add_day(w);assert(f.top(1).size()==2);
}
~~~

## 正当性と計算量

語ごとに現在の総数を保ち、頻度と語の組を順序集合に一つずつ置く。日が期限切れになる時にその日の頻度を引くので、残るのは窓内だけ。

異なる語数 $D$、新規・失効した語の延べ数 $W$ に対し更新 $O(W\log D)$、照会は出力 $K$ 件に対して $O(K)$（語の比較・コピーを除く）。空間は窓内の語数に比例。
