---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerMicLineReplay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerMicLineReplay.hpp
  bundledCode: "#line 2 \"daily/algorithm/PartnerMicLineReplay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerMicLineReplay.hpp.html\n\
    #include <iterator>\n#include <list>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::vector<unsigned>,\
    \ std::vector<unsigned>>\npartner_mic_line_replay(unsigned pairs, std::string_view\
    \ commands) {\n    if (!pairs || pairs > 1000000)\n        throw std::invalid_argument(\"\
    pairs\");\n    std::list<unsigned> q;\n    std::vector<std::list<unsigned>::iterator>\
    \ at;\n    for (unsigned i = 0; i < 2 * pairs; ++i) {\n        q.push_back(i);\n\
    \        at.push_back(std::prev(q.end()));\n    }\n    auto cur = q.begin();\n\
    \    std::vector<unsigned> said;\n    for (auto c : commands) {\n        if (c\
    \ == 'P')\n            said.push_back(*cur ^ 1u);\n        else if (c == 'F')\
    \ {\n            if (cur == q.begin())\n                throw std::out_of_range(\"\
    front\");\n            --cur;\n        } else if (c == 'B') {\n            ++cur;\n\
    \            if (cur == q.end())\n                throw std::out_of_range(\"back\"\
    );\n        } else if (c == 'R' || c == 'C') {\n            auto old = cur;\n\
    \            if (++cur == q.end())\n                cur = q.begin();\n       \
    \     auto to = c == 'R' ? q.end() : std::next(at[*old ^ 1u]);\n            q.splice(to,\
    \ q, old);\n        } else\n            throw std::invalid_argument(\"command\"\
    );\n    }\n    return {said, {q.begin(), q.end()}};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerMicLineReplay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerMicLineReplay.hpp.html\n\
    #include <iterator>\n#include <list>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::vector<unsigned>,\
    \ std::vector<unsigned>>\npartner_mic_line_replay(unsigned pairs, std::string_view\
    \ commands) {\n    if (!pairs || pairs > 1000000)\n        throw std::invalid_argument(\"\
    pairs\");\n    std::list<unsigned> q;\n    std::vector<std::list<unsigned>::iterator>\
    \ at;\n    for (unsigned i = 0; i < 2 * pairs; ++i) {\n        q.push_back(i);\n\
    \        at.push_back(std::prev(q.end()));\n    }\n    auto cur = q.begin();\n\
    \    std::vector<unsigned> said;\n    for (auto c : commands) {\n        if (c\
    \ == 'P')\n            said.push_back(*cur ^ 1u);\n        else if (c == 'F')\
    \ {\n            if (cur == q.begin())\n                throw std::out_of_range(\"\
    front\");\n            --cur;\n        } else if (c == 'B') {\n            ++cur;\n\
    \            if (cur == q.end())\n                throw std::out_of_range(\"back\"\
    );\n        } else if (c == 'R' || c == 'C') {\n            auto old = cur;\n\
    \            if (++cur == q.end())\n                cur = q.begin();\n       \
    \     auto to = c == 'R' ? q.end() : std::next(at[*old ^ 1u]);\n            q.splice(to,\
    \ q, old);\n        } else\n            throw std::invalid_argument(\"command\"\
    );\n    }\n    return {said, {q.begin(), q.end()}};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PartnerMicLineReplay.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PartnerMicLineReplay.hpp
layout: document
title: "\u76F8\u65B9\u306E\u5F8C\u308D\u3084\u5217\u672B\u3078\u79FB\u308B\u30C0\u30F3\
  \u30B9\u5217\u3067\u3001\u767A\u8A00\u5C65\u6B74\u3068\u6700\u7D42\u9806\u5E8F\u3092\
  \u6C42\u3081\u308B"
---

各組の二人を隣接させ、先頭がマイクを持つ。マイクを前後に渡す、相方を読む、後続へ渡して本人を列末か相方直後へ移す指示を実行する。 発言した相方番号列と最終の列を返す。

## API

`partner_mic_line_replay(pairs,commands)`。$2i,2i+1$ が組。F/Bは前後へ、Pは相方を読み上げ、R/Cは後続（端なら先頭）へ渡して列末/相方直後へ移る。

~~~cpp
#include "daily/algorithm/PartnerMicLineReplay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=partner_mic_line_replay(2,"PRP");assert((z.first==std::vector<unsigned>{1,0}) && z.second.back()==0);
}
~~~

## 正当性と計算量

各人に安定したリスト位置を持たせる。移動前の後続を先に記録してから一ノードをつなぎ替えると、他の人の順とイテレータは保たれる。

人数 $N$、操作数 $Q$ に対して時間・空間 $O(N+Q)$。
