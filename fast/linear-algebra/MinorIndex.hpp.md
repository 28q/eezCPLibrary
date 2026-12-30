---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: fast/graph/EulerCompletion.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u6709\u5411\u30AA\u30A4\u30E9\u30FC\u8DEF\u306E\
      \u88DC\u5B8C\u6570"
  - icon: ':heavy_check_mark:'
    path: fast/graph/ForestPartition.hpp
    title: "\u6839\u4ED8\u304D\u5168\u57DF\u68EE\u306E\u91CD\u307F\u7A4D\u548C\uFF08\
      \u6307\u5B9A\u8FBA\u306E\u5FC5\u9808\u30FB\u7981\u6B62\u30FB\u91CD\u307F\u7F6E\
      \u63DB\uFF09"
  - icon: ':warning:'
    path: tests/euler_completion.cpp
    title: tests/euler_completion.cpp
  - icon: ':warning:'
    path: tests/forest_partition.cpp
    title: tests/forest_partition.cpp
  - icon: ':warning:'
    path: tests/minor_index.cpp
    title: tests/minor_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-adjugate-matrix.test.cpp
    title: verify/verify-yosupo-math/yosupo-adjugate-matrix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/MinorIndex.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/MinorIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html\n\
    #include <climits>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static rectangular\
    \ matrix over an exact field. Deletes and additive edits\n// describe independent\
    \ queries in ORIGINAL coordinates, not accumulated edits.\ntemplate<class F>\n\
    class MinorIndex {\n    static_assert(!std::is_same_v<F,bool>, \"use a field type,\
    \ not bool\");\npublic:\n    using Row = std::vector<F>;\n    using Matrix = std::vector<Row>;\n\
    \    struct Edit { int row, col; F delta; };\n\nprivate:\n    // P A C = [ I B\
    \ ; 0 0 ], with C gathering pivot columns then free columns.\n    // Q = C [ I\
    \ -B ; 0 I ]. factor = 1/(det(P) det(Q)).\n    int n_, m_, r_ = 0;\n    Matrix\
    \ p_, reduced_;\n    std::vector<int> pivot_, free_;\n    F factor_ = F(1);\n\n\
    \    static int size_of(std::size_t n) {\n        if (n > INT_MAX/4) throw std::length_error(\"\
    MinorIndex dimension\");\n        return int(n);\n    }\n    static void check(int\
    \ x, int n) {\n        if (x < 0 || x >= n) throw std::out_of_range(\"MinorIndex\
    \ coordinate\");\n    }\n    static int parity(const std::vector<int>& ids, int\
    \ n) {\n        int last = -1, odd = 0;\n        for (int x : ids) {\n       \
    \     check(x,n);\n            if (x <= last) throw std::invalid_argument(\"MinorIndex\
    \ order\");\n            odd ^= x & 1;\n            last = x;\n        }\n   \
    \     return odd ^ ((int(ids.size()) >> 1) & 1); // sum(ids) + binomial(size,2)\n\
    \    }\n    F tail(int i, int h) const {\n        int row = pivot_[i], col = free_[h];\n\
    \        return row < 0 ? F(i == col ? 1 : 0) : F(0)-reduced_[row][col];\n   \
    \ }\n    static F determinant(Matrix& a) {\n        F value(1);\n        int n\
    \ = int(a.size());\n        for (int j=0; j<n; ++j) {\n            int p = j;\n\
    \            while (p<n && a[p][j] == F(0)) ++p;\n            if (p == n) return\
    \ F(0);\n            if (p != j) {\n                std::swap(a[j],a[p]);\n  \
    \              value = F(0)-value;\n            }\n            value = value*a[j][j];\n\
    \            F inv = a[j][j].inv();\n            for (int i=j+1; i<n; ++i) if\
    \ (!(a[i][j] == F(0))) {\n                F t = a[i][j]*inv;\n               \
    \ for (int k=j+1; k<n; ++k) a[i][k] = a[i][k]-t*a[j][k];\n            }\n    \
    \    }\n        return value;\n    }\n\npublic:\n    MinorIndex(int cols, Matrix\
    \ a)\n        : n_(size_of(a.size())), m_(cols), reduced_(std::move(a)) {\n  \
    \      if (m_ < 0) throw std::invalid_argument(\"MinorIndex columns\");\n    \
    \    size_of(m_);\n        for (const auto& row : reduced_)\n            if (row.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"MinorIndex shape\");\n   \
    \     pivot_.assign(m_,-1);\n        p_.resize(n_);\n        for (int i=0; i<n_;\
    \ ++i) {\n            p_[i].assign(n_,F(0));\n            p_[i][i] = F(1);\n \
    \       }\n        for (int j=0; j<m_; ++j) {\n            int r = r_, u = r;\n\
    \            while (u<n_ && reduced_[u][j] == F(0)) ++u;\n            if (u ==\
    \ n_) {\n                free_.push_back(j);\n                continue;\n    \
    \        }\n            // The new pivot passes j-r free columns when brought\
    \ to position r.\n            if (((j-r)&1) != (u!=r)) factor_ = F(0)-factor_;\n\
    \            if (u != r) {\n                std::swap(reduced_[r],reduced_[u]);\n\
    \                std::swap(p_[r],p_[u]);\n            }\n            auto& w =\
    \ reduced_[r];\n            factor_ = factor_*w[j];\n            F inv = w[j].inv();\n\
    \            for (int k=j; k<m_; ++k) w[k] = w[k]*inv;\n            for (auto&\
    \ x : p_[r]) x = x*inv;\n            for (int i=0; i<n_; ++i) if (i!=r) {\n  \
    \              auto& v = reduced_[i];\n                F t = v[j];\n         \
    \       if (t == F(0)) continue;\n                for (int k=j; k<m_; ++k) v[k]\
    \ = v[k]-t*w[k];\n                for (int k=0; k<n_; ++k) p_[i][k] = p_[i][k]-t*p_[r][k];\n\
    \            }\n            pivot_[j] = r_++;\n        }\n    }\n\n    int rows()\
    \ const { return n_; }\n    int cols() const { return m_; }\n    int rank() const\
    \ { return r_; }\n\n    // Entry of the adjugate (= cofactor of row j, column\
    \ i).\n    F adjugate(int i, int j) const {\n        if (n_ != m_) throw std::invalid_argument(\"\
    MinorIndex not square\");\n        check(i,n_);\n        check(j,n_);\n      \
    \  if (r_ == n_) return factor_*p_[pivot_[i]][j];\n        if (r_ == n_-1) return\
    \ factor_*tail(i,0)*p_[r_][j];\n        return F(0);\n    }\n\n    // Delete strictly\
    \ increasing X and Y, keeping the remaining index order.\n    F minor(const std::vector<int>&\
    \ X, const std::vector<int>& Y,\n            const std::vector<Edit>& edits =\
    \ {}) const {\n        int odd = parity(X,n_) ^ parity(Y,m_);\n        int a =\
    \ int(X.size()), b = int(Y.size()), k = size_of(edits.size());\n        if (n_-a\
    \ != m_-b) throw std::invalid_argument(\"MinorIndex not square\");\n        for\
    \ (const auto& e : edits) {\n            check(e.row,n_);\n            check(e.col,m_);\n\
    \        }\n        odd ^= (a+b) & m_ & 1;\n        if (n_-r_ > a+k) return F(0);\n\
    \        // Border [ A E_X U ; -E_Y^T 0 0 ; -V 0 I ] with U*V the sparse edits.\n\
    \        // The first r identity pivots leave a small Schur complement.\n    \
    \    int h = n_-r_, w = m_-r_, s = h+b+k;\n        Matrix z(s,Row(s,F(0)));\n\
    \        for (int i=0; i<b+k; ++i) {\n            int y = i<b ? Y[i] : edits[i-b].col;\n\
    \            for (int j=0; j<w; ++j) z[h+i][j] = F(0)-tail(y,j);\n        }\n\
    \        for (int j=0; j<a+k; ++j) {\n            int x = j<a ? X[j] : edits[j-a].row;\n\
    \            F d = j<a ? F(1) : edits[j-a].delta;\n            for (int i=0; i<h;\
    \ ++i) z[i][w+j] = p_[r_+i][x]*d;\n            for (int i=0; i<b+k; ++i) {\n \
    \               int y = i<b ? Y[i] : edits[i-b].col;\n                if (pivot_[y]\
    \ >= 0) z[h+i][w+j] = p_[pivot_[y]][x]*d;\n            }\n            if (j>=a)\
    \ z[h+b+j-a][w+j] = z[h+b+j-a][w+j]+F(1);\n        }\n        F result = factor_*determinant(z);\n\
    \        return odd ? F(0)-result : result;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/MinorIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html\n\
    #include <climits>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static rectangular\
    \ matrix over an exact field. Deletes and additive edits\n// describe independent\
    \ queries in ORIGINAL coordinates, not accumulated edits.\ntemplate<class F>\n\
    class MinorIndex {\n    static_assert(!std::is_same_v<F,bool>, \"use a field type,\
    \ not bool\");\npublic:\n    using Row = std::vector<F>;\n    using Matrix = std::vector<Row>;\n\
    \    struct Edit { int row, col; F delta; };\n\nprivate:\n    // P A C = [ I B\
    \ ; 0 0 ], with C gathering pivot columns then free columns.\n    // Q = C [ I\
    \ -B ; 0 I ]. factor = 1/(det(P) det(Q)).\n    int n_, m_, r_ = 0;\n    Matrix\
    \ p_, reduced_;\n    std::vector<int> pivot_, free_;\n    F factor_ = F(1);\n\n\
    \    static int size_of(std::size_t n) {\n        if (n > INT_MAX/4) throw std::length_error(\"\
    MinorIndex dimension\");\n        return int(n);\n    }\n    static void check(int\
    \ x, int n) {\n        if (x < 0 || x >= n) throw std::out_of_range(\"MinorIndex\
    \ coordinate\");\n    }\n    static int parity(const std::vector<int>& ids, int\
    \ n) {\n        int last = -1, odd = 0;\n        for (int x : ids) {\n       \
    \     check(x,n);\n            if (x <= last) throw std::invalid_argument(\"MinorIndex\
    \ order\");\n            odd ^= x & 1;\n            last = x;\n        }\n   \
    \     return odd ^ ((int(ids.size()) >> 1) & 1); // sum(ids) + binomial(size,2)\n\
    \    }\n    F tail(int i, int h) const {\n        int row = pivot_[i], col = free_[h];\n\
    \        return row < 0 ? F(i == col ? 1 : 0) : F(0)-reduced_[row][col];\n   \
    \ }\n    static F determinant(Matrix& a) {\n        F value(1);\n        int n\
    \ = int(a.size());\n        for (int j=0; j<n; ++j) {\n            int p = j;\n\
    \            while (p<n && a[p][j] == F(0)) ++p;\n            if (p == n) return\
    \ F(0);\n            if (p != j) {\n                std::swap(a[j],a[p]);\n  \
    \              value = F(0)-value;\n            }\n            value = value*a[j][j];\n\
    \            F inv = a[j][j].inv();\n            for (int i=j+1; i<n; ++i) if\
    \ (!(a[i][j] == F(0))) {\n                F t = a[i][j]*inv;\n               \
    \ for (int k=j+1; k<n; ++k) a[i][k] = a[i][k]-t*a[j][k];\n            }\n    \
    \    }\n        return value;\n    }\n\npublic:\n    MinorIndex(int cols, Matrix\
    \ a)\n        : n_(size_of(a.size())), m_(cols), reduced_(std::move(a)) {\n  \
    \      if (m_ < 0) throw std::invalid_argument(\"MinorIndex columns\");\n    \
    \    size_of(m_);\n        for (const auto& row : reduced_)\n            if (row.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"MinorIndex shape\");\n   \
    \     pivot_.assign(m_,-1);\n        p_.resize(n_);\n        for (int i=0; i<n_;\
    \ ++i) {\n            p_[i].assign(n_,F(0));\n            p_[i][i] = F(1);\n \
    \       }\n        for (int j=0; j<m_; ++j) {\n            int r = r_, u = r;\n\
    \            while (u<n_ && reduced_[u][j] == F(0)) ++u;\n            if (u ==\
    \ n_) {\n                free_.push_back(j);\n                continue;\n    \
    \        }\n            // The new pivot passes j-r free columns when brought\
    \ to position r.\n            if (((j-r)&1) != (u!=r)) factor_ = F(0)-factor_;\n\
    \            if (u != r) {\n                std::swap(reduced_[r],reduced_[u]);\n\
    \                std::swap(p_[r],p_[u]);\n            }\n            auto& w =\
    \ reduced_[r];\n            factor_ = factor_*w[j];\n            F inv = w[j].inv();\n\
    \            for (int k=j; k<m_; ++k) w[k] = w[k]*inv;\n            for (auto&\
    \ x : p_[r]) x = x*inv;\n            for (int i=0; i<n_; ++i) if (i!=r) {\n  \
    \              auto& v = reduced_[i];\n                F t = v[j];\n         \
    \       if (t == F(0)) continue;\n                for (int k=j; k<m_; ++k) v[k]\
    \ = v[k]-t*w[k];\n                for (int k=0; k<n_; ++k) p_[i][k] = p_[i][k]-t*p_[r][k];\n\
    \            }\n            pivot_[j] = r_++;\n        }\n    }\n\n    int rows()\
    \ const { return n_; }\n    int cols() const { return m_; }\n    int rank() const\
    \ { return r_; }\n\n    // Entry of the adjugate (= cofactor of row j, column\
    \ i).\n    F adjugate(int i, int j) const {\n        if (n_ != m_) throw std::invalid_argument(\"\
    MinorIndex not square\");\n        check(i,n_);\n        check(j,n_);\n      \
    \  if (r_ == n_) return factor_*p_[pivot_[i]][j];\n        if (r_ == n_-1) return\
    \ factor_*tail(i,0)*p_[r_][j];\n        return F(0);\n    }\n\n    // Delete strictly\
    \ increasing X and Y, keeping the remaining index order.\n    F minor(const std::vector<int>&\
    \ X, const std::vector<int>& Y,\n            const std::vector<Edit>& edits =\
    \ {}) const {\n        int odd = parity(X,n_) ^ parity(Y,m_);\n        int a =\
    \ int(X.size()), b = int(Y.size()), k = size_of(edits.size());\n        if (n_-a\
    \ != m_-b) throw std::invalid_argument(\"MinorIndex not square\");\n        for\
    \ (const auto& e : edits) {\n            check(e.row,n_);\n            check(e.col,m_);\n\
    \        }\n        odd ^= (a+b) & m_ & 1;\n        if (n_-r_ > a+k) return F(0);\n\
    \        // Border [ A E_X U ; -E_Y^T 0 0 ; -V 0 I ] with U*V the sparse edits.\n\
    \        // The first r identity pivots leave a small Schur complement.\n    \
    \    int h = n_-r_, w = m_-r_, s = h+b+k;\n        Matrix z(s,Row(s,F(0)));\n\
    \        for (int i=0; i<b+k; ++i) {\n            int y = i<b ? Y[i] : edits[i-b].col;\n\
    \            for (int j=0; j<w; ++j) z[h+i][j] = F(0)-tail(y,j);\n        }\n\
    \        for (int j=0; j<a+k; ++j) {\n            int x = j<a ? X[j] : edits[j-a].row;\n\
    \            F d = j<a ? F(1) : edits[j-a].delta;\n            for (int i=0; i<h;\
    \ ++i) z[i][w+j] = p_[r_+i][x]*d;\n            for (int i=0; i<b+k; ++i) {\n \
    \               int y = i<b ? Y[i] : edits[i-b].col;\n                if (pivot_[y]\
    \ >= 0) z[h+i][w+j] = p_[pivot_[y]][x]*d;\n            }\n            if (j>=a)\
    \ z[h+b+j-a][w+j] = z[h+b+j-a][w+j]+F(1);\n        }\n        F result = factor_*determinant(z);\n\
    \        return odd ? F(0)-result : result;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/MinorIndex.hpp
  requiredBy:
  - fast/graph/EulerCompletion.hpp
  - fast/graph/ForestPartition.hpp
  - tests/euler_completion.cpp
  - tests/forest_partition.cpp
  - tests/minor_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
  - verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
  - verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
  - verify/verify-yosupo-math/yosupo-adjugate-matrix.test.cpp
documentation_of: fast/linear-algebra/MinorIndex.hpp
layout: document
title: "\u884C\u30FB\u5217\u524A\u9664\u307E\u305F\u306F\u6210\u5206\u52A0\u7B97\u5F8C\
  \u306E\u5C0F\u884C\u5217\u5F0F\u30FB\u4F59\u56E0\u5B50"
---

一定の長方形行列を前処理し、少数の行・列を除いたり成分を加算したときの行列式を繰り返し求める。元の行列は特異でもよい。問い合わせは互いに独立で、[ランク 1 更新付き行列](https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html) と異なり変更は蓄積しない。

## API

`eez::fast::MinorIndex<F>`。厳密な体の値型を用い、`F(0)`、`F(1)`、等値・加減乗算・非零元の `.inv()` を実装する。浮動小数点や一般の合成数法ではなく、全中間値を正確に表せる型（素数法など）を使う。`bool` は不可。

- `MinorIndex(cols, A)`: `A` は `Matrix=std::vector<std::vector<F>>`。空の行列にも列数を明示する。
- `rows()`, `cols()`, `rank()`: 行数・列数・元の行列の階数。
- `minor(X,Y,edits={})`: 元の 0-index の行集合 `X` と列集合 `Y` を削除。どちらも重複なしの昇順リスト。残る行・列の順序を変えず、正方ならその行列式を返す。各 `Edit{row,col,delta}` は元の座標に加算。重複は加算し、削除座標への加算は結果に影響しない。全削除後の 0×0 は 1。
- `adjugate(i,j)`: 元の正方行列の随伴行列の成分。元の **行 j・列 i** を削除した小行列式に符号 $$(-1)^{i+j}$$ を掛けた値。特異でも定義される。
- 行数・列数・編集数の上限は各 `INT_MAX/4`。実際の上限は二次メモリで決まる。範囲外座標は `std::out_of_range`、上限超過は `std::length_error`、行長や削除集合の順序、求める行列が正方でない場合は `std::invalid_argument`。

```cpp
#include "fast/linear-algebra/MinorIndex.hpp"
#include "fast/math/modint998.hpp"
#include <cassert>
int main() {
    using Index = eez::fast::MinorIndex<modint998>;
    Index a(3, Index::Matrix{ {1,2,3}, {1,2,3} });
    // 列 2 を除いた正方行列は特異だが、行 1・列 1 の加算で可逆になる。
    assert(a.rank() == 1 && a.minor({}, {2}) == modint998(0));
    assert(a.minor({}, {2}, { {1,1,1} }) == modint998(1));
}
```

## 仕組み

$$n\times m$$ の元の行列を $$A$$、階数を $$r$$ とする。行基本変形 $$P$$ と列操作 $$Q$$ で $$PAQ=\operatorname{diag}(I_r,0)$$ にする。実装上はピボット列を集める置換 $$C$$ と、非ピボット列の上部 $$B$$ を打ち消す単位三角変形を用い、$$Q=C\begin{pmatrix}I&-B\\0&I\end{pmatrix}$$ の末尾列の成分を必要になった箇所だけ求める。$$P$$ と $$(\det P\det Q)^{-1}$$ を記録する。

削除数を $$a=\lvert X\rvert, b=\lvert Y\rvert$$、加算の数を $$e$$ とする。編集を $$UV$$ と表す（各編集につき $$U$$ の列は値付きの行単位ベクトル、$$V$$ の行は列単位ベクトル）。次の正方な拡大行列を考える。

$$
  \begin{pmatrix}
   A & E_X & U \\
   -E_Y^{\mathsf T} & 0 & 0 \\
   -V & 0 & I_e
  \end{pmatrix}.
$$

末尾 $$I_e$$ を消去すると元の部分は $$A+UV$$。$$E_X$$ は削除行、$$E_Y$$ は削除列の単位ベクトルを並べたもの。これらの 1 と −1 に沿う Laplace 展開だけが残り、求める小行列式になる。符号は $$(-1)^{p_X+p_Y+(a+b)m}$$。ここで $$p_X=\sum X+a(a-1)/2$$、$$p_Y=\sum Y+b(b-1)/2$$ は削除対象を先頭へ動かす置換の偶奇。実際、残す行列のサイズを $$D=n-a=m-b$$ とすると、行順を（残す、削除、境界）に、列順を（残す、境界、削除）にする追加の移動と負の選択行の符号は $$(a+b)D+ab+b$$。これは $$(a+b)m$$ と同じ偶奇。

逆に拡大行列へ先に保存済みの $$P,Q$$ を作用させると、先頭 $$r$$ 個の単位ピボットを除いた Schur 補行列に帰着する。この操作は元の行列が特異でも可能。補行列の辺長は $$s=n-r+b+e=m-r+a+e$$。$$n-r>a+e$$ なら零ブロックを補う列が足りないため結果は 0、そうでなければ $$s\le a+b+2e$$ であり、小さい補行列だけを構築・消去すればよい。

正方の随伴行列は、フルランクなら $$\det(A)QP$$、階数が一つ不足なら変形後の随伴行列の唯一の非零成分（末尾対角要素 1）を左右から変換するので保存した二成分の積と符号で求まる。階数が二つ以上不足なら全成分 0。

## 計算量と実測

前処理 $$O((n+1)(n+m+1)(r+1))$$、保存 $$O(n^2+nm+n+m+1)$$、随伴行列の各成分は $$O(1)$$。削除行数・削除列数・編集数の和を $$k$$ として、問い合わせ $$O((k+1)^3)$$、作業領域 $$O((k+1)^2)$$。体演算を定数とする。

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、素数 998244353、3 試行中央値。500×500 の dense 行列で 3 行・3 列削除＋4 加算を行う独立 30 問は、索引構築 1.23 秒＋問い合わせ計 9.37 ms、毎回消去 9.78 秒。一問だけなら構築 1.30 秒に対し直接消去 0.319 秒で直接法が有利。350 行・350 列を落とす 5 問も、構築を除いてなお索引 0.585 秒、残る 150×150 を直接消去 0.0475 秒。小さな境界が前提である。

階数 495 の 500×500 を 5 成分で可逆にする独立 20 問は、索引 1.14 秒＋1.16 ms、直接 6.68 秒。500×509 の独立 20 問では 1.18 秒＋2.80 ms、直接 6.39 秒。全種合計 258 問を独立消去と照合した。500×500 の随伴行列は構築後 250,000 成分を約 1.04 ms で走査し、36 成分を直接余因子と照合した（ピーク RSS 約 5.4 MiB、出力 I/O は含まない）。

[Library Checker: Adjugate Matrix](https://judge.yosupo.jp/problem/adjugate_matrix) の 44 公式ケースをローカルで確認。公式問題が検証するのは正方行列の随伴行列のみで、長方形・一般の削除と編集は独立テストで確認する。
