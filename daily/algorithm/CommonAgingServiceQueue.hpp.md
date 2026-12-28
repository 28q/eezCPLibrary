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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAgingServiceQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAgingServiceQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonAgingServiceQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAgingServiceQueue.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n\nnamespace eez::daily {\n\
    class CommonAgingServiceQueue {\n  using Key = std::pair<std::int64_t, std::string>;\n\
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
    \    leave(who);\n    return who;\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAgingServiceQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAgingServiceQueue.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n\nnamespace eez::daily {\n\
    class CommonAgingServiceQueue {\n  using Key = std::pair<std::int64_t, std::string>;\n\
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
    \    leave(who);\n    return who;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonAgingServiceQueue.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonAgingServiceQueue.hpp
layout: document
title: "\u5F85\u3061\u6642\u9593\u306B\u6BD4\u4F8B\u3057\u3066\u512A\u5148\u5EA6\u304C\
  \u5897\u3059\u5F85\u3061\u884C\u5217\u3092\u51E6\u7406\u3059\u308B"
---

客が到着時刻・基準優先度・名前付きで到着する。優先度は全員共通の係数で時刻とともに増え、任意に離脱できる。 呼出しのたびに優先度が最大、同点なら辞書順で最小の名前を取り除く。

## API

<code>CommonAgingServiceQueue(rate)</code> に <code>arrive(t,name,base), leave(name), serve()</code>。時刻は呼出し順、到着時刻・優先度・係数は非負31ビット。空の呼出しは nullopt。

~~~cpp
#include "daily/algorithm/CommonAgingServiceQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CommonAgingServiceQueue q(5);q.arrive(10,"A",5);q.arrive(15,"B",15);assert(q.serve()=="A");
}
~~~

## 正当性と計算量

時刻 $t$ の優先度は $base-rate\cdot arrival+rate\cdot t$。最後の項は全員共通なので、到着時に作った順位キーを変える必要はない。

各操作 $O(\log N)$、空間 $O(N)$。名前の長さは定数とした。
