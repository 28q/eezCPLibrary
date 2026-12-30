---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/hafnian_minors.cpp
    title: tests/hafnian_minors.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
    title: verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/HafnianMinors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/HafnianMinors.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/HafnianMinors.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/HafnianMinors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\ntemplate<class T>\nstruct HafnianResult\
    \ {\n    T value;\n    std::vector<std::vector<T>> minors; // [i][j] = hafnian\
    \ without i,j, or 0 if i=j\n};\n\nnamespace hafnian_detail {\ntemplate<class T,bool\
    \ Differentiate>\nclass Solver {\n    using Row = std::vector<T>;\n    struct\
    \ Level { Row edge, adjoint; };\n    const int n, stride; // highest needed degree\
    \ n/2-1\n    std::vector<Level> stack;\n\n    // Slot 0 is the prefactor. Deleting\
    \ the last pair leaves a prefix.\n    static int id(int i,int j) { return 1 +\
    \ j*(j-1)/2 + i; } // i < j\n    static int slots(int r) { return 1 + r*(r-1)/2;\
    \ }\n\n    T recurse(int depth) {\n        Level& cur = stack[depth];\n      \
    \  T* a = cur.edge.data();\n        T* grad = cur.adjoint.data();\n        const\
    \ int r = n-2*depth;\n        if constexpr (Differentiate) std::fill(cur.adjoint.begin(),cur.adjoint.end(),T(0));\n\
    \        if (r == 2) {\n            T answer(0);\n            for (int j = 0;\
    \ j <= depth; ++j) {\n                int k = stride+depth-j;\n              \
    \  answer = answer+a[j]*a[k];\n                if constexpr (Differentiate) {\n\
    \                    grad[j] = a[k];\n                    grad[k] = a[j];\n  \
    \              }\n            }\n            return answer;\n        }\n\n   \
    \     const int x = r-2, y = r-1;\n        Level& child = stack[depth+1];\n  \
    \      T* b = child.edge.data();\n        const int kept = slots(x)*stride;\n\
    \        auto reset = [&]() { std::copy_n(a,kept,b); };\n        reset();\n  \
    \      // Positive branch: mark this pair with t. Multiply the prefactor\n   \
    \     // by (1+t*Axy) and add t*(Aix*Ajy+Aiy*Ajx) to each remaining edge.\n  \
    \      // Only coefficients through depth+1 can survive later cancellation.\n\
    \        auto product = [&](int out,int u,int v) {\n            T* dst = b+out*stride;\n\
    \            const T* l = a+u*stride;\n            const T* h = a+v*stride;\n\
    \            for (int i = 0; i <= depth; ++i)\n                for (int j = 0;\
    \ j <= depth-i; ++j)\n                    dst[i+j+1] = dst[i+j+1]+l[i]*h[j];\n\
    \        };\n        auto visit_products = [&](auto&& f) {\n            f(0,0,id(x,y));\n\
    \            for (int j = 1; j < x; ++j) for (int i = 0; i < j; ++i) {\n     \
    \           f(id(i,j),id(i,x),id(j,y));\n                f(id(i,j),id(i,y),id(j,x));\n\
    \            }\n        };\n        visit_products(product);\n        T positive\
    \ = recurse(depth+1);\n        if constexpr (Differentiate) {\n            const\
    \ T* db = child.adjoint.data();\n            std::copy_n(db,kept,grad);\n    \
    \        // Transpose the same truncated products, before reusing the child.\n\
    \            visit_products([&](int out,int u,int v) {\n                const\
    \ T* dq = db+out*stride;\n                const T* l = a+u*stride;\n         \
    \       const T* h = a+v*stride;\n                T* dl = grad+u*stride;\n   \
    \             T* dh = grad+v*stride;\n                for (int i = 0; i <= depth;\
    \ ++i) {\n                    T t = dl[i];\n                    for (int j = 0;\
    \ j <= depth-i; ++j) {\n                        t = t+dq[i+j+1]*h[j];\n      \
    \                  dh[j] = dh[j]+dq[i+j+1]*l[i];\n                    }\n    \
    \                dl[i] = t;\n                }\n            });\n        }\n\n\
    \        reset(); // Negative branch: suppress this marking variable.\n      \
    \  T negative = recurse(depth+1);\n        if constexpr (Differentiate)\n    \
    \        for (int i = 0; i < kept; ++i) grad[i] = grad[i]-child.adjoint[i];\n\
    \        return positive-negative;\n    }\n\npublic:\n    explicit Solver(const\
    \ std::vector<Row>& a) : n(int(a.size())), stride(n/2), stack(stride) {\n    \
    \    static_assert(!std::is_same_v<T,bool>, \"use a ring value type\");\n    \
    \    if (n%2) throw std::invalid_argument(\"odd matrix size\");\n        for (int\
    \ i = 0; i < n; ++i) {\n            if (a[i].size() != a.size() || !(a[i][i] ==\
    \ T(0)))\n                throw std::invalid_argument(\"expected zero-diagonal\
    \ square matrix\");\n            for (int j = 0; j < i; ++j) if (!(a[i][j] ==\
    \ a[j][i]))\n                throw std::invalid_argument(\"matrix not symmetric\"\
    );\n        }\n        if (!n) return;\n        for (int d = 0; d < stride; ++d)\
    \ {\n            stack[d].edge.assign(slots(n-2*d)*stride,T(0));\n           \
    \ if constexpr (Differentiate) stack[d].adjoint.assign(stack[d].edge.size(),T(0));\n\
    \        }\n        stack[0].edge[0] = T(1);\n        for (int j = 1; j < n; ++j)\
    \ for (int i = 0; i < j; ++i)\n            stack[0].edge[id(i,j)*stride] = a[i][j];\n\
    \    }\n    auto run() {\n        const T value = n ? recurse(0) : T(1);\n   \
    \     if constexpr (!Differentiate) return value;\n        else {\n          \
    \  HafnianResult<T> result{value,std::vector<Row>(n,Row(n,T(0)))};\n         \
    \   for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i)\n                result.minors[i][j]\
    \ = result.minors[j][i] = stack[0].adjoint[id(i,j)*stride];\n            return\
    \ result;\n        }\n    }\n};\n} // namespace hafnian_detail\n\ntemplate<class\
    \ T>\nT hafnian(const std::vector<std::vector<T>>& a) {\n    if (a.size() > 60)\
    \ throw std::length_error(\"matrix too large\");\n    return hafnian_detail::Solver<T,false>(a).run();\n\
    }\n\ntemplate<class T>\nHafnianResult<T> hafnian_minors(const std::vector<std::vector<T>>&\
    \ a) {\n    if (a.size() > 60) throw std::length_error(\"matrix too large\");\n\
    \    return hafnian_detail::Solver<T,true>(a).run();\n}\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/HafnianMinors.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/HafnianMinors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\ntemplate<class T>\nstruct HafnianResult\
    \ {\n    T value;\n    std::vector<std::vector<T>> minors; // [i][j] = hafnian\
    \ without i,j, or 0 if i=j\n};\n\nnamespace hafnian_detail {\ntemplate<class T,bool\
    \ Differentiate>\nclass Solver {\n    using Row = std::vector<T>;\n    struct\
    \ Level { Row edge, adjoint; };\n    const int n, stride; // highest needed degree\
    \ n/2-1\n    std::vector<Level> stack;\n\n    // Slot 0 is the prefactor. Deleting\
    \ the last pair leaves a prefix.\n    static int id(int i,int j) { return 1 +\
    \ j*(j-1)/2 + i; } // i < j\n    static int slots(int r) { return 1 + r*(r-1)/2;\
    \ }\n\n    T recurse(int depth) {\n        Level& cur = stack[depth];\n      \
    \  T* a = cur.edge.data();\n        T* grad = cur.adjoint.data();\n        const\
    \ int r = n-2*depth;\n        if constexpr (Differentiate) std::fill(cur.adjoint.begin(),cur.adjoint.end(),T(0));\n\
    \        if (r == 2) {\n            T answer(0);\n            for (int j = 0;\
    \ j <= depth; ++j) {\n                int k = stride+depth-j;\n              \
    \  answer = answer+a[j]*a[k];\n                if constexpr (Differentiate) {\n\
    \                    grad[j] = a[k];\n                    grad[k] = a[j];\n  \
    \              }\n            }\n            return answer;\n        }\n\n   \
    \     const int x = r-2, y = r-1;\n        Level& child = stack[depth+1];\n  \
    \      T* b = child.edge.data();\n        const int kept = slots(x)*stride;\n\
    \        auto reset = [&]() { std::copy_n(a,kept,b); };\n        reset();\n  \
    \      // Positive branch: mark this pair with t. Multiply the prefactor\n   \
    \     // by (1+t*Axy) and add t*(Aix*Ajy+Aiy*Ajx) to each remaining edge.\n  \
    \      // Only coefficients through depth+1 can survive later cancellation.\n\
    \        auto product = [&](int out,int u,int v) {\n            T* dst = b+out*stride;\n\
    \            const T* l = a+u*stride;\n            const T* h = a+v*stride;\n\
    \            for (int i = 0; i <= depth; ++i)\n                for (int j = 0;\
    \ j <= depth-i; ++j)\n                    dst[i+j+1] = dst[i+j+1]+l[i]*h[j];\n\
    \        };\n        auto visit_products = [&](auto&& f) {\n            f(0,0,id(x,y));\n\
    \            for (int j = 1; j < x; ++j) for (int i = 0; i < j; ++i) {\n     \
    \           f(id(i,j),id(i,x),id(j,y));\n                f(id(i,j),id(i,y),id(j,x));\n\
    \            }\n        };\n        visit_products(product);\n        T positive\
    \ = recurse(depth+1);\n        if constexpr (Differentiate) {\n            const\
    \ T* db = child.adjoint.data();\n            std::copy_n(db,kept,grad);\n    \
    \        // Transpose the same truncated products, before reusing the child.\n\
    \            visit_products([&](int out,int u,int v) {\n                const\
    \ T* dq = db+out*stride;\n                const T* l = a+u*stride;\n         \
    \       const T* h = a+v*stride;\n                T* dl = grad+u*stride;\n   \
    \             T* dh = grad+v*stride;\n                for (int i = 0; i <= depth;\
    \ ++i) {\n                    T t = dl[i];\n                    for (int j = 0;\
    \ j <= depth-i; ++j) {\n                        t = t+dq[i+j+1]*h[j];\n      \
    \                  dh[j] = dh[j]+dq[i+j+1]*l[i];\n                    }\n    \
    \                dl[i] = t;\n                }\n            });\n        }\n\n\
    \        reset(); // Negative branch: suppress this marking variable.\n      \
    \  T negative = recurse(depth+1);\n        if constexpr (Differentiate)\n    \
    \        for (int i = 0; i < kept; ++i) grad[i] = grad[i]-child.adjoint[i];\n\
    \        return positive-negative;\n    }\n\npublic:\n    explicit Solver(const\
    \ std::vector<Row>& a) : n(int(a.size())), stride(n/2), stack(stride) {\n    \
    \    static_assert(!std::is_same_v<T,bool>, \"use a ring value type\");\n    \
    \    if (n%2) throw std::invalid_argument(\"odd matrix size\");\n        for (int\
    \ i = 0; i < n; ++i) {\n            if (a[i].size() != a.size() || !(a[i][i] ==\
    \ T(0)))\n                throw std::invalid_argument(\"expected zero-diagonal\
    \ square matrix\");\n            for (int j = 0; j < i; ++j) if (!(a[i][j] ==\
    \ a[j][i]))\n                throw std::invalid_argument(\"matrix not symmetric\"\
    );\n        }\n        if (!n) return;\n        for (int d = 0; d < stride; ++d)\
    \ {\n            stack[d].edge.assign(slots(n-2*d)*stride,T(0));\n           \
    \ if constexpr (Differentiate) stack[d].adjoint.assign(stack[d].edge.size(),T(0));\n\
    \        }\n        stack[0].edge[0] = T(1);\n        for (int j = 1; j < n; ++j)\
    \ for (int i = 0; i < j; ++i)\n            stack[0].edge[id(i,j)*stride] = a[i][j];\n\
    \    }\n    auto run() {\n        const T value = n ? recurse(0) : T(1);\n   \
    \     if constexpr (!Differentiate) return value;\n        else {\n          \
    \  HafnianResult<T> result{value,std::vector<Row>(n,Row(n,T(0)))};\n         \
    \   for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i)\n                result.minors[i][j]\
    \ = result.minors[j][i] = stack[0].adjoint[id(i,j)*stride];\n            return\
    \ result;\n        }\n    }\n};\n} // namespace hafnian_detail\n\ntemplate<class\
    \ T>\nT hafnian(const std::vector<std::vector<T>>& a) {\n    if (a.size() > 60)\
    \ throw std::length_error(\"matrix too large\");\n    return hafnian_detail::Solver<T,false>(a).run();\n\
    }\n\ntemplate<class T>\nHafnianResult<T> hafnian_minors(const std::vector<std::vector<T>>&\
    \ a) {\n    if (a.size() > 60) throw std::length_error(\"matrix too large\");\n\
    \    return hafnian_detail::Solver<T,true>(a).run();\n}\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/HafnianMinors.hpp
  requiredBy:
  - tests/hafnian_minors.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-hafnian-of-matrix.test.cpp
documentation_of: fast/linear-algebra/HafnianMinors.hpp
layout: document
title: "\u30CF\u30D5\u30CB\u30A2\u30F3\u30FB\u4EFB\u610F\u306E2\u9802\u70B9\u524A\u9664\
  \u5F8C\u306E\u5B8C\u5168\u30DE\u30C3\u30C1\u30F3\u30B0\u91CD\u307F\u7A4D\u548C"
---

偶数頂点の重み付き無向グラフについて、完全マッチングの重み積の総和
（ハフニアン）を計算する。全ての頂点ペアを一組ずつ除いた場合の総和も、
ペアの数だけ再実行することなく一括で得られる。
疎グラフは存在しない辺の重みを0にすればよいが、実行時間は密行列と同程度。

## API

`#include "fast/linear-algebra/HafnianMinors.hpp"`、名前空間は `eez::fast`。

- `hafnian(const std::vector<std::vector<T>>& a)`: ハフニアンだけを返す。
- `hafnian_minors(a)`: `HafnianResult<T>` を返す。`value` は元のハフニアン、
  `minors[i][j]` は2頂点 `i,j` を除いたハフニアン。対称で、対角は0。
  `a[i][j] == 0` でも小行列の値を計算する。
- 入力は非負偶数サイズの正方・対称・対角0の行列。
  空行列のハフニアンは1。2頂点入力では対角以外の小ハフニアンは1。
  形状が不正なら `std::invalid_argument`、サイズが60を超えるなら
  `std::length_error`。60は実装上のガードで、現実的な上限ではない。
- `T` は `T(0), T(1), +, -, *, ==` を備えるコピー可能な正確な可換環の値型。
  `bool` 不可。除算を使わず、標数2を含む剰余環にも対応する。
  固定幅整数を使う場合は、結果だけでなく全ての中間値が表現可能であること。

1辺だけ重みを別の値に置き換える場合は、元の値に
「重みの差 × その2頂点を除いたハフニアン」を加える。
各問い合わせは元の行列から独立とし、複数辺の同時変更や累積変更には使えない。

```cpp
#include "fast/linear-algebra/HafnianMinors.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<long long>> a{
        {0, 0, 2, 3},
        {0, 0, 4, 5},
        {2, 4, 0, 6},
        {3, 5, 6, 0}
    };
    auto r = eez::fast::hafnian_minors(a);
    assert(r.value == 22);
    assert(r.minors[0][1] == 6); // 元の辺がなくても係数は得られる。
    assert(r.value + 7 * r.minors[0][1] == 64);
}
```

## 仕組み

末尾の2頂点 `x,y` を取り除く。直接組になる場合は前置因子に
`1+t*A[x][y]` を掛ける。別々の頂点 `i,j` と組になる場合は残余辺を
`B[i][j] + t*(A[i][x]*A[j][y] + A[i][y]*A[j][x])` にする。
`t` の一次係数を取ると、`x,y` を直接組にする方法、または
残余のちょうど1辺を選んで2辺へ展開する方法のどちらかになる。
対応は全単射で、各完全マッチングを過不足なく数える。

最後の2頂点を除き、それぞれのペアの消去に異なる記号を使ったと考える。
各記号を0にする分岐と、共通の `t` にする分岐との差を取り、
全分岐を包除すると、各記号を一度以上含む項だけが残る。
最後に `t^(n/2-1)` の係数を取ることで、全記号がちょうど一度ずつ現れた項を得る。
深さ `p` まで処理した時、残りの記号もそれぞれ最低1次数を使うため、
その時点で次数 `p` を超えた項は最終係数に寄与せず、切り捨ててよい。

ハフニアンを上三角の辺変数の多項式とみると、各完全マッチングは
各辺変数を高々一度しか使わない。辺 `(i,j)` で形式微分すると、
その辺を含む項だけが残り、残り頂点の完全マッチングの総和になる。
包除と打ち切り畳み込みを逆向きに伝播して、全辺の微分を一括で求める。

## 計算量と実測

時間は保守的に `O(n² * 2^(n/2))` 環演算、作業メモリは
深さごとの多項式バッファを合わせて `O(n⁴)` 個の環要素。
深さ `p` の節点は `2^p` 個。残余頂点数の二乗に比例する数の
畳み込みがあり、各畳み込みは保持する係数数 $L=p+1$ に対して $O(L^2)$。
深い節点から数えると節点数の減少が残余頂点数の二乗の増加を上回る。
同じ深さのバッファを使い回すため、全分岐の演算履歴は保持しない。
計算は指数時間で、目安は30台後半（制限時間と環演算の速度による）。

Linux・GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、998244353 を法とする
ランダムな対称密行列、各3シードの中央値。

| n | ハフニアンのみ | 全小ハフニアン込み | 各ペアを削除して再実行 |
| ---: | ---: | ---: | ---: |
| 24 | 0.00394 s | 0.0147 s | 0.517 s（276回、全て照合） |
| 32 | 0.103 s | 0.450 s | 未計測 |
| 38 | 0.995 s | 5.17 s | 未計測 |

Library Checker の `hafnian_of_matrix` の公式生成11ケースをローカルで確認した。
この問題はハフニアン本体のみの検証で、全小ハフニアンは別途全列挙と照合する。
オンラインジャッジへの提出は行っていない。
