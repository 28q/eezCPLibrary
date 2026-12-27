---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPyramidStack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPyramidStack.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColorPyramidStack.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPyramidStack.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPyramidStack.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_set>\n\
    namespace eez::daily::board {\ninline std::optional<std::vector<std::string>>\n\
    color_pyramid_stack(const std::string &bottom, const std::vector<std::string>\
    \ &allowed) {\n  if (bottom.empty() || bottom.size() > 6) {\n    throw std::invalid_argument(\"\
    pyramid base\");\n  }\n  auto ix = [](char c) {\n    if (c < 'A' || c > 'F') {\n\
    \      throw std::invalid_argument(\"pyramid color\");\n    }\n    return c -\
    \ 'A';\n  };\n  for (char c : bottom) {\n    ix(c);\n  }\n  int rules[6][6]{};\n\
    \  for (const auto &s : allowed) {\n    if (s.size() != 3) {\n      throw std::invalid_argument(\"\
    pyramid tile\");\n    }\n    rules[ix(s[0])][ix(s[1])] |= 1 << ix(s[2]);\n  }\n\
    \  std::unordered_set<std::string> failed;\n  std::vector<std::string> result;\n\
    \  auto dfs = [&](auto &&self, const std::string &cur) -> bool {\n    if (failed.count(cur))\
    \ {\n      return false;\n    }\n    if (cur.size() == 1) {\n      result.push_back(cur);\n\
    \      return true;\n    }\n    std::string row(cur.size() - 1, 'A');\n    auto\
    \ extend = [&](auto &&more, std::size_t i) -> bool {\n      if (i == row.size())\
    \ {\n        return self(self, row);\n      }\n      int mask = rules[ix(cur[i])][ix(cur[i\
    \ + 1])];\n      for (int t = 0; t < 6; ++t) {\n        if (mask >> t & 1) {\n\
    \          row[i] = char('A' + t);\n          if (more(more, i + 1)) {\n     \
    \       return true;\n          }\n        }\n      }\n      return false;\n \
    \   };\n    if (extend(extend, 0)) {\n      result.push_back(cur);\n      return\
    \ true;\n    }\n    failed.insert(cur);\n    return false;\n  };\n  if (!dfs(dfs,\
    \ bottom)) {\n    return {};\n  }\n  std::reverse(result.begin(), result.end());\n\
    \  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColorPyramidStack.hpp
  requiredBy:
  - tests/sequence_grid2_33_samples.cpp
  - tests/sequence_grid2_33.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColorPyramidStack.hpp
layout: document
title: "\u96A3\u308A\u5408\u30462\u8272\u306E\u4E0A\u306B\u8A31\u3055\u308C\u305F\u8272\
  \u3092\u7A4D\u307F\u4E09\u89D2\u5F62\u3092\u5B8C\u6210\u3055\u305B\u308B"
---

下段の色列と許可された3色の三角タイルに対し、隣接する左右2個を土台として上に一個ずつ置き、頂点まで埋められるかを求める。

## API

`color_pyramid_stack(bottom,allowed)`。A〜Fの6色、底辺1〜6個。タイルXYZは左X・右Yの上がZ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorPyramidStack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> tiles;
    tiles.emplace_back("BCC"); tiles.emplace_back("CDE"); tiles.emplace_back("CEA");
    auto x=color_pyramid_stack("BCD",tiles);
    assert(x && x->size()==3 && x->at(0)=="BCD" && x->at(1)=="CE" && x->at(2)=="A");
}
~~~
{% endraw %}

## 正当性

左右ペアごとの許可色表から直上の一段を漏れなく生成する。一段が一致すればその上に可能な形は過去の作り方によらないため、完成不能と確定した段だけを再利用する。

## 計算量・制約

底辺長 $N\le6$。失敗段のメモ化があっても全探索であり、保守的に時間 $O(N6^{2N})$、空間 $O(N6^N+N^2)$。
