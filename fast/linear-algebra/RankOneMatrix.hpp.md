---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rank_one_matrix.cpp
    title: tests/rank_one_matrix.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
    title: verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/RankOneMatrix.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/RankOneMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Over a commutative field F. The characteristic may be two.\n// Invariants:\
    \ L A R^T = diag(I_rank, 0), factor = 1 / (det L det R).\ntemplate<class F>\n\
    class RankOneMatrix {\n    static_assert(!std::is_same_v<F, bool>, \"use an exact\
    \ field type, not bool\");\npublic:\n    using Row = std::vector<F>;\n    using\
    \ Matrix = std::vector<Row>;\n\nprivate:\n    int n, r = 0;\n    Matrix L, R;\n\
    \    F factor = F(1);\n\n    static int checked(std::size_t z) {\n        if (z\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    matrix dimension too large\");\n        return static_cast<int>(z);\n    }\n \
    \   void check(int i) const {\n        if (i < 0 || i >= n) throw std::out_of_range(\"\
    matrix index\");\n    }\n    void check(const Row& v) const {\n        if (v.size()\
    \ != std::size_t(n)) throw std::invalid_argument(\"matrix dimension mismatch\"\
    );\n    }\n    static void scale(Row& a, F c) {\n        for (auto& v : a) v =\
    \ v*c;\n    }\n    void subtract(Row& a, const Row& b, F c) const {\n        if\
    \ (c == F(0)) return;\n        for (int i = 0; i < n; ++i) a[i] = a[i]-c*b[i];\n\
    \    }\n    Row times(const Matrix& a, const Row& b) const {\n        Row x(n,F(0));\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\
    \ x[i] = x[i]+a[i][j]*b[j];\n        return x;\n    }\n    int nonzero(const Row&\
    \ a, int i) const {\n        while (i < n && a[i] == F(0)) ++i;\n        return\
    \ i;\n    }\n    void swap_pivot(Matrix& A, int t) {\n        if (t == r) return;\n\
    \        std::swap(A[r],A[t]);\n        factor = F(0)-factor;\n    }\n    // Given\
    \ x[t] != 0 in the zero tail, isolate x*y^T on row t.\n    void isolate(Matrix&\
    \ A, const Row& x, int t, int start) {\n        factor = factor*x[t];\n      \
    \  scale(A[t],x[t].inv());\n        for (int i = start; i < n; ++i) if (i != t)\
    \ subtract(A[i],A[t],x[i]);\n    }\n    void update(const Row& x, const Row& y)\
    \ {\n        const int a = nonzero(x,r), b = nonzero(y,r);\n        if (a < n)\
    \ {\n            isolate(L,x,a,0);\n            for (int i = 0; i < r; ++i) subtract(L[a],L[i],y[i]);\n\
    \            if (b < n) {\n                isolate(R,y,b,r);\n               \
    \ swap_pivot(L,a);\n                swap_pivot(R,b);\n                ++r;\n \
    \           }\n            return;\n        }\n        if (b < n) {\n        \
    \    isolate(R,y,b,0);\n            for (int i = 0; i < r; ++i) subtract(R[b],R[i],x[i]);\n\
    \            return;\n        }\n        // Both vectors are supported on the\
    \ leading identity block.\n        const int h = nonzero(x,0);\n        if (h\
    \ == n) return;\n        F d(1);\n        for (int i = 0; i < r; ++i) d = d+y[i]*x[i];\n\
    \        if (!(d == F(0))) {\n            // Left multiplication by I - x*y^T\
    \ / d restores the identity.\n            Row z(n,F(0));\n            for (int\
    \ i = 0; i < r; ++i) subtract(z,L[i],F(0)-y[i]);\n            const F inv = d.inv();\n\
    \            for (int i = 0; i < r; ++i) subtract(L[i],z,x[i]*inv);\n        \
    \    factor = factor*d;\n            return;\n        }\n        // Singular transition.\
    \ Conjugate the head so x becomes e_h.\n        // The modified diagonal entry\
    \ is then 1 + y^T*x = 0.\n        scale(L[h],x[h].inv());\n        scale(R[h],x[h]);\n\
    \        for (int i = 0; i < r; ++i) if (i != h) {\n            subtract(L[i],L[h],x[i]);\n\
    \            subtract(R[h],R[i],F(0)-x[i]);\n        }\n        for (int i = 0;\
    \ i < r; ++i) if (i != h) subtract(L[h],L[i],y[i]);\n        --r;\n        swap_pivot(L,h);\n\
    \        swap_pivot(R,h);\n    }\n\npublic:\n    explicit RankOneMatrix(int size)\
    \ : n(size) {\n        if (n < 0) throw std::invalid_argument(\"negative dimension\"\
    );\n        L.assign(n,Row(n,F(0)));\n        for (int i = 0; i < n; ++i) L[i][i]\
    \ = F(1);\n        R = L;\n    }\n    explicit RankOneMatrix(const Matrix& A)\
    \ : RankOneMatrix(checked(A.size())) {\n        for (const auto& row : A) check(row);\n\
    \        for (int i = 0; i < n; ++i) {\n            Row x(n,F(0));\n         \
    \   for (int t = 0; t < n; ++t) x[t] = L[t][i];\n            update(x,times(R,A[i]));\n\
    \        }\n    }\n    int rank() const { return r; }\n    F determinant() const\
    \ { return r == n ? factor : F(0); }\n    void add(int i, int j, F delta) {\n\
    \        check(i);\n        check(j);\n        if (delta == F(0)) return;\n  \
    \      Row x(n,F(0)), y(n,F(0));\n        for (int t = 0; t < n; ++t) {\n    \
    \        x[t] = L[t][i]*delta;\n            y[t] = R[t][j];\n        }\n     \
    \   update(x,y);\n    }\n    void add_outer(const Row& u, const Row& v) {\n  \
    \      check(u);\n        check(v);\n        update(times(L,u),times(R,v));\n\
    \    }\n    std::optional<Row> solve(const Row& b) const {\n        check(b);\n\
    \        const auto y = times(L,b);\n        if (nonzero(y,r) != n) return std::nullopt;\n\
    \        Row x(n,F(0));\n        for (int i = 0; i < r; ++i) subtract(x,R[i],F(0)-y[i]);\n\
    \        return x;\n    }\n    std::optional<Row> kernel_vector() const {\n  \
    \      if (r == n) return std::nullopt;\n        return R[r];\n    }\n    std::optional<F>\
    \ inverse_entry(int i, int j) const {\n        check(i);\n        check(j);\n\
    \        if (r != n) return std::nullopt;\n        F value(0);\n        for (int\
    \ t = 0; t < n; ++t) value = value+R[t][i]*L[t][j];\n        return value;\n \
    \   }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/RankOneMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Over a commutative field F. The characteristic may be two.\n// Invariants:\
    \ L A R^T = diag(I_rank, 0), factor = 1 / (det L det R).\ntemplate<class F>\n\
    class RankOneMatrix {\n    static_assert(!std::is_same_v<F, bool>, \"use an exact\
    \ field type, not bool\");\npublic:\n    using Row = std::vector<F>;\n    using\
    \ Matrix = std::vector<Row>;\n\nprivate:\n    int n, r = 0;\n    Matrix L, R;\n\
    \    F factor = F(1);\n\n    static int checked(std::size_t z) {\n        if (z\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    matrix dimension too large\");\n        return static_cast<int>(z);\n    }\n \
    \   void check(int i) const {\n        if (i < 0 || i >= n) throw std::out_of_range(\"\
    matrix index\");\n    }\n    void check(const Row& v) const {\n        if (v.size()\
    \ != std::size_t(n)) throw std::invalid_argument(\"matrix dimension mismatch\"\
    );\n    }\n    static void scale(Row& a, F c) {\n        for (auto& v : a) v =\
    \ v*c;\n    }\n    void subtract(Row& a, const Row& b, F c) const {\n        if\
    \ (c == F(0)) return;\n        for (int i = 0; i < n; ++i) a[i] = a[i]-c*b[i];\n\
    \    }\n    Row times(const Matrix& a, const Row& b) const {\n        Row x(n,F(0));\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\
    \ x[i] = x[i]+a[i][j]*b[j];\n        return x;\n    }\n    int nonzero(const Row&\
    \ a, int i) const {\n        while (i < n && a[i] == F(0)) ++i;\n        return\
    \ i;\n    }\n    void swap_pivot(Matrix& A, int t) {\n        if (t == r) return;\n\
    \        std::swap(A[r],A[t]);\n        factor = F(0)-factor;\n    }\n    // Given\
    \ x[t] != 0 in the zero tail, isolate x*y^T on row t.\n    void isolate(Matrix&\
    \ A, const Row& x, int t, int start) {\n        factor = factor*x[t];\n      \
    \  scale(A[t],x[t].inv());\n        for (int i = start; i < n; ++i) if (i != t)\
    \ subtract(A[i],A[t],x[i]);\n    }\n    void update(const Row& x, const Row& y)\
    \ {\n        const int a = nonzero(x,r), b = nonzero(y,r);\n        if (a < n)\
    \ {\n            isolate(L,x,a,0);\n            for (int i = 0; i < r; ++i) subtract(L[a],L[i],y[i]);\n\
    \            if (b < n) {\n                isolate(R,y,b,r);\n               \
    \ swap_pivot(L,a);\n                swap_pivot(R,b);\n                ++r;\n \
    \           }\n            return;\n        }\n        if (b < n) {\n        \
    \    isolate(R,y,b,0);\n            for (int i = 0; i < r; ++i) subtract(R[b],R[i],x[i]);\n\
    \            return;\n        }\n        // Both vectors are supported on the\
    \ leading identity block.\n        const int h = nonzero(x,0);\n        if (h\
    \ == n) return;\n        F d(1);\n        for (int i = 0; i < r; ++i) d = d+y[i]*x[i];\n\
    \        if (!(d == F(0))) {\n            // Left multiplication by I - x*y^T\
    \ / d restores the identity.\n            Row z(n,F(0));\n            for (int\
    \ i = 0; i < r; ++i) subtract(z,L[i],F(0)-y[i]);\n            const F inv = d.inv();\n\
    \            for (int i = 0; i < r; ++i) subtract(L[i],z,x[i]*inv);\n        \
    \    factor = factor*d;\n            return;\n        }\n        // Singular transition.\
    \ Conjugate the head so x becomes e_h.\n        // The modified diagonal entry\
    \ is then 1 + y^T*x = 0.\n        scale(L[h],x[h].inv());\n        scale(R[h],x[h]);\n\
    \        for (int i = 0; i < r; ++i) if (i != h) {\n            subtract(L[i],L[h],x[i]);\n\
    \            subtract(R[h],R[i],F(0)-x[i]);\n        }\n        for (int i = 0;\
    \ i < r; ++i) if (i != h) subtract(L[h],L[i],y[i]);\n        --r;\n        swap_pivot(L,h);\n\
    \        swap_pivot(R,h);\n    }\n\npublic:\n    explicit RankOneMatrix(int size)\
    \ : n(size) {\n        if (n < 0) throw std::invalid_argument(\"negative dimension\"\
    );\n        L.assign(n,Row(n,F(0)));\n        for (int i = 0; i < n; ++i) L[i][i]\
    \ = F(1);\n        R = L;\n    }\n    explicit RankOneMatrix(const Matrix& A)\
    \ : RankOneMatrix(checked(A.size())) {\n        for (const auto& row : A) check(row);\n\
    \        for (int i = 0; i < n; ++i) {\n            Row x(n,F(0));\n         \
    \   for (int t = 0; t < n; ++t) x[t] = L[t][i];\n            update(x,times(R,A[i]));\n\
    \        }\n    }\n    int rank() const { return r; }\n    F determinant() const\
    \ { return r == n ? factor : F(0); }\n    void add(int i, int j, F delta) {\n\
    \        check(i);\n        check(j);\n        if (delta == F(0)) return;\n  \
    \      Row x(n,F(0)), y(n,F(0));\n        for (int t = 0; t < n; ++t) {\n    \
    \        x[t] = L[t][i]*delta;\n            y[t] = R[t][j];\n        }\n     \
    \   update(x,y);\n    }\n    void add_outer(const Row& u, const Row& v) {\n  \
    \      check(u);\n        check(v);\n        update(times(L,u),times(R,v));\n\
    \    }\n    std::optional<Row> solve(const Row& b) const {\n        check(b);\n\
    \        const auto y = times(L,b);\n        if (nonzero(y,r) != n) return std::nullopt;\n\
    \        Row x(n,F(0));\n        for (int i = 0; i < r; ++i) subtract(x,R[i],F(0)-y[i]);\n\
    \        return x;\n    }\n    std::optional<Row> kernel_vector() const {\n  \
    \      if (r == n) return std::nullopt;\n        return R[r];\n    }\n    std::optional<F>\
    \ inverse_entry(int i, int j) const {\n        check(i);\n        check(j);\n\
    \        if (r != n) return std::nullopt;\n        F value(0);\n        for (int\
    \ t = 0; t < n; ++t) value = value+R[t][i]*L[t][j];\n        return value;\n \
    \   }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/RankOneMatrix.hpp
  requiredBy:
  - tests/rank_one_matrix.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
documentation_of: fast/linear-algebra/RankOneMatrix.hpp
layout: document
title: "\u30E9\u30F3\u30AF 1 \u66F4\u65B0\u4ED8\u304D\u884C\u5217\u306E\u968E\u6570\
  \u30FB\u884C\u5217\u5F0F\u30FB\u9023\u7ACB\u65B9\u7A0B\u5F0F"
---

体上の固定サイズの正方行列に対し、点加算や `A += u v^T` を繰り返しながら、
階数と行列式を取得します。行列が特異になっても更新を続けられ、
連立方程式の解や零空間の非零ベクトルも求められます。

## API

ヘッダー: `fast/linear-algebra/RankOneMatrix.hpp`
型: `eez::fast::RankOneMatrix<F>`

- `RankOneMatrix<F>(n)`: n×n の零行列を作ります。
- `RankOneMatrix<F>(A)`: 一般の正方行列 `Matrix = std::vector<Row>` から構築します。
  `Row = std::vector<F>` です。0×0 の行列式は 1 です。
- `add(i,j,delta)`: 0 始まりの成分 `A[i][j]` に `delta` を加えます。
- `add_outer(u,v)`: `A += u v^T`。u、v は長さ n の `Row` です。
- `rank() -> int` / `determinant() -> F`: 現在の階数と行列式です。
- `solve(b) -> std::optional<Row>`: 方程式 `Ax=b` の解を 1 個返します。
  特異でも解があれば返します。解がなければ `nullopt` です。
- `kernel_vector() -> std::optional<Row>`: `Ax=0` を満たす非零ベクトルを 1 個返します。
  正則なら `nullopt` です。
- `inverse_entry(i,j) -> std::optional<F>`: 逆行列の 1 成分を返します。
  特異なら `nullopt` です。

`F` は可換な体の型で、`F(0)`、`F(1)`、厳密な `==`、加算・減算・乗算、
非零元に対する `.inv()` に対応する必要があります。標数 2 の体も使えます。
`bool`、合成数を法にする整数環、浮動小数点で代用する型は対象外です。
演算結果が正確で、更新中の演算や値のコピー・代入が例外を投げないことを前提にします。
範囲外の添字は `std::out_of_range`、負の大きさ・行列やベクトルの次元違いは
`std::invalid_argument`、内部添字に収まらない次元は `std::length_error` です。

## 使用例

```cpp
#include "fast/linear-algebra/RankOneMatrix.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>

int main() {
    using F = eez::daily::ntt998::mint;
    using M = eez::fast::RankOneMatrix<F>;
    M a(2);
    a.add(0, 0, F(1));
    a.add(1, 1, F(3));
    assert(a.determinant() == F(3));

    a.add_outer({F(1), F(1)}, {F(0), F(-3)});
    assert(a.rank() == 1 && a.kernel_vector());
    assert(a.solve({F(2), F(0)}) && !a.solve({F(2), F(1)}));

    a.add(1, 1, F(3));
    assert(a.rank() == 2 && a.inverse_entry(0, 1) == F(1));
}
```

## 仕組みと計算量

可逆な変換行列 L、R を使い、`L A R^T = diag(I_r,0)` を保ちます。
`1/(det(L)det(R))` も別に更新するので、正則時はこの値が行列式になります。
更新ベクトルを `x=Lu`、`y=Rv` に移し、正規形に `xy^T` を加えます。

- x または y の零ブロック側に非零成分があれば、その成分をピボットにして
  追加分を分離します。両方に非零成分がある場合は階数が 1 上がります。
- どちらも恒等ブロック側だけなら、`d=1+y^T x` を調べます。
  `d != 0` なら左から `I−xy^T/d` を掛けて恒等ブロックを戻します。
  `d == 0` なら左右を相似に変形して x を単位ベクトルに移し、
  該当行を消去して階数を 1 下げます。

解は `L b` を作り零ブロックの条件を調べ、成立するなら `R^T` で元の座標に戻して得ます。
逆行列の 1 成分は、正則時に `A^{-1} = R^T L` の内積を 1 つ求めます。

| 操作 | 体の演算回数 |
| --- | --- |
| 零行列から構築 | `O(n²)` |
| 一般の行列から構築 | `O(n³)` |
| 点加算・外積加算・連立方程式 | `O(n²)` |
| 非零核ベクトル・逆行列の 1 成分 | `O(n)` |
| 階数・行列式 | `O(1)` |

保持領域は `O(n²)` です。
[Library Checker: Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det)
のアダプターは構築直後の行列式だけを検証します。
更新、階数、連立方程式、零空間、逆行列は別の比較テストで検証します。

## ローカル計測

剰余 998244353、Linux 上の GCC C++20 `-O3 -mno-avx -mno-avx2`、
3 回の中央値です。

| 条件 | 更新＋行列式 | 比較 |
| --- | ---: | --- |
| n=128、無作為な外積更新 400 回 | 約 0.106 秒 | 毎回消去し直す方法は約 1.918 秒、事前構築は約 0.012 秒 |
| n=384、無作為な点更新 500 回 | 約 0.699 秒 | ピーク RSS 約 4.75 MiB |
| n=384、行の消去と復元を交互に 500 回 | 約 0.500 秒 | ピーク RSS 約 4.75 MiB |

実測は入力や体の演算コストに依存します。
