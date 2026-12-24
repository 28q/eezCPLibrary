---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LatinRectangleCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatinRectangleCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatinRectangleCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LatinRectangleCompletion.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\n// Append full rows to a valid r-by-n Latin rectangle\
    \ on symbols 0..n-1.\ninline std::optional<Matrix> latin_rectangle_completion(int\
    \ n, const Matrix &prefix) {\n    if (n < 0 || std::int64_t(n) * n > std::numeric_limits<int>::max()\
    \ - 1)\n        throw std::length_error(\"Latin square index limit\");\n    auto\
    \ [r, w] = detail::shape(prefix);\n    if (r > n || (r && w != n))\n        return\
    \ {};\n    std::vector<std::vector<bool>> used(n, std::vector<bool>(n));\n   \
    \ for (auto const &row : prefix) {\n        std::vector<bool> seen(n);\n     \
    \   for (int j = 0; j < n; ++j) {\n            auto x = row[j];\n            if\
    \ (x < 0 || x >= n || seen[x] || used[j][x])\n                return {};\n   \
    \         seen[x] = true;\n            used[j][x] = true;\n        }\n    }\n\
    \    Matrix out = prefix;\n    while (static_cast<int>(out.size()) < n) {\n  \
    \      std::vector<std::pair<int, int>> e;\n        for (int j = 0; j < n; ++j)\n\
    \            for (int x = 0; x < n; ++x)\n                if (!used[j][x])\n \
    \                   e.emplace_back(j, x);\n        auto matching = eez::daily::bipartite_matching(n,\
    \ n, e);\n        if (matching.edge_ids.size() != static_cast<std::size_t>(n))\n\
    \            throw std::logic_error(\"Latin rectangle extension failed\");\n \
    \       std::vector<std::int32_t> row(n);\n        for (int k : matching.edge_ids)\
    \ {\n            auto [j, x] = e[k];\n            row[j] = x;\n            used[j][x]\
    \ = true;\n        }\n        out.push_back(std::move(row));\n    }\n    return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/LatinRectangleCompletion.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LatinRectangleCompletion.hpp
layout: document
title: "\u30E9\u30C6\u30F3\u9577\u65B9\u5F62\u306B\u884C\u3092\u8DB3\u3057\u3066\u6B63\
  \u65B9\u5F62\u3092\u5B8C\u6210\u3055\u305B\u308B"
---

各行で記号 $0,\ldots,N-1$ を一度ずつ使い、各列に重複がない $R\times N$ の接頭行列に対し、既存行を変えずに行を追加してラテン方陣を完成させる。

## API

`latin_rectangle_completion(n,prefix)`（名前空間 `eez::daily::board`）

`optional<Matrix>`。範囲外、行列内の重複、幅不一致などで元の入力がラテン長方形でない場合は `nullopt`。空の接頭部を許す。任意の穴あき部分ラテン方陣の補完ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatinRectangleCompletion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto q=latin_rectangle_completion(3,{{0,1,2},{2,0,1}});
    assert(q && (*q)[2][0]==1);
}
~~~
{% endraw %}

## 判定の根拠

列と記号を頂点にし、その列で未使用の記号に辺を結ぶ。各列に欠けた数と、各記号が現れない列数はともに $N-R$ である。残りの正則二部グラフは Hall の定理で完全マッチングを持つ。その一つを次の行とし、使用した辺を取り除けば残余グラフも正則。

## 計算量と契約

時間 $O(N^2+(N-R)N^2\sqrt N)$、空間 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
