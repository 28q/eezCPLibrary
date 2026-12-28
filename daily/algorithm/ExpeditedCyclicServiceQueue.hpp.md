---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_36.cpp
    title: tests/multiset_expansion_36.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_36_samples.cpp
    title: tests/multiset_expansion_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExpeditedCyclicServiceQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpeditedCyclicServiceQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExpeditedCyclicServiceQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpeditedCyclicServiceQueue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <list>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> expedited_cyclic_service_queue(std::uint64_t\
    \ population,\n                                                              \
    \   std::span<const std::uint64_t> commands) {\n    using U = std::uint64_t;\n\
    \    std::list<U> q;\n    std::map<U, std::list<U>::iterator> pos;\n    for (U\
    \ i = 0; i < std::min<U>(population, commands.size()); ++i)\n        pos.emplace(i\
    \ + 1, q.insert(q.end(), i + 1));\n    std::vector<U> z;\n    for (auto id : commands)\
    \ {\n        if (id > population || !population)\n            throw std::invalid_argument(\"\
    customer\");\n        if (!id) {\n            z.push_back(q.front());\n      \
    \      q.splice(q.end(), q, q.begin());\n        } else {\n            auto it\
    \ = pos.find(id);\n            if (it == pos.end())\n                pos.emplace(id,\
    \ q.insert(q.begin(), id));\n            else\n                q.splice(q.begin(),\
    \ q, it->second);\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpeditedCyclicServiceQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExpeditedCyclicServiceQueue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <list>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> expedited_cyclic_service_queue(std::uint64_t\
    \ population,\n                                                              \
    \   std::span<const std::uint64_t> commands) {\n    using U = std::uint64_t;\n\
    \    std::list<U> q;\n    std::map<U, std::list<U>::iterator> pos;\n    for (U\
    \ i = 0; i < std::min<U>(population, commands.size()); ++i)\n        pos.emplace(i\
    \ + 1, q.insert(q.end(), i + 1));\n    std::vector<U> z;\n    for (auto id : commands)\
    \ {\n        if (id > population || !population)\n            throw std::invalid_argument(\"\
    customer\");\n        if (!id) {\n            z.push_back(q.front());\n      \
    \      q.splice(q.end(), q, q.begin());\n        } else {\n            auto it\
    \ = pos.find(id);\n            if (it == pos.end())\n                pos.emplace(id,\
    \ q.insert(q.begin(), id));\n            else\n                q.splice(q.begin(),\
    \ q, it->second);\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExpeditedCyclicServiceQueue.hpp
  requiredBy:
  - tests/multiset_expansion_36.cpp
  - tests/multiset_expansion_36_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExpeditedCyclicServiceQueue.hpp
layout: document
title: "\u9577\u5927\u306A\u5FAA\u74B0\u5F85\u3061\u884C\u5217\u3067\u3001\u6025\u304E\
  \u5BA2\u3092\u5148\u982D\u3078\u79FB\u3057\u306A\u304C\u3089\u5FDC\u5BFE\u9806\u3092\
  \u8FD4\u3059"
---

番号 $1,\ldots,P$ の待ち行列で、「先頭を応対し末尾へ戻す」「指定番号を待ち順に無関係に先頭へ移す」を順次実行する。 応対した番号列を返す。

## API

`expedited_cyclic_service_queue(population,commands)`。命令は0が応対、正値は優先番号。人口は64ビット。

~~~cpp
#include "daily/algorithm/ExpeditedCyclicServiceQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>q{0,99,0,0};auto v=expedited_cyclic_service_queue(100,q);assert(v.size()==3&&v[0]==1&&v[1]==99&&v[2]==2);
}
~~~

## 正当性と計算量

通常応対は高々 $Q$ 回なので、元の先頭 $Q$ 人より後方の人は、明示的に優先指定されない限り現れない。明示されたときにだけ先頭に作成し、残りは双方向リストで順序を保つ。

命令数 $Q$ に対して時間 $O(Q\log Q)$、空間 $O(Q)$。
