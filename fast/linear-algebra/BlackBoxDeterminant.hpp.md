---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/black_box_determinant.cpp
    title: tests/black_box_determinant.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
    title: verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BlackBoxDeterminant.hpp
  bundledCode: "#line 2 \"fast/linear-algebra/BlackBoxDeterminant.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::black_box {\n//\
    \ The random stream only affects whether a certificate is found.\n// apply must\
    \ be one fixed linear map over the exact field F.\nenum class Status { invertible,\
    \ singular, unknown };\ntemplate<class F> struct Certificate {\n    int n;\n \
    \   Status status;\n    F determinant;\n    std::vector<F> kernel, diagonal, row,\
    \ column, relation;\n};\n\nnamespace detail {\ntemplate<class F> using Vec = std::vector<F>;\n\
    template<class F, class Apply>\nVec<F> product(Apply& apply, const Vec<F>& x)\
    \ {\n    Vec<F> y = apply(x);\n    if (y.size() != x.size()) throw std::invalid_argument(\"\
    matrix-vector dimension\");\n    return y;\n}\ntemplate<class F>\nvoid scale(Vec<F>&\
    \ x, const Vec<F>& d) {\n    for (std::size_t i = 0; i < x.size(); ++i) x[i] =\
    \ x[i] * d[i];\n}\ntemplate<class F>\nbool zero(const Vec<F>& x) {\n    return\
    \ std::all_of(x.begin(), x.end(), [](const F& a) { return a == F(0); });\n}\n\n\
    // Berlekamp--Massey. Keep the order separately: trailing zero\n// feedback coefficients\
    \ are meaningful for an initial transient.\ntemplate<class F>\nVec<F> minimal(const\
    \ Vec<F>& s) {\n    Vec<F> c{F(1)}, backup{F(1)};\n    F prev(1);\n    int len\
    \ = 0, shift = 1;\n    for (int r = 0; r < int(s.size()); ++r) {\n        F delta\
    \ = s[r];\n        for (int j = 1; j <= len; ++j) delta = delta + c[j] * s[r-j];\n\
    \        if (delta == F(0)) { ++shift; continue; }\n        const F coeff = delta\
    \ * prev.inv();\n        const bool grow = 2 * len <= r;\n        Vec<F> old;\n\
    \        if (grow) old = c;\n        if (c.size() < backup.size() + shift)\n \
    \           c.resize(backup.size() + shift, F(0));\n        for (int j = 0; j\
    \ < int(backup.size()); ++j)\n            c[j+shift] = c[j+shift] - coeff * backup[j];\n\
    \        if (grow) {\n            len = r + 1 - len;\n            backup = std::move(old);\n\
    \            prev = delta;\n            shift = 1;\n        } else ++shift;\n\
    \    }\n    c.resize(len + 1, F(0));\n    std::reverse(c.begin(), c.end());\n\
    \    return c;\n}\ntemplate<class F, class Apply>\nVec<F> polynomial(const Certificate<F>&\
    \ c, Apply& apply) {\n    Vec<F> s(2*c.n, F(0)), x = c.column;\n    for (int k\
    \ = 0; k < 2*c.n; ++k) {\n        F t(0);\n        for (int i = 0; i < c.n; ++i)\
    \ t = t + c.row[i] * x[i];\n        s[k] = t;\n        if (k + 1 != 2*c.n) {\n\
    \            scale(x, c.diagonal);\n            x = product(apply, x);\n     \
    \   }\n    }\n    return minimal(s);\n}\ntemplate<class F>\nF det(const Certificate<F>&\
    \ c) {\n    F d(1);\n    for (const F& a : c.diagonal) d = d * a;\n    if (c.n\
    \ % 2) d = F(0) - d;\n    return c.relation[0] * d.inv();\n}\n// D * ((p(x) -\
    \ p(0))/x)(A D) * rhs, p monic of positive degree.\ntemplate<class F, class Apply>\n\
    Vec<F> quotient(const Certificate<F>& c, Apply& apply, const Vec<F>& rhs) {\n\
    \    Vec<F> x = rhs;\n    for (int j = int(c.relation.size())-2; j >= 1; --j)\
    \ {\n        scale(x, c.diagonal);\n        x = product(apply, x);\n        for\
    \ (int i = 0; i < c.n; ++i) x[i] = x[i] + c.relation[j] * rhs[i];\n    }\n   \
    \ scale(x, c.diagonal);\n    return x;\n}\ntemplate<class F>\nbool shape(const\
    \ Certificate<F>& c) {\n    const auto n = std::size_t(c.n);\n    return c.status\
    \ == Status::invertible && c.kernel.empty() &&\n           c.diagonal.size() ==\
    \ n && c.row.size() == n && c.column.size() == n &&\n           c.relation.size()\
    \ == n+1 && c.relation.back() == F(1) &&\n           !(c.relation.front() == F(0))\
    \ &&\n           std::none_of(c.diagonal.begin(), c.diagonal.end(),\n        \
    \                [](const F& a) { return a == F(0); });\n}\n} // namespace detail\n\
    \ntemplate<class F, class Apply, class Draw>\nCertificate<F> analyze(int n, Apply\
    \ apply, Draw draw, int trials = 3) {\n    if (n < 0 || trials < 0) throw std::invalid_argument(\"\
    negative size or trials\");\n    if (n > INT_MAX/4) throw std::length_error(\"\
    matrix dimension\");\n    if (!n) return {0, Status::invertible, F(1), {}, {},\
    \ {}, {}, {F(1)}};\n    for (int round = 0; round < trials; ++round) {\n     \
    \   Certificate<F> c{n, Status::unknown, F(0), {}, {}, {}, {}, {}};\n        for\
    \ (auto* w : {&c.diagonal, &c.row, &c.column}) {\n            w->reserve(n);\n\
    \            for (int i = 0; i < n; ++i) w->push_back(draw());\n        }\n  \
    \      for (F& a : c.diagonal) if (a == F(0)) a = F(1);\n        c.relation =\
    \ detail::polynomial(c, apply);\n        if (c.relation.front() == F(0)) {\n \
    \           auto z = detail::quotient(c, apply, c.column);\n            if (!detail::zero(z)\
    \ && detail::zero(detail::product(apply, z)))\n                return {n, Status::singular,\
    \ F(0), std::move(z), {}, {}, {}, {}};\n        } else if (int(c.relation.size())\
    \ == n+1) {\n            c.determinant = detail::det(c);\n            c.status\
    \ = Status::invertible;\n            return c;\n        }\n    }\n    return {n,\
    \ Status::unknown, F(0), {}, {}, {}, {}, {}};\n}\n\ntemplate<class F, class Apply>\n\
    bool verify(const Certificate<F>& c, Apply apply) {\n    if (c.n < 0 || c.n >\
    \ INT_MAX/4) return false;\n    if (c.status == Status::singular)\n        return\
    \ c.determinant == F(0) && c.kernel.size() == std::size_t(c.n) &&\n          \
    \     c.diagonal.empty() && c.row.empty() && c.column.empty() && c.relation.empty()\
    \ &&\n               !detail::zero(c.kernel) && detail::zero(detail::product(apply,\
    \ c.kernel));\n    return detail::shape(c) && detail::det(c) == c.determinant\
    \ &&\n           detail::polynomial(c, apply) == c.relation;\n}\n\n// Use a verified\
    \ invertible certificate for the same operator.\n// Re-evaluate only the residual,\
    \ not the full scalar recurrence.\ntemplate<class F, class Apply>\nstd::vector<F>\
    \ solve(const Certificate<F>& c, Apply apply, const std::vector<F>& rhs) {\n \
    \   if (c.n < 0 || c.n > INT_MAX/4 || rhs.size() != std::size_t(c.n))\n      \
    \  throw std::invalid_argument(\"right-hand side dimension\");\n    if (!detail::shape(c)\
    \ || !(detail::det(c) == c.determinant))\n        throw std::logic_error(\"invertible\
    \ certificate required\");\n    if (!c.n) return {};\n    auto x = detail::quotient(c,\
    \ apply, rhs);\n    const F a = F(0) - c.relation.front().inv();\n    for (auto&\
    \ t : x) t = t * a;\n    if (!(detail::product(apply, x) == rhs)) throw std::logic_error(\"\
    nonzero residual\");\n    return x;\n}\n} // namespace eez::fast::black_box\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BlackBoxDeterminant.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::black_box {\n//\
    \ The random stream only affects whether a certificate is found.\n// apply must\
    \ be one fixed linear map over the exact field F.\nenum class Status { invertible,\
    \ singular, unknown };\ntemplate<class F> struct Certificate {\n    int n;\n \
    \   Status status;\n    F determinant;\n    std::vector<F> kernel, diagonal, row,\
    \ column, relation;\n};\n\nnamespace detail {\ntemplate<class F> using Vec = std::vector<F>;\n\
    template<class F, class Apply>\nVec<F> product(Apply& apply, const Vec<F>& x)\
    \ {\n    Vec<F> y = apply(x);\n    if (y.size() != x.size()) throw std::invalid_argument(\"\
    matrix-vector dimension\");\n    return y;\n}\ntemplate<class F>\nvoid scale(Vec<F>&\
    \ x, const Vec<F>& d) {\n    for (std::size_t i = 0; i < x.size(); ++i) x[i] =\
    \ x[i] * d[i];\n}\ntemplate<class F>\nbool zero(const Vec<F>& x) {\n    return\
    \ std::all_of(x.begin(), x.end(), [](const F& a) { return a == F(0); });\n}\n\n\
    // Berlekamp--Massey. Keep the order separately: trailing zero\n// feedback coefficients\
    \ are meaningful for an initial transient.\ntemplate<class F>\nVec<F> minimal(const\
    \ Vec<F>& s) {\n    Vec<F> c{F(1)}, backup{F(1)};\n    F prev(1);\n    int len\
    \ = 0, shift = 1;\n    for (int r = 0; r < int(s.size()); ++r) {\n        F delta\
    \ = s[r];\n        for (int j = 1; j <= len; ++j) delta = delta + c[j] * s[r-j];\n\
    \        if (delta == F(0)) { ++shift; continue; }\n        const F coeff = delta\
    \ * prev.inv();\n        const bool grow = 2 * len <= r;\n        Vec<F> old;\n\
    \        if (grow) old = c;\n        if (c.size() < backup.size() + shift)\n \
    \           c.resize(backup.size() + shift, F(0));\n        for (int j = 0; j\
    \ < int(backup.size()); ++j)\n            c[j+shift] = c[j+shift] - coeff * backup[j];\n\
    \        if (grow) {\n            len = r + 1 - len;\n            backup = std::move(old);\n\
    \            prev = delta;\n            shift = 1;\n        } else ++shift;\n\
    \    }\n    c.resize(len + 1, F(0));\n    std::reverse(c.begin(), c.end());\n\
    \    return c;\n}\ntemplate<class F, class Apply>\nVec<F> polynomial(const Certificate<F>&\
    \ c, Apply& apply) {\n    Vec<F> s(2*c.n, F(0)), x = c.column;\n    for (int k\
    \ = 0; k < 2*c.n; ++k) {\n        F t(0);\n        for (int i = 0; i < c.n; ++i)\
    \ t = t + c.row[i] * x[i];\n        s[k] = t;\n        if (k + 1 != 2*c.n) {\n\
    \            scale(x, c.diagonal);\n            x = product(apply, x);\n     \
    \   }\n    }\n    return minimal(s);\n}\ntemplate<class F>\nF det(const Certificate<F>&\
    \ c) {\n    F d(1);\n    for (const F& a : c.diagonal) d = d * a;\n    if (c.n\
    \ % 2) d = F(0) - d;\n    return c.relation[0] * d.inv();\n}\n// D * ((p(x) -\
    \ p(0))/x)(A D) * rhs, p monic of positive degree.\ntemplate<class F, class Apply>\n\
    Vec<F> quotient(const Certificate<F>& c, Apply& apply, const Vec<F>& rhs) {\n\
    \    Vec<F> x = rhs;\n    for (int j = int(c.relation.size())-2; j >= 1; --j)\
    \ {\n        scale(x, c.diagonal);\n        x = product(apply, x);\n        for\
    \ (int i = 0; i < c.n; ++i) x[i] = x[i] + c.relation[j] * rhs[i];\n    }\n   \
    \ scale(x, c.diagonal);\n    return x;\n}\ntemplate<class F>\nbool shape(const\
    \ Certificate<F>& c) {\n    const auto n = std::size_t(c.n);\n    return c.status\
    \ == Status::invertible && c.kernel.empty() &&\n           c.diagonal.size() ==\
    \ n && c.row.size() == n && c.column.size() == n &&\n           c.relation.size()\
    \ == n+1 && c.relation.back() == F(1) &&\n           !(c.relation.front() == F(0))\
    \ &&\n           std::none_of(c.diagonal.begin(), c.diagonal.end(),\n        \
    \                [](const F& a) { return a == F(0); });\n}\n} // namespace detail\n\
    \ntemplate<class F, class Apply, class Draw>\nCertificate<F> analyze(int n, Apply\
    \ apply, Draw draw, int trials = 3) {\n    if (n < 0 || trials < 0) throw std::invalid_argument(\"\
    negative size or trials\");\n    if (n > INT_MAX/4) throw std::length_error(\"\
    matrix dimension\");\n    if (!n) return {0, Status::invertible, F(1), {}, {},\
    \ {}, {}, {F(1)}};\n    for (int round = 0; round < trials; ++round) {\n     \
    \   Certificate<F> c{n, Status::unknown, F(0), {}, {}, {}, {}, {}};\n        for\
    \ (auto* w : {&c.diagonal, &c.row, &c.column}) {\n            w->reserve(n);\n\
    \            for (int i = 0; i < n; ++i) w->push_back(draw());\n        }\n  \
    \      for (F& a : c.diagonal) if (a == F(0)) a = F(1);\n        c.relation =\
    \ detail::polynomial(c, apply);\n        if (c.relation.front() == F(0)) {\n \
    \           auto z = detail::quotient(c, apply, c.column);\n            if (!detail::zero(z)\
    \ && detail::zero(detail::product(apply, z)))\n                return {n, Status::singular,\
    \ F(0), std::move(z), {}, {}, {}, {}};\n        } else if (int(c.relation.size())\
    \ == n+1) {\n            c.determinant = detail::det(c);\n            c.status\
    \ = Status::invertible;\n            return c;\n        }\n    }\n    return {n,\
    \ Status::unknown, F(0), {}, {}, {}, {}, {}};\n}\n\ntemplate<class F, class Apply>\n\
    bool verify(const Certificate<F>& c, Apply apply) {\n    if (c.n < 0 || c.n >\
    \ INT_MAX/4) return false;\n    if (c.status == Status::singular)\n        return\
    \ c.determinant == F(0) && c.kernel.size() == std::size_t(c.n) &&\n          \
    \     c.diagonal.empty() && c.row.empty() && c.column.empty() && c.relation.empty()\
    \ &&\n               !detail::zero(c.kernel) && detail::zero(detail::product(apply,\
    \ c.kernel));\n    return detail::shape(c) && detail::det(c) == c.determinant\
    \ &&\n           detail::polynomial(c, apply) == c.relation;\n}\n\n// Use a verified\
    \ invertible certificate for the same operator.\n// Re-evaluate only the residual,\
    \ not the full scalar recurrence.\ntemplate<class F, class Apply>\nstd::vector<F>\
    \ solve(const Certificate<F>& c, Apply apply, const std::vector<F>& rhs) {\n \
    \   if (c.n < 0 || c.n > INT_MAX/4 || rhs.size() != std::size_t(c.n))\n      \
    \  throw std::invalid_argument(\"right-hand side dimension\");\n    if (!detail::shape(c)\
    \ || !(detail::det(c) == c.determinant))\n        throw std::logic_error(\"invertible\
    \ certificate required\");\n    if (!c.n) return {};\n    auto x = detail::quotient(c,\
    \ apply, rhs);\n    const F a = F(0) - c.relation.front().inv();\n    for (auto&\
    \ t : x) t = t * a;\n    if (!(detail::product(apply, x) == rhs)) throw std::logic_error(\"\
    nonzero residual\");\n    return x;\n}\n} // namespace eez::fast::black_box\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/linear-algebra/BlackBoxDeterminant.hpp
  requiredBy:
  - tests/black_box_determinant.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-sparse-matrix-det.test.cpp
documentation_of: fast/linear-algebra/BlackBoxDeterminant.hpp
layout: document
title: "\u884C\u5217\u30D9\u30AF\u30C8\u30EB\u7A4D\u306B\u3088\u308B\u30D6\u30E9\u30C3\
  \u30AF\u30DC\u30C3\u30AF\u30B9\u884C\u5217\u5F0F\uFF08\u691C\u8A3C\u4ED8\u304D\uFF09"
---

行列を密に展開せず、$$x\mapsto Ax$$ だけから行列式または非零の核ベクトルを求める。試行回数に上限があるため、証明が見つからない場合は不明を返す。乱数に依存するのは証明の発見だけで、受理した結果は厳密。

## API

名前空間は `eez::fast::black_box`。厳密な体 `F` の 0・1、加減乗算・等値・非零元の `.inv()` を使う。`apply(x)` は毎回**同じ線形写像**を表し、入力と同じ長さのベクトルを返す必要がある。浮動小数点、合成数法、呼ぶたびに変わる行列は対象外。

- `analyze<F>(n,apply,draw,trials=3)` は `Certificate<F>` を返す。`draw()` は体の元を供給し、大きい体の独立で広いサンプリングが望ましい。負のサイズ・試行数や不正な積の次元は例外。$$n\le\texttt{INT_MAX/4}$$。
- `Status::invertible`: `determinant` が行列式。空行列は可逆で行列式 1。
- `Status::singular`: 行列式 0、`kernel` は $$Az=0,z\ne0$$ の証明。
- `Status::unknown`: 試行内にどちらの証明も見つからなかった。構造体内の 0 は番兵であり、**行列式 0 と結論しない**。
- `verify(c,apply)`: 同じ行列について証明を決定的に再検査する。不明は証明ではないので false。
- `solve(c,apply,rhs)`: **検証済みの可逆証明を同じ行列に使用**して $$Ax=\mathrm{rhs}$$ を解く。解の残差を必ず再検査するが、証明の全再生はしない。

```cpp
#include "fast/linear-algebra/BlackBoxDeterminant.hpp"
#include <cassert>
struct F {
    int v;
    explicit F(int x):v(x&1){}
    bool operator==(const F&)const=default;
    F operator+(F y)const{return F(v^y.v);}
    F operator-(F y)const{return F(v^y.v);}
    F operator*(F y)const{return F(v&y.v);}
    F inv()const{assert(v);return *this;}
};
int main(){
    namespace bb=eez::fast::black_box;
    auto apply=[](const std::vector<F>& x){return x;};
    auto one=[](){return F(1);};
    auto ok=bb::analyze<F>(1,apply,one);
    assert(ok.status==bb::Status::invertible && bb::verify(ok,apply));
    assert(bb::solve(ok,apply,{F(1)})==std::vector<F>{F(1)});
    // F2 では可逆な対角スケーリングは恒等のみ。I_2 の最小多項式は次数 1。
    auto inconclusive=bb::analyze<F>(2,apply,one,3);
    assert(inconclusive.status==bb::Status::unknown);
}
```

## 仕組みと計算量

可逆対角行列 $$D$$ と左右ベクトルを試行ごとに用意し、$$B=AD$$ に対してスカラー列 $$u^TB^iv$$ の先頭 $$2n$$ 項を得る。Cayley–Hamilton よりこの列は次数 $$n$$ 以下の特性多項式の漸化式に従う。Berlekamp–Massey は $$2n$$ 項から最小のモニック漸化式を一意に復元する。次数が $$n$$ なら特性多項式と一致し、定数項 $$p_0\ne0$$ なら $$\det A=(-1)^np_0/\det D$$。証明は $$D,u,v,p$$ を持ち、同じ列を再生して等しい漸化式になることを確認する。次数不足は偽の行列式を返す理由にはならない。

$$p_0=0$$ の候補では $$z=D(p(B)/B)v$$ を作る（$$p(x)/x$$ を Horner 法で評価する意味で、行列で割らない）。$$z\ne0$$ かつ $$Az=0$$ を直接確かめた場合だけ特異と判断する。可逆なら $$p(B)=0$$ より $$A^{-1}b=-D((p(B)-p_0)/B)b/p_0$$。これを同じ Horner 評価で求める。

行列ベクトル積一回を $$T$$ とすると、一試行・可逆証明の再検証は $$O(nT+n^2)$$（積 $$O(n)$$ 回、BM $$O(n^2)$$）。特異証明の再検証は $$O(T+n)$$。可逆証明から解く場合は $$O(nT+n^2)$$。証明・追加作業領域は $$O(n)$$（演算子自身の保存領域を除く）。失敗を避ける必要がある場合は決定的な別手段を用意する。

## 実測と verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353、3 試行中央値。3,000 次元・1 万成分の並べ替えた三角疎行列では候補生成 0.217 秒、再検証 0.237 秒、解 0.0704 秒（行列式と解を独立照合、計算プロセス約 1.9 MiB）。零ピボットを入れた特異版は候補生成 0.331 秒、核証明の再検証 0.0166 ms。一方、500 次元の密行列は候補生成 0.723 秒に対し通常の消去 0.257 秒。3,000 次元の既知対角行列では 0.171 秒に対して対角積 0.0131 ms。F2 の 3,000 次元恒等行列は 3 試行とも不明を返した。

[Library Checker: Sparse Matrix Determinant](https://judge.yosupo.jp/problem/sparse_matrix_det) の公式 24 ケースを、固定乱数種・最大 8 試行でローカル照合。不明を行列式に置き換えず、公式ケースでの成功はあらゆる入力の成功を意味しない。証明の再検証や連立方程式は独立テストで確認する。
