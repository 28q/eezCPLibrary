---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardMonotoneTrailUnion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardMonotoneTrailUnion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WildcardMonotoneTrailUnion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardMonotoneTrailUnion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardMonotoneTrailUnion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MonotoneTrailUnion {\n  std::uint64_t count;\n  std::vector<std::pair<int,\
    \ int>> rows;\n};\ninline std::optional<MonotoneTrailUnion> wildcard_monotone_trail_union(int\
    \ h, int w,\n                                                                \
    \       const std::string &word) {\n  if (h < 1 || w < 1 || word.size() != std::uint64_t(h)\
    \ + w - 2 ||\n      word.size() > std::size_t(INT32_MAX - 1)) {\n    throw std::invalid_argument(\"\
    trail dimensions\");\n  }\n  int d = 0, z = 0;\n  for (char ch : word) {\n   \
    \ if (ch == 'D') {\n      ++d;\n    } else if (ch == '?') {\n      ++z;\n    }\
    \ else if (ch != 'R') {\n      throw std::invalid_argument(\"trail symbol\");\n\
    \    }\n  }\n  int need = h - 1 - d;\n  if (need < 0 || need > z) {\n    return\
    \ {};\n  }\n  MonotoneTrailUnion out{1, {{0, 0}}};\n  int q = 0, forced = 0;\n\
    \  for (char ch : word) {\n    q += ch == '?';\n    forced += ch == 'D';\n   \
    \ int l = forced + std::max(0, need - (z - q)), r = forced + std::min(q, need);\n\
    \    out.rows.emplace_back(l, r);\n    out.count += r - l + 1;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WildcardMonotoneTrailUnion.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WildcardMonotoneTrailUnion.hpp
layout: document
title: "\u65B9\u5411\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u306E\u5168\u5358\u8ABF\
  \u7D4C\u8DEF\u304C\u8986\u3046\u9818\u57DF\u3092\u5C64\u5225\u306B\u6C42\u3081\u308B"
---

左上から右下へ進む列に D、R、? が与えられる。?を個別に確定した全有効経路のうち、いずれかで訪れるセルの総数と各時刻の到達行範囲を求める。

## API

`wildcard_monotone_trail_union(h,w,word)`。長さはH+W−2。時刻t・行rのセルは(r,t−r)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WildcardMonotoneTrailUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=wildcard_monotone_trail_union(2,3,"?R?"); assert(v && v->count==6);
}
~~~
{% endraw %}

## 正当性

?のうち下移動にする総数は固定。接頭辞に割り当てる下移動の数は、残る?だけでは埋まらない分以上、かつ接頭辞の?数と必要総数以下の全整数を取りうる。固定D数を足すと到達行は隙間のない閉区間となり、時刻別の層は互いに交わらない。

## 計算量・制約

時間・出力込み空間ともに $O(H+W)$。
