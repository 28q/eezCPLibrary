---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_01.cpp
    title: tests/sequence_grid_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineOverwriteRecovery.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineOverwriteRecovery.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineOverwriteRecovery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineOverwriteRecovery.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ LineStroke { bool row; int index; std::int32_t color; };\n// Rows and columns\
    \ can be overwritten with positive colors, starting blank (0).\ninline std::optional<std::vector<LineStroke>>\
    \ line_overwrite_recovery(const Matrix& q){\n    auto [h,w]=detail::shape(q);using\
    \ Hist=std::map<std::int32_t,int>;\n    std::vector<Hist> rows(h),cols(w);for(int\
    \ i=0;i<h;++i)for(int j=0;j<w;++j){\n        if(q[i][j]<0)throw std::invalid_argument(\"\
    negative paint\");\n        ++rows[i][q[i][j]];++cols[j][q[i][j]];\n    }\n  \
    \  std::queue<std::pair<bool,int>> todo;auto offer=[&](bool r,int i){auto& m=r?rows[i]:cols[i];if(m.size()==1&&m.begin()->first>0)todo.emplace(r,i);};\n\
    \    for(int i=0;i<h;++i)offer(true,i);\n    for(int j=0;j<w;++j)offer(false,j);\n\
    \    std::vector<bool> ur(h),uc(w);std::vector<LineStroke> out;\n    while(!todo.empty()){\n\
    \        auto [r,k]=todo.front();todo.pop();auto& m=r?rows[k]:cols[k];\n     \
    \   if((r?ur[k]:uc[k])||m.empty())continue;\n        auto c=m.begin()->first;out.push_back({r,k,c});(r?ur:uc)[k]=true;\n\
    \        for(int i=0;i<(r?w:h);++i){if((r?uc:ur)[i])continue;auto& o=(r?cols:rows)[i];auto\
    \ it=o.find(c);if(!--it->second)o.erase(it);offer(!r,i);}\n    }\n    for(int\
    \ i=0;i<h;++i)if(!ur[i])for(int j=0;j<w;++j)if(!uc[j]&&q[i][j])return {};\n  \
    \  std::reverse(out.begin(),out.end());return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LineOverwriteRecovery.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineOverwriteRecovery.hpp
layout: document
title: "\u884C\u30FB\u5217\u3092\u5358\u8272\u3067\u4E0A\u66F8\u304D\u3059\u308B"
---

空白盤面から、一行全体または一列全体を正の一色で上書きする。非負整数の目標盤面 $Q$ を作れるかを判定し、塗る順番を求める。$0$ は空白。

## API

`line_overwrite_recovery(q)`（名前空間 `eez::daily::board`）

`optional<vector<LineStroke>>`。`{row,index,color}` の `row=true` は行、`false` は列。各線は高々一度出力し、最短性は保証しない。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineOverwriteRecovery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = line_overwrite_recovery({{1,2},{1,1}});
    assert(plan && !plan->empty());
}
~~~
{% endraw %}

## 判定の根拠

同じ線を複数回塗っても、最後より前の塗りは捨てられる。逆向きに見ると、その線上の未処理セルが正の単色なら最後に塗ってよい。この除去で他の線の異なる色数は増えない。消せる線が尽きても未処理の正の色が残れば、最後の一手がないため不可能。

## 計算量と契約

$L=\max(H,W)$ として $L\ge2$ で時間 $O(HW\log L)$、空間 $O(HW)$。長さ $0,1$ の線も扱う。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
