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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExclusiveProjectSignups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExclusiveProjectSignups.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExclusiveProjectSignups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExclusiveProjectSignups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <map>\n#include <optional>\n\
    #include <string>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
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
    \ > b.second : a.first < b.first;\n  });\n  return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExclusiveProjectSignups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExclusiveProjectSignups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <map>\n#include <optional>\n\
    #include <string>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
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
    \ > b.second : a.first < b.first;\n  });\n  return r;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExclusiveProjectSignups.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExclusiveProjectSignups.hpp
layout: document
title: "\u8907\u6570\u56E3\u4F53\u3078\u306E\u91CD\u8907\u767B\u9332\u3092\u9664\u304D\
  \u3001\u56E3\u4F53\u5225\u306E\u6709\u52B9\u4EBA\u6570\u3092\u9806\u4F4D\u3065\u3051\
  \u308B"
---

団体名と登録者名のリストが与えられる。同じ団体内の重複は一人とし、複数の団体に登録した人はどこにも数えない。 登録がゼロの団体も含め、人数降順・同数なら団体名順の一覧を返す。

## API

<code>exclusive_project_signups(sheets)</code>。入力は団体名をキーとする文字列リスト。

~~~cpp
#include "daily/algorithm/ExclusiveProjectSignups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::map<std::string,std::vector<std::string>> s{ {"A",{"p","q","q"}},{"B",{"p"}} };auto r=exclusive_project_signups(s);assert(r[0].first=="A" && r[0].second==1);
}
~~~

## 正当性と計算量

各人を最初の所属に対応づけ、異なる所属が出たときだけ無効にする。したがって有効な各人を最後に一度だけ加算できる。

登録行数 $R$、登録者数 $U$、団体数 $G$。文字列比較を除き時間 $O(R\log U+(U+G)\log G)$、補助空間 $O(U+G)$。
