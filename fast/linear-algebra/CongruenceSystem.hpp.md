---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/congruence_system.cpp
    title: tests/congruence_system.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
    title: verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CongruenceSystem.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/CongruenceSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Integer linear systems A x = b modulo M, with arbitrary positive M.\n\
    // Keep U A V = D diagonal, not necessarily in Smith divisibility order.\n// All\
    \ row and column operations are unimodular; no factorization is needed.\nclass\
    \ CongruenceSystem {\n    using I = long long;\n    using Wide = __int128_t;\n\
    \    using Row = std::vector<I>;\n    using Matrix = std::vector<Row>;\n    struct\
    \ Triple { I gcd,u,v; };\n    struct Pivot { I g,inv; };\n    I mod_, det_;\n\
    \    int n_, m_;\n    Matrix u_, vt_;\n    std::vector<Pivot> diag_;\n\n    static\
    \ Triple bezout(I a,I b) {\n        Wide s = 1, t = 0, u = 0, v = 1;\n       \
    \ while (b) {\n            I q = a/b;\n            a = std::exchange(b,a%b);\n\
    \            s = std::exchange(u,s-q*u);\n            t = std::exchange(v,t-q*v);\n\
    \        }\n        return {a,I(s),I(t)};\n    }\n    I reduce(Wide x) const {\n\
    \        I r = mod_ <= std::numeric_limits<int>::max() ? I(x)%mod_ : I(x%mod_);\n\
    \        return r < 0 ? r+mod_ : r;\n    }\n    Pivot info(I a) const {\n    \
    \    auto [g,u,v] = bezout(a,mod_);\n        return {g,reduce(u)};\n    }\n  \
    \  I quotient(I b,Pivot a) const {\n        // gcd divides b; inv * pivot = gcd\
    \ (mod M).\n        return reduce(Wide(b/a.g)*a.inv);\n    }\n    void subtract(Row&\
    \ target,const Row& pivot,I q,int start = 0) const {\n        for (int j = start;\
    \ j < int(target.size()); ++j)\n            target[j] = reduce(target[j]-Wide(q)*pivot[j]);\n\
    \    }\n    struct PairOp { I u,v,s,t; };\n    static PairOp gcd_op(I a,I b) {\n\
    \        auto [d,u,v] = bezout(a,b);\n        return {u,v,-b/d,a/d}; // determinant\
    \ 1\n    }\n    void transform(I& a,I& b,PairOp f) const {\n        I x = reduce(Wide(f.u)*a+Wide(f.v)*b);\n\
    \        b = reduce(Wide(f.s)*a+Wide(f.t)*b);\n        a = x;\n    }\n    void\
    \ transform(Row& a,Row& b,PairOp f,int start = 0) const {\n        for (int j\
    \ = start; j < int(a.size()); ++j) transform(a[j],b[j],f);\n    }\n    void negate_det()\
    \ {\n        if (det_) det_ = mod_-det_;\n    }\n\n    void diagonalize(Matrix&\
    \ a) {\n        for (int k = 0; k < int(diag_.size()); ++k) {\n            int\
    \ x = k, y = k;\n            while (x < n_) {\n                for (y = k; y <\
    \ m_ && !a[x][y]; ++y) {}\n                if (y < m_) break;\n              \
    \  ++x;\n            }\n            if (x == n_) {\n                det_ = 0;\n\
    \                break;\n            }\n            if (x != k) {\n          \
    \      std::swap(a[k],a[x]);\n                std::swap(u_[k],u_[x]);\n      \
    \          negate_det();\n            }\n            if (y != k) {\n         \
    \       for (int i = k; i < n_; ++i) std::swap(a[i][k],a[i][y]);\n           \
    \     std::swap(vt_[k],vt_[y]);\n                negate_det();\n            }\n\
    \            Pivot p = info(a[k][k]);\n            while (true) {\n          \
    \      for (int i = k+1; i < n_; ++i) {\n                    I b = a[i][k];\n\
    \                    if (!b) continue;\n                    if (b%p.g == 0) {\n\
    \                        I q = quotient(b,p);\n                        subtract(a[i],a[k],q,k);\n\
    \                        subtract(u_[i],u_[k],q);\n                    } else\
    \ {\n                        auto f = gcd_op(a[k][k],b);\n                   \
    \     transform(a[k],a[i],f,k);\n                        transform(u_[k],u_[i],f);\n\
    \                        p = info(a[k][k]);\n                    }\n         \
    \       }\n                // The pivot column is clear. A nondivisible entry\
    \ forces\n                // another pass, but strictly decreases gcd(pivot,M).\n\
    \                int j = k+1;\n                while (j < m_ && a[k][j]%p.g ==\
    \ 0) ++j;\n                if (j == m_) break;\n                auto f = gcd_op(a[k][k],a[k][j]);\n\
    \                for (int i = k; i < n_; ++i) transform(a[i][k],a[i][j],f);\n\
    \                transform(vt_[k],vt_[j],f);\n                p = info(a[k][k]);\n\
    \            }\n            // Only row k of A would change. Record the column\
    \ operations\n            // in V and omit updating the discarded part of A.\n\
    \            for (int j = k+1; j < m_; ++j) if (a[k][j])\n                subtract(vt_[j],vt_[k],quotient(a[k][j],p));\n\
    \            diag_[k] = p;\n            det_ = reduce(Wide(det_)*a[k][k]);\n \
    \       }\n    }\n    I order(int i) const { return i < int(diag_.size()) ? diag_[i].g\
    \ : mod_; }\n\npublic:\n    struct Outcome {\n        bool feasible;\n       \
    \ std::vector<long long> solution, obstruction;\n    };\n    struct Generator\
    \ {\n        long long order;\n        std::vector<long long> direction;\n   \
    \ };\n\n    CongruenceSystem(int variables,long long modulus,const Matrix& matrix)\n\
    \        : mod_(modulus), det_(0), n_(0), m_(variables) {\n        if (mod_ <=\
    \ 0 || m_ < 0) throw std::invalid_argument(\"modulus or variables\");\n      \
    \  if (matrix.size() > std::size_t(std::numeric_limits<int>::max()))\n       \
    \     throw std::length_error(\"too many rows\");\n        n_ = int(matrix.size());\n\
    \        for (const auto& row : matrix) if (row.size() != std::size_t(m_))\n \
    \           throw std::invalid_argument(\"row length\");\n        Matrix a = matrix;\n\
    \        for (auto& row : a) for (auto& x : row) x = reduce(x);\n        det_\
    \ = 1%mod_;\n        u_.assign(n_,Row(n_));\n        vt_.assign(m_,Row(m_));\n\
    \        for (int i = 0; i < n_; ++i) u_[i][i] = det_;\n        for (int j = 0;\
    \ j < m_; ++j) vt_[j][j] = det_;\n        diag_.assign(std::min(n_,m_),Pivot{mod_,0});\n\
    \        diagonalize(a);\n    }\n\n    Outcome solve(const Row& rhs) const {\n\
    \        if (rhs.size() != std::size_t(n_)) throw std::invalid_argument(\"rhs\
    \ length\");\n        Row b = rhs, ans(m_);\n        for (auto& x : b) x = reduce(x);\n\
    \        for (int i = 0; i < n_; ++i) {\n            I c = 0;\n            for\
    \ (int j = 0; j < n_; ++j) if (u_[i][j])\n                c = reduce(c+Wide(u_[i][j])*b[j]);\n\
    \            I g = order(i);\n            if (c%g) {\n                Row witness\
    \ = u_[i];\n                for (auto& x : witness) x = reduce(Wide(x)*(mod_/g));\n\
    \                return {false,{},std::move(witness)};\n            }\n      \
    \      if (!c) continue;\n            I y = quotient(c,diag_[i]);\n          \
    \  for (int j = 0; j < m_; ++j)\n                ans[j] = reduce(ans[j]+Wide(y)*vt_[i][j]);\n\
    \        }\n        return {true,std::move(ans),{}};\n    }\n    std::vector<Generator>\
    \ kernel() const {\n        std::vector<Generator> result;\n        for (int j\
    \ = 0; j < m_; ++j) {\n            I g = order(j);\n            if (g == 1) continue;\n\
    \            Row dir = vt_[j];\n            for (auto& x : dir) x = reduce(Wide(x)*(mod_/g));\n\
    \            result.push_back({g,std::move(dir)});\n        }\n        return\
    \ result;\n    }\n    long long kernel_size_mod(long long q) const {\n       \
    \ if (q <= 0) throw std::invalid_argument(\"count modulus\");\n        I ans =\
    \ 1%q;\n        for (int j = 0; j < m_; ++j) ans = I(Wide(ans)*order(j)%q);\n\
    \        return ans;\n    }\n    long long determinant() const {\n        if (n_\
    \ != m_) throw std::invalid_argument(\"nonsquare\");\n        return det_;\n \
    \   }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CongruenceSystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Integer linear systems A x = b modulo M, with arbitrary positive M.\n\
    // Keep U A V = D diagonal, not necessarily in Smith divisibility order.\n// All\
    \ row and column operations are unimodular; no factorization is needed.\nclass\
    \ CongruenceSystem {\n    using I = long long;\n    using Wide = __int128_t;\n\
    \    using Row = std::vector<I>;\n    using Matrix = std::vector<Row>;\n    struct\
    \ Triple { I gcd,u,v; };\n    struct Pivot { I g,inv; };\n    I mod_, det_;\n\
    \    int n_, m_;\n    Matrix u_, vt_;\n    std::vector<Pivot> diag_;\n\n    static\
    \ Triple bezout(I a,I b) {\n        Wide s = 1, t = 0, u = 0, v = 1;\n       \
    \ while (b) {\n            I q = a/b;\n            a = std::exchange(b,a%b);\n\
    \            s = std::exchange(u,s-q*u);\n            t = std::exchange(v,t-q*v);\n\
    \        }\n        return {a,I(s),I(t)};\n    }\n    I reduce(Wide x) const {\n\
    \        I r = mod_ <= std::numeric_limits<int>::max() ? I(x)%mod_ : I(x%mod_);\n\
    \        return r < 0 ? r+mod_ : r;\n    }\n    Pivot info(I a) const {\n    \
    \    auto [g,u,v] = bezout(a,mod_);\n        return {g,reduce(u)};\n    }\n  \
    \  I quotient(I b,Pivot a) const {\n        // gcd divides b; inv * pivot = gcd\
    \ (mod M).\n        return reduce(Wide(b/a.g)*a.inv);\n    }\n    void subtract(Row&\
    \ target,const Row& pivot,I q,int start = 0) const {\n        for (int j = start;\
    \ j < int(target.size()); ++j)\n            target[j] = reduce(target[j]-Wide(q)*pivot[j]);\n\
    \    }\n    struct PairOp { I u,v,s,t; };\n    static PairOp gcd_op(I a,I b) {\n\
    \        auto [d,u,v] = bezout(a,b);\n        return {u,v,-b/d,a/d}; // determinant\
    \ 1\n    }\n    void transform(I& a,I& b,PairOp f) const {\n        I x = reduce(Wide(f.u)*a+Wide(f.v)*b);\n\
    \        b = reduce(Wide(f.s)*a+Wide(f.t)*b);\n        a = x;\n    }\n    void\
    \ transform(Row& a,Row& b,PairOp f,int start = 0) const {\n        for (int j\
    \ = start; j < int(a.size()); ++j) transform(a[j],b[j],f);\n    }\n    void negate_det()\
    \ {\n        if (det_) det_ = mod_-det_;\n    }\n\n    void diagonalize(Matrix&\
    \ a) {\n        for (int k = 0; k < int(diag_.size()); ++k) {\n            int\
    \ x = k, y = k;\n            while (x < n_) {\n                for (y = k; y <\
    \ m_ && !a[x][y]; ++y) {}\n                if (y < m_) break;\n              \
    \  ++x;\n            }\n            if (x == n_) {\n                det_ = 0;\n\
    \                break;\n            }\n            if (x != k) {\n          \
    \      std::swap(a[k],a[x]);\n                std::swap(u_[k],u_[x]);\n      \
    \          negate_det();\n            }\n            if (y != k) {\n         \
    \       for (int i = k; i < n_; ++i) std::swap(a[i][k],a[i][y]);\n           \
    \     std::swap(vt_[k],vt_[y]);\n                negate_det();\n            }\n\
    \            Pivot p = info(a[k][k]);\n            while (true) {\n          \
    \      for (int i = k+1; i < n_; ++i) {\n                    I b = a[i][k];\n\
    \                    if (!b) continue;\n                    if (b%p.g == 0) {\n\
    \                        I q = quotient(b,p);\n                        subtract(a[i],a[k],q,k);\n\
    \                        subtract(u_[i],u_[k],q);\n                    } else\
    \ {\n                        auto f = gcd_op(a[k][k],b);\n                   \
    \     transform(a[k],a[i],f,k);\n                        transform(u_[k],u_[i],f);\n\
    \                        p = info(a[k][k]);\n                    }\n         \
    \       }\n                // The pivot column is clear. A nondivisible entry\
    \ forces\n                // another pass, but strictly decreases gcd(pivot,M).\n\
    \                int j = k+1;\n                while (j < m_ && a[k][j]%p.g ==\
    \ 0) ++j;\n                if (j == m_) break;\n                auto f = gcd_op(a[k][k],a[k][j]);\n\
    \                for (int i = k; i < n_; ++i) transform(a[i][k],a[i][j],f);\n\
    \                transform(vt_[k],vt_[j],f);\n                p = info(a[k][k]);\n\
    \            }\n            // Only row k of A would change. Record the column\
    \ operations\n            // in V and omit updating the discarded part of A.\n\
    \            for (int j = k+1; j < m_; ++j) if (a[k][j])\n                subtract(vt_[j],vt_[k],quotient(a[k][j],p));\n\
    \            diag_[k] = p;\n            det_ = reduce(Wide(det_)*a[k][k]);\n \
    \       }\n    }\n    I order(int i) const { return i < int(diag_.size()) ? diag_[i].g\
    \ : mod_; }\n\npublic:\n    struct Outcome {\n        bool feasible;\n       \
    \ std::vector<long long> solution, obstruction;\n    };\n    struct Generator\
    \ {\n        long long order;\n        std::vector<long long> direction;\n   \
    \ };\n\n    CongruenceSystem(int variables,long long modulus,const Matrix& matrix)\n\
    \        : mod_(modulus), det_(0), n_(0), m_(variables) {\n        if (mod_ <=\
    \ 0 || m_ < 0) throw std::invalid_argument(\"modulus or variables\");\n      \
    \  if (matrix.size() > std::size_t(std::numeric_limits<int>::max()))\n       \
    \     throw std::length_error(\"too many rows\");\n        n_ = int(matrix.size());\n\
    \        for (const auto& row : matrix) if (row.size() != std::size_t(m_))\n \
    \           throw std::invalid_argument(\"row length\");\n        Matrix a = matrix;\n\
    \        for (auto& row : a) for (auto& x : row) x = reduce(x);\n        det_\
    \ = 1%mod_;\n        u_.assign(n_,Row(n_));\n        vt_.assign(m_,Row(m_));\n\
    \        for (int i = 0; i < n_; ++i) u_[i][i] = det_;\n        for (int j = 0;\
    \ j < m_; ++j) vt_[j][j] = det_;\n        diag_.assign(std::min(n_,m_),Pivot{mod_,0});\n\
    \        diagonalize(a);\n    }\n\n    Outcome solve(const Row& rhs) const {\n\
    \        if (rhs.size() != std::size_t(n_)) throw std::invalid_argument(\"rhs\
    \ length\");\n        Row b = rhs, ans(m_);\n        for (auto& x : b) x = reduce(x);\n\
    \        for (int i = 0; i < n_; ++i) {\n            I c = 0;\n            for\
    \ (int j = 0; j < n_; ++j) if (u_[i][j])\n                c = reduce(c+Wide(u_[i][j])*b[j]);\n\
    \            I g = order(i);\n            if (c%g) {\n                Row witness\
    \ = u_[i];\n                for (auto& x : witness) x = reduce(Wide(x)*(mod_/g));\n\
    \                return {false,{},std::move(witness)};\n            }\n      \
    \      if (!c) continue;\n            I y = quotient(c,diag_[i]);\n          \
    \  for (int j = 0; j < m_; ++j)\n                ans[j] = reduce(ans[j]+Wide(y)*vt_[i][j]);\n\
    \        }\n        return {true,std::move(ans),{}};\n    }\n    std::vector<Generator>\
    \ kernel() const {\n        std::vector<Generator> result;\n        for (int j\
    \ = 0; j < m_; ++j) {\n            I g = order(j);\n            if (g == 1) continue;\n\
    \            Row dir = vt_[j];\n            for (auto& x : dir) x = reduce(Wide(x)*(mod_/g));\n\
    \            result.push_back({g,std::move(dir)});\n        }\n        return\
    \ result;\n    }\n    long long kernel_size_mod(long long q) const {\n       \
    \ if (q <= 0) throw std::invalid_argument(\"count modulus\");\n        I ans =\
    \ 1%q;\n        for (int j = 0; j < m_; ++j) ans = I(Wide(ans)*order(j)%q);\n\
    \        return ans;\n    }\n    long long determinant() const {\n        if (n_\
    \ != m_) throw std::invalid_argument(\"nonsquare\");\n        return det_;\n \
    \   }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/CongruenceSystem.hpp
  requiredBy:
  - tests/congruence_system.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
documentation_of: fast/linear-algebra/CongruenceSystem.hpp
layout: document
title: "\u5408\u6210\u6570\u3092\u542B\u3080\u4EFB\u610F\u6CD5\u306E\u9023\u7ACB\u4E00\
  \u6B21\u5408\u540C\u5F0F\u30FB\u89E3\u6570"
---

整数行列 `A` を固定し、`A*x ≡ b (mod M)` を複数の右辺について解く。
`M` は素数に限らず、素因数分解やCRTは不要。
解がなければ左側の不可能証明を、同次系が必要なら核の巡回生成元を返す。
可逆な行・列基本変形で対角化するが、Smith 標準形の整除順は保証しない。

## API

`#include "fast/linear-algebra/CongruenceSystem.hpp"`、
型は `eez::fast::CongruenceSystem`。

- `CongruenceSystem(int variables, long long modulus, const std::vector<std::vector<long long>>& matrix)`:
  `M = modulus > 0`、列数 `variables >= 0`。
  全行の長さは列数に一致すること。空行列でも列数を指定できる。
- `solve(const std::vector<long long>& rhs) const`: `Outcome` を返す。
  `feasible` が真なら `solution` が解の1つ、
  偽なら `obstruction` が行ベクトル `w` で、
  `w*A ≡ 0` かつ `w*b ≠ 0 (mod M)`。使わない側の配列は空。
- `kernel() const`: `Generator{order,direction}` の列。
  各方向はその `order` を正確な加法位数に持ち、
  各係数を `[0,order)` で独立に選ぶと核の各元をちょうど1回作る。
  可解なら、得た解に核の任意の元を足したものが全解になる。
- `kernel_size_mod(q) const`: 核の正確な要素数を別の正の法 `q` で割った余り。
  要素数そのものを固定幅で返すAPIではない。正確な値が必要なら
  `kernel()` の各位数の積を多倍長で計算できる。
- `determinant() const`: 正方行列の行列式を `[0,M)` で返す。
  0行0列なら `1 mod M`。

返す解・証明・方向の成分は `[0,M)`。行列と右辺には負値および
`LLONG_MIN` も渡せる。法1では剰余は0のみで、全ての右辺が可解。
負の列数、非正の法、行長や右辺長の不一致、非正方行列の
`determinant()` は `std::invalid_argument`。
行数が `INT_MAX` を超えると `std::length_error`。

```cpp
#include "fast/linear-algebra/CongruenceSystem.hpp"
#include <cassert>

int main() {
    eez::fast::CongruenceSystem a(2,6,{ {2,0}, {0,3} });
    auto yes = a.solve({4,3});
    assert(yes.feasible && 2*yes.solution[0]%6 == 4 && 3*yes.solution[1]%6 == 3);
    assert(a.kernel_size_mod(100) == 6);
    auto no = a.solve({1,0});
    assert(!no.feasible && no.obstruction[0] != 0);
}
```

## 仕組み

法 `M` 上でユニモジュラな基本変形を行い、`U*A*V=D` を作る。
現在のピボットを `a`、`g=gcd(a,M)` とすると、Bézout 係数
`s` について `a*s ≡ g (mod M)`。
ピボット行・列の値 `b` に対し、`g | b` なら
`q=(b/g)*s mod M` による基本変形で消せる。
`g ∤ b` なら行または列の2本に行列式1の gcd 変形を施す。
新しい `g` は古い `g` の真の約数となるため、同じピボットで
行と列を交互に直しても停止する。
確定した行・列にしか影響しない成分の更新は作業行列で省くが、
同じ変形は変換行列 `U,V` に記録する。

各対角係数の方程式は `g | (U*b)[i]` のときだけ解ける。
対角が0なら `g=M` とみなす。割り切れない行では `U` の対応行を
`M/g` 倍すれば、係数側は消えるが右辺側は消えない。
同次解は各対角変数の `M/g` の倍数を法 `M` で選ぶ。
自由変数を含めこれらは独立で、可逆な `V` に戻しても位数と一意性を保つ。
行列式は行・列交換の符号と対角係数の積で求める。

### 数値範囲

入力の生の符号付き64ビット値は先に一つずつ正規化する
（最小値を負に反転させない）。
剰余は `[0,M)`、gcd 変形の係数も入力の大きさで抑えられ、
二積の和・差の絶対値は `2*(2^63-1)^2` 未満で符号付き128ビットに収まる。
`M <= INT_MAX` の場合のみ剰余直前の値を符号付き64ビットに戻せる高速分岐を使う。
`kernel_size_mod(q)` の積は `M` と独立な法 `q` が大きくても128ビットで計算する。

### 計算量

行数 `n`、列数 `m`、`p=min(n,m)`。
構築時の単位行列等には `O(n²+m²)`。
各ピボットでは `O(log M)` 回以下の消去パスがあり、
1パスは保守的に `O(n(n+m)+m²)` 個のスカラー演算。
真に gcd を下げる変形はピボットあたり `O(log M)` 回、
各拡張 Euclid は `O(log M)` 算術ステップ。
合計は
`O(n²+m²+p((n(n+m)+m²)log(M+1)+log²(M+1)))`。
領域 `O(n²+m²)`。1右辺の解法は `O(n²+pm+m)`、
`kernel` は生成元数を `s` として `O(m+sm)`、
`kernel_size_mod` は `O(m)`、`determinant` は `O(1)`。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シード中央値。
数値は構築 / 右辺を全て処理した時間。

| 入力 | この実装 | 比較 |
| --- | ---: | --- |
| 素数法、144×144、右辺1件 | 9.15 / 0.099 ms | 専用LU 1.98 / 0.077 ms |
| 同サイズ、右辺100件 | 9.69 / 11.6 ms | 専用LU再利用 2.18 / 9.03 ms、毎回再消去 230 ms |
| 合成数法 1,000,000,008、230×250、右辺120件 | 41.7 / 21.4 ms | 核250方向 0.310 ms |
| 64ビット上限付近の合成数法、疎な180×760、右辺90件 | 357 / 56.3 ms | 核760方向 4.18 ms |

合成数法では係数を24の倍数にし、可解な右辺と不可能な右辺を混ぜた。
返した全ての解・左側証明・核生成元の位数を独立に確認した。
素数法だけなら、専用LUなどの方が軽く速い。
疎な入力でも、変換行列を密に保持するため疎行列の計算量にはならない。

Library Checker の `matrix_det_arbitrary_mod` の公式生成20ケースで
行列式をローカル公式チェッカーに照合した。
可解性・不可能証明・核の全体は別の全列挙テストで確認した。
オンライン提出はしていない。
