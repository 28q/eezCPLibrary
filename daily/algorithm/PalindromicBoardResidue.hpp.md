---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_02.cpp
    title: tests/sequence_grid_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicBoardResidue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicBoardResidue.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicBoardResidue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicBoardResidue.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\n// Every row and every column must be a palindrome. Specify number of ones\
    \ modulo 4.\ninline std::optional<std::vector<Cell>> palindromic_board_residue(const\
    \ Bits& p,int residue=0){\n    auto [h,w]=detail::bits(p);if(residue<0||residue>=4)throw\
    \ std::invalid_argument(\"invalid residue\");\n    struct Orbit{int i,j,size,ones;std::array<signed\
    \ char,4> take;};std::vector<Orbit> o;\n    using T=std::int64_t;constexpr T inf=std::numeric_limits<T>::max()/4;std::array<T,4>\
    \ d={0,inf,inf,inf};\n    for(int i=0;i<(h+1)/2;++i)for(int j=0;j<(w+1)/2;++j){\n\
    \        int y=h-1-i,x=w-1-j,k=1+(y!=i)+(x!=j)+((y!=i)&&(x!=j));\n        int\
    \ ones=(p[i][j]=='1')+(y!=i&&p[y][j]=='1')+(x!=j&&p[i][x]=='1')+(y!=i&&x!=j&&p[y][x]=='1');\n\
    \        Orbit orbit{i,j,k,ones,{}};std::array<T,4> e={inf,inf,inf,inf};\n   \
    \     for(int r=0;r<4;++r)if(d[r]!=inf)for(int b:{0,1}){int s=(r+b*k)%4;T val=d[r]+(b?k-ones:ones);\n\
    \            if(val<e[s]){e[s]=val;orbit.take[s]=static_cast<signed char>(b);}}\n\
    \        d=e;o.push_back(orbit);\n    }\n    if(d[residue]==inf)return {};\n \
    \   std::vector<Cell> out;\n    for(auto it=o.rbegin();it!=o.rend();++it){int\
    \ b=it->take[residue],i=it->i,j=it->j,y=h-1-i,x=w-1-j;\n        auto put=[&](int\
    \ r,int c){if(p[r][c]-'0'!=b)out.push_back({r,c});};\n        put(i,j);if(y!=i)put(y,j);if(x!=j)put(i,x);if(x!=j&&y!=i)put(y,x);residue=(residue+4-(b*it->size)%4)%4;}\n\
    \    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PalindromicBoardResidue.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PalindromicBoardResidue.hpp
layout: document
title: "\u5168\u884C\u30FB\u5168\u5217\u304C\u56DE\u6587\u306B\u306A\u308B\u3088\u3046\
  \u306B\u30D3\u30C3\u30C8\u3092\u53CD\u8EE2\u3059\u308B"
---

二値盤面に対し、個々のセルを反転し、すべての行と列を回文にする。同時に盤面中の 1 の総数を指定の剰余（法 4）にする。

## API

`palindromic_board_residue(p,residue=0)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。最短で反転するセルの列、不能なら `nullopt`。`residue` は $0,1,2,3$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicBoardResidue.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=palindromic_board_residue({"10","00"});
    assert(s && s->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

上下・左右の鏡映で同じ値を取るべきセルは大きさ $1,2,4$ の独立な軌道になる。各軌道を全 $0$ または全 $1$ にする費用を数え、処理済みの $1$ の個数を法 $4$ で持つ DP を行う。最後に一つの最短経路を逆にたどる。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
