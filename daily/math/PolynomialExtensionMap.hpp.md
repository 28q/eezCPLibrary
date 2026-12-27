---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/LinearConsistencyPlan.hpp
    title: "\u53F3\u8FBA\u3092\u53D6\u308A\u66FF\u3048\u308B\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F\u3068\u77DB\u76FE\u8A3C\u660E"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/polynomial_extension_map.cpp
    title: tests/polynomial_extension_map.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionMap.hpp
  bundledCode: "#line 2 \"daily/math/PolynomialExtensionMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html\n\
    \n#line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a\
    \ field\n// if the supplied monic modulus is irreducible. Coordinates are low\
    \ to high.\ntemplate<class F>\nclass PolynomialExtensionField {\npublic:\n   \
    \ using Scalar = F;\n    using Element = std::vector<F>;\n\nprivate:\n    Element\
    \ mod_;\n\n    void check(const Element& a) const {\n        if (a.size() != degree())\
    \ throw std::invalid_argument(\"extension element length\");\n    }\n\n    static\
    \ void trim(Element& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n\n    // Subtract q * X^shift * b in place; the caller provides enough\
    \ space.\n    static void sub_shift(Element& a, const Element& b, std::size_t\
    \ count,\n                          std::size_t shift, const F& q) {\n       \
    \ for (std::size_t j = 0; j < count; ++j)\n            a[shift + j] = a[shift\
    \ + j] - q * b[j];\n    }\n\npublic:\n    explicit PolynomialExtensionField(Element\
    \ monic_modulus) : mod_(std::move(monic_modulus)) {\n        if (mod_.size() <\
    \ 2 || !(mod_.back() == F(1)))\n            throw std::invalid_argument(\"expected\
    \ a monic modulus of positive degree\");\n    }\n\n    std::size_t degree() const\
    \ noexcept { return mod_.size() - 1; }\n    const Element& modulus() const noexcept\
    \ { return mod_; }\n    Element zero() const { return Element(degree(), F(0));\
    \ }\n    Element constant(const F& a) const { auto r = zero(); r[0] = a; return\
    \ r; }\n    Element one() const { return constant(F(1)); }\n    Element generator()\
    \ const { return reduce({F(0), F(1)}); }\n\n    // Unlike arithmetic operations,\
    \ reduce accepts any polynomial length.\n    Element reduce(Element a) const {\n\
    \        const auto d = degree();\n        while (a.size() > d) {\n          \
    \  const auto q = a.back();\n            a.pop_back();\n            if (!(q ==\
    \ F(0))) sub_shift(a, mod_, d, a.size() - d, q);\n        }\n        a.resize(d,\
    \ F(0));\n        return a;\n    }\n\n    Element add(Element a, const Element&\
    \ b) const {\n        check(a); check(b);\n        for (std::size_t i = 0; i <\
    \ degree(); ++i) a[i] = a[i] + b[i];\n        return a;\n    }\n    Element sub(Element\
    \ a, const Element& b) const {\n        check(a); check(b);\n        for (std::size_t\
    \ i = 0; i < degree(); ++i) a[i] = a[i] - b[i];\n        return a;\n    }\n  \
    \  Element neg(Element a) const {\n        check(a);\n        for (auto& v : a)\
    \ v = F(0) - v;\n        return a;\n    }\n    Element mul(const Element& a, const\
    \ Element& b) const {\n        check(a); check(b);\n        Element c(degree()\
    \ + (degree() - 1), F(0));\n        for (std::size_t i = 0; i < degree(); ++i)\n\
    \            for (std::size_t j = 0; j < degree(); ++j)\n                c[i+j]\
    \ = c[i+j] + a[i] * b[j];\n        return reduce(std::move(c));\n    }\n\n   \
    \ Element pow(Element a, std::uint64_t e) const {\n        check(a);\n       \
    \ if (e == 0) return one();\n        auto r = a;\n        auto bit = std::uint64_t{1}\
    \ << (std::bit_width(e)-1);\n        while ((bit >>= 1) != 0) {\n            r\
    \ = mul(r, r);\n            if (e & bit) r = mul(r, a);\n        }\n        return\
    \ r;\n    }\n\n    // Extended Euclid: r_i == t_i * a (mod mod_). The final nonzero\
    \ r\n    // is a unit precisely when it is constant. This works for reducible\
    \ mod_ too.\n    std::optional<Element> try_inverse(Element a) const {\n     \
    \   check(a);\n        trim(a);\n        Element r0 = mod_, t0, t1{F(1)};\n  \
    \      while (!a.empty()) {\n            const F inv_lead = F(1) / a.back();\n\
    \            const auto n = r0.size() - a.size() + 1;\n            // Polynomial\
    \ long division; update the Bezout coefficient directly.\n            if (!t1.empty()\
    \ && t0.size() < (n-1) + t1.size())\n                t0.resize((n-1) + t1.size(),\
    \ F(0));\n            while (r0.size() >= a.size()) {\n                const auto\
    \ shift = r0.size() - a.size();\n                const F q = r0.back() * inv_lead;\n\
    \                r0.pop_back();\n                sub_shift(r0, a, a.size()-1,\
    \ shift, q);\n                sub_shift(t0, t1, t1.size(), shift, q);\n      \
    \          trim(r0);\n            }\n            trim(t0);\n            r0.swap(a);\
    \ t0.swap(t1);\n        }\n        if (r0.size() != 1) return std::nullopt;\n\
    \        const F scale = F(1) / r0[0];\n        for (auto& v : t0) v = v * scale;\n\
    \        t0.resize(degree(), F(0));\n        return t0;\n    }\n\n    std::optional<Element>\
    \ try_divide(const Element& a, const Element& b) const {\n        check(a);\n\
    \        if (auto inv = try_inverse(b)) return mul(a, *inv);\n        return std::nullopt;\n\
    \    }\n\n    // Evaluate a polynomial over F at an extension element (Horner).\n\
    \    Element evaluate(const Element& polynomial, const Element& a) const {\n \
    \       check(a);\n        if (polynomial.empty()) return zero();\n        auto\
    \ r = constant(polynomial.back());\n        for (std::size_t i = polynomial.size()-1;\
    \ i > 0; --i) {\n            r = mul(r, a);\n            r[0] = r[0] + polynomial[i-1];\n\
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
    #line 4 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n#include <span>\n\
    #line 8 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct LinearConsistencyResult {\n    bool consistent;\n\
    \    std::vector<F> particular,contradiction;\n};\n\n// Exact field. Reuses the\
    \ same row operations for many right-hand sides.\ntemplate<class F>\nclass LinearConsistencyPlan\
    \ {\n    using I=std::size_t;\n    using Row=std::vector<F>;\n    I cols_;\n \
    \   std::vector<Row> rref_, transform_;\n    std::vector<I> pivots_;\n\n    static\
    \ F invert(F x) {\n        if constexpr(requires { x.inv(); }) return x.inv();\n\
    \        else return F{1}/x;\n    }\n\npublic:\n    LinearConsistencyPlan(I cols,std::vector<Row>\
    \ a)\n        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0}))\
    \ {\n        const auto m=rref_.size();\n        for(I i=0;i<m;++i) {\n      \
    \      if(rref_[i].size()!=cols_) throw std::invalid_argument(\"ragged linear\
    \ consistency matrix\");\n            transform_[i][i]=F{1};\n        }\n    \
    \    for(I j=0;j<cols_ && pivots_.size()<m;++j) {\n            const auto r=pivots_.size();\n\
    \            auto p=r;\n            while(p<m && rref_[p][j]==F{0}) ++p;\n   \
    \         if(p==m) continue;\n            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);\n\
    \            const auto inv=invert(rref_[r][j]);\n            for(I q=j;q<cols_;++q)\
    \ rref_[r][q]=rref_[r][q]*inv;\n            for(auto& x:transform_[r]) x=x*inv;\n\
    \            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {\n         \
    \       const auto x=rref_[i][j];\n                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];\n\
    \                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];\n\
    \            }\n            pivots_.push_back(j);\n        }\n    }\n\n    I rank()\
    \ const { return pivots_.size(); }\n\n    // Inconsistent: y^T*A=0 and y^T*b=1,\
    \ where y=contradiction.\n    LinearConsistencyResult<F> solve(std::span<const\
    \ F> b) const {\n        const auto m=rref_.size(),r=rank();\n        if(b.size()!=m)\
    \ throw std::invalid_argument(\"linear consistency right-hand side size\");\n\
    \        Row x(cols_,F{0});\n        for(I i=0;i<m;++i) {\n            F z{0};\n\
    \            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];\n            if(i<r)\
    \ x[pivots_[i]]=z;\n            else if(!(z==F{0})) {\n                auto y=transform_[i];\n\
    \                const auto f=invert(z);\n                for(auto& t:y) t=t*f;\n\
    \                return {false,{},std::move(y)};\n            }\n        }\n \
    \       return {true,std::move(x),{}};\n    }\n\n    std::vector<Row> right_kernel()\
    \ const {\n        std::vector<Row> basis;\n        for(I i=0,p=0;i<cols_;++i)\n\
    \            if(p<rank() && pivots_[p]==i) ++p;\n            else {\n        \
    \        auto& v=basis.emplace_back(cols_,F{0});\n                v[i]=F{1};\n\
    \                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];\n   \
    \         }\n        return basis;\n    }\n\n    std::vector<Row> left_kernel()\
    \ const {\n        return {transform_.begin()+rank(),transform_.end()};\n    }\n\
    };\n}  // namespace eez::daily\n#line 11 \"daily/math/PolynomialExtensionMap.hpp\"\
    \n\nnamespace eez::daily {\n\n// F[x]/(f) -> F[y]/(g), specified by a supplied\
    \ image of x. F is an exact field.\n// Does not require f or g to be irreducible.\
    \ Owns the computed map, not the contexts.\ntemplate<class F>\nclass PolynomialExtensionMap\
    \ {\npublic:\n    using Context = PolynomialExtensionField<F>;\n    using Element\
    \ = typename Context::Element;\n\nprivate:\n    std::size_t target_degree_;\n\
    \    std::vector<Element> columns_;  // 1, image, ..., image^(deg(f)-1)\n\n  \
    \  static void add_scaled(Element& a, const Element& b, const F& c) {\n      \
    \  if (!(c == F(0)))\n            for (std::size_t i = 0; i < a.size(); ++i) a[i]\
    \ = a[i] + b[i] * c;\n    }\n\n    std::vector<Element> rows() const {\n     \
    \   std::vector<Element> matrix(target_degree_, Element(source_degree(), F(0)));\n\
    \        for (std::size_t j = 0; j < source_degree(); ++j)\n            for (std::size_t\
    \ i = 0; i < target_degree_; ++i)\n                matrix[i][j] = columns_[j][i];\n\
    \        return matrix;\n    }\n\npublic:\n    PolynomialExtensionMap(const Context&\
    \ source, const Context& target, const Element& image)\n        : target_degree_(target.degree())\
    \ {\n        if (image.size() != target_degree_)\n            throw std::invalid_argument(\"\
    extension map: wrong generator image size\");\n        columns_.reserve(source.degree());\n\
    \        auto power = target.one(), value = target.zero();\n        const auto&\
    \ f = source.modulus();\n        for (std::size_t j = 0; j < source.degree();\
    \ ++j) {\n            add_scaled(value, power, f[j]);\n            columns_.push_back(std::move(power));\n\
    \            power = target.mul(columns_.back(), image);\n        }\n        //\
    \ f is monic: the only remaining term is image^deg(f).\n        if (!(target.add(value,\
    \ power) == target.zero()))\n            throw std::invalid_argument(\"extension\
    \ map: generator image does not satisfy source modulus\");\n    }\n\n    std::size_t\
    \ source_degree() const { return columns_.size(); }\n    std::size_t target_degree()\
    \ const { return target_degree_; }\n\n    Element apply(const Element& a) const\
    \ {\n        if (a.size() != source_degree())\n            throw std::invalid_argument(\"\
    extension map: wrong source element size\");\n        Element y(target_degree_,\
    \ F(0));\n        for (std::size_t j = 0; j < source_degree(); ++j) add_scaled(y,\
    \ columns_[j], a[j]);\n        return y;\n    }\n\n    class PreimagePlan {\n\
    \        friend class PolynomialExtensionMap;\n        std::size_t s_, t_;\n \
    \       LinearConsistencyPlan<F> solver_;\n        explicit PreimagePlan(const\
    \ PolynomialExtensionMap& map)\n            : s_(map.source_degree()), t_(map.target_degree()),\
    \ solver_(s_, map.rows()) {}\n\n    public:\n        std::size_t rank() const\
    \ { return solver_.rank(); }\n        bool is_injective() const { return rank()\
    \ == s_; }\n        bool is_surjective() const { return rank() == t_; }\n\n  \
    \      // One preimage with free coordinates zero, or nullopt if outside the image.\n\
    \        std::optional<Element> preimage(const Element& y) const {\n         \
    \   auto answer = solver_.solve(y);\n            if (!answer.consistent) return\
    \ std::nullopt;\n            return std::move(answer.particular);\n        }\n\
    \        std::vector<Element> kernel_basis() const { return solver_.right_kernel();\
    \ }\n    };\n\n    // Optional: no matrix elimination is performed for forward-only\
    \ usage.\n    PreimagePlan preimage_plan() const { return PreimagePlan(*this);\
    \ }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html\n\
    \n#include \"PolynomialExtensionField.hpp\"\n#include \"../linear-algebra/LinearConsistencyPlan.hpp\"\
    \n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// F[x]/(f) -> F[y]/(g), specified\
    \ by a supplied image of x. F is an exact field.\n// Does not require f or g to\
    \ be irreducible. Owns the computed map, not the contexts.\ntemplate<class F>\n\
    class PolynomialExtensionMap {\npublic:\n    using Context = PolynomialExtensionField<F>;\n\
    \    using Element = typename Context::Element;\n\nprivate:\n    std::size_t target_degree_;\n\
    \    std::vector<Element> columns_;  // 1, image, ..., image^(deg(f)-1)\n\n  \
    \  static void add_scaled(Element& a, const Element& b, const F& c) {\n      \
    \  if (!(c == F(0)))\n            for (std::size_t i = 0; i < a.size(); ++i) a[i]\
    \ = a[i] + b[i] * c;\n    }\n\n    std::vector<Element> rows() const {\n     \
    \   std::vector<Element> matrix(target_degree_, Element(source_degree(), F(0)));\n\
    \        for (std::size_t j = 0; j < source_degree(); ++j)\n            for (std::size_t\
    \ i = 0; i < target_degree_; ++i)\n                matrix[i][j] = columns_[j][i];\n\
    \        return matrix;\n    }\n\npublic:\n    PolynomialExtensionMap(const Context&\
    \ source, const Context& target, const Element& image)\n        : target_degree_(target.degree())\
    \ {\n        if (image.size() != target_degree_)\n            throw std::invalid_argument(\"\
    extension map: wrong generator image size\");\n        columns_.reserve(source.degree());\n\
    \        auto power = target.one(), value = target.zero();\n        const auto&\
    \ f = source.modulus();\n        for (std::size_t j = 0; j < source.degree();\
    \ ++j) {\n            add_scaled(value, power, f[j]);\n            columns_.push_back(std::move(power));\n\
    \            power = target.mul(columns_.back(), image);\n        }\n        //\
    \ f is monic: the only remaining term is image^deg(f).\n        if (!(target.add(value,\
    \ power) == target.zero()))\n            throw std::invalid_argument(\"extension\
    \ map: generator image does not satisfy source modulus\");\n    }\n\n    std::size_t\
    \ source_degree() const { return columns_.size(); }\n    std::size_t target_degree()\
    \ const { return target_degree_; }\n\n    Element apply(const Element& a) const\
    \ {\n        if (a.size() != source_degree())\n            throw std::invalid_argument(\"\
    extension map: wrong source element size\");\n        Element y(target_degree_,\
    \ F(0));\n        for (std::size_t j = 0; j < source_degree(); ++j) add_scaled(y,\
    \ columns_[j], a[j]);\n        return y;\n    }\n\n    class PreimagePlan {\n\
    \        friend class PolynomialExtensionMap;\n        std::size_t s_, t_;\n \
    \       LinearConsistencyPlan<F> solver_;\n        explicit PreimagePlan(const\
    \ PolynomialExtensionMap& map)\n            : s_(map.source_degree()), t_(map.target_degree()),\
    \ solver_(s_, map.rows()) {}\n\n    public:\n        std::size_t rank() const\
    \ { return solver_.rank(); }\n        bool is_injective() const { return rank()\
    \ == s_; }\n        bool is_surjective() const { return rank() == t_; }\n\n  \
    \      // One preimage with free coordinates zero, or nullopt if outside the image.\n\
    \        std::optional<Element> preimage(const Element& y) const {\n         \
    \   auto answer = solver_.solve(y);\n            if (!answer.consistent) return\
    \ std::nullopt;\n            return std::move(answer.particular);\n        }\n\
    \        std::vector<Element> kernel_basis() const { return solver_.right_kernel();\
    \ }\n    };\n\n    // Optional: no matrix elimination is performed for forward-only\
    \ usage.\n    PreimagePlan preimage_plan() const { return PreimagePlan(*this);\
    \ }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/PolynomialExtensionField.hpp
  - daily/linear-algebra/LinearConsistencyPlan.hpp
  isVerificationFile: false
  path: daily/math/PolynomialExtensionMap.hpp
  requiredBy:
  - tests/field_extensions_interop.cpp
  - tests/polynomial_extension_map.cpp
  - tests/unified_field_extension.cpp
  - daily/math/FieldExtension.hpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PolynomialExtensionMap.hpp
layout: document
title: "\u751F\u6210\u5143\u306E\u50CF\u3092\u6307\u5B9A\u3059\u308B\u62E1\u5927\u4F53\
  \u306E\u5199\u50CF\u30FB\u57FA\u5E95\u5909\u63DB"
---

## 問題

同じ基礎体 $$F$$ 上の二つの表示 $$A=F[x]/(f), B=F[y]/(g)$$ と、$$x$$ の移し先 $$b\in B$$ が与えられる。
各 $$a\in A$$ に対して $$x=b$$ を代入した像を求める。逆向きには、与えられた $$v\in B$$ を表せる $$a$$ があるか判定し、あれば一つ返す。

例えば同じ有限体を異なる既約多項式で表したとき、生成元の像を一度指定すれば、両方の座標で値を読み書きできる。小さい体を大きい体に埋め込むときも同じ API を使う。

## API

両辺の型は `PolynomialExtensionField<F>`。基礎体 $$F$$ は正確な四則演算・等値比較ができる体とする。$$s=\deg f,\ t=\deg g$$。座標は低次から順に、移す前は長さ $$s$$、移した後は長さ $$t$$ のベクトルで渡す。

| 操作 | 結果 |
|---|---|
| `PolynomialExtensionMap<F> phi(A, B, b)` | $$f(b)=0$$ を検査し、$$1,b,\ldots,b^{s-1}$$ を準備。根を自動で探す操作ではない。 |
| `phi.apply(a)` | 上の列の $$a$$ による線形結合。 |
| `phi.source_degree(), phi.target_degree()` | それぞれ $$s,t$$。 |
| `auto p = phi.preimage_plan()` | 原像を繰り返し求める場合だけ消去を前計算する。 |
| `p.preimage(v)` | 原像を一つ返す。像の外なら `std::nullopt`。 |
| `p.rank(), p.is_injective(), p.is_surjective()` | 像の次元、単射か、全射か。 |
| `p.kernel_basis()` | 核の $$F$$-基底。原像全体は一つの原像にこの基底の線形結合を加えたもの。 |

$$f(b)\ne 0$$ または座標の長さ違いは `std::invalid_argument`。写像と原像用プランはいずれも構築時のオブジェクトを参照し続けない。

## なぜ正しいか

$$f(b)=0$$ なら、$$f$$ の倍数を足しても $$b$$ での評価値は変わらない。従ってこの置換は商の上で定まり、加算・乗算・単位元を保つ。$$f$$ が既約なら定義域は体なので単射であり、さらに $$s=t$$ なら同型となる。可約な法も使えるが、このときは単射とは限らない。

## 計算量

基礎体演算を単位とする。写像の構築は $$O(st^2)$$ 時間・$$O(st)$$ 空間、順方向の変換は $$O(st)$$ 時間。

逆向きのプランは $$r=\operatorname{rank}\phi$$ として $$O(rt(s+t))$$ 時間・$$O(t(s+t))$$ 空間。一つの原像は $$O(t^2+s)$$ 時間、核基底の列挙は $$O(s(1+s-r))$$ 時間。同型でなくても使用できる。

## 使用例

$$\mathbb F_3$$ 上で $$x^2+x+2=0$$ と $$y^2+1=0$$ は同じ9元体を定める。$$x\mapsto 1+y$$ を選ぶと、$$2+x$$ は $$y$$ に移る。

~~~cpp
#include "daily/math/ModInt.hpp"
#include "daily/math/PolynomialExtensionMap.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<3>;
    using K = PolynomialExtensionField<F>;
    K a({2, 1, 1}), b({1, 0, 1});
    PolynomialExtensionMap<F> phi(a, b, {1, 1});
    assert(phi.apply({2, 1}) == b.generator());
    auto p = phi.preimage_plan();
    assert(p.is_injective() && p.is_surjective());
    assert(p.preimage(b.generator()).value() == K::Element({2, 1}));
}
~~~
