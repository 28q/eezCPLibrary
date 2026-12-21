---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/ReedSolomonDecode.hpp
    title: "\u8AA4\u308A\u3092\u542B\u3080\u6A19\u672C\u70B9\u304B\u3089\u306E\u591A\
      \u9805\u5F0F\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/LinearConsistencyPlan.hpp
    title: "\u53F3\u8FBA\u3092\u53D6\u308A\u66FF\u3048\u308B\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F\u3068\u77DB\u76FE\u8A3C\u660E"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/NonAdjacentForm.hpp
    title: "\u975E\u96A3\u63A5\u306A\u7B26\u53F7\u4ED8\u304D\u4E8C\u9032\u5C55\u958B"
  - icon: ':warning:'
    path: daily/optimization/LargeTargetCoinChange.hpp
    title: "\u5927\u304D\u306A\u91D1\u984D\u306E\u6700\u5C11\u679A\u6570\u786C\u8CA8\
      \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/ReedSolomonDecode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ReedSolomonDecode.hpp.html\n\
    #line 2 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass DenseMatrix {\n    std::size_t rows_, cols_;\n    std::vector<T> data_;\n\
    \npublic:\n    DenseMatrix(std::size_t n, std::size_t m, const T& fill = T{})\
    \ : rows_(n), cols_(m) {\n        if (m && n > data_.max_size() / m) throw std::length_error(\"\
    matrix too large\");\n        data_.assign(n * m, fill);\n    }\n    std::size_t\
    \ rows() const { return rows_; }\n    std::size_t cols() const { return cols_;\
    \ }\n    typename std::vector<T>::reference operator()(std::size_t i, std::size_t\
    \ j) {\n        assert(i < rows_ && j < cols_);\n        return data_[i * cols_\
    \ + j];\n    }\n    typename std::vector<T>::const_reference operator()(std::size_t\
    \ i, std::size_t j) const {\n        assert(i < rows_ && j < cols_);\n       \
    \ return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class T, class Add = std::plus<T>,\
    \ class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_product(const DenseMatrix<T>&\
    \ a, const DenseMatrix<T>& b,\n                              T zero = T{}, Add\
    \ add = {}, Mul mul = {}) {\n    if (a.cols() != b.rows()) throw std::invalid_argument(\"\
    matrix product dimensions\");\n    DenseMatrix<T> c(a.rows(), b.cols(), zero);\n\
    \    for (std::size_t i = 0; i < a.rows(); ++i)\n        for (std::size_t k =\
    \ 0; k < a.cols(); ++k)\n            for (std::size_t j = 0; j < b.cols(); ++j)\n\
    \                c(i, j) = add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n\
    }\n\ntemplate<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\n\
    DenseMatrix<T> matrix_power(DenseMatrix<T> a, std::uint64_t k, T zero = T{},\n\
    \                            T one = T{1}, Add add = {}, Mul mul = {}) {\n   \
    \ if (a.rows() != a.cols()) throw std::invalid_argument(\"matrix power needs square\
    \ matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(), zero);\n    for (std::size_t\
    \ i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for (; k; k >>= 1) {\n       \
    \ if (k & 1) r = matrix_product(r, a, zero, add, mul);\n        if (k > 1) a =\
    \ matrix_product(a, a, zero, add, mul);\n    }\n    return r;\n}\n\n}  // namespace\
    \ eez::daily\n#line 5 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <algorithm>\n#line 7 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <limits>\n#include <optional>\n#line 10 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n#include <utility>\n#line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct FieldReduction {\n    DenseMatrix<T>\
    \ matrix;\n    std::vector<std::size_t> pivots;\n    std::optional<T> determinant;\
    \  // Present iff the coefficient block is square.\n};\n\ntemplate<class T>\n\
    FieldReduction<T> field_rref(DenseMatrix<T> a, std::size_t variables) {\n    if\
    \ (variables > a.cols()) throw std::invalid_argument(\"invalid coefficient width\"\
    );\n    std::vector<std::size_t> pivots;\n    T det{1};\n    for (std::size_t\
    \ c = 0; c < variables && pivots.size() < a.rows(); ++c) {\n        const auto\
    \ r = pivots.size();\n        auto p = r;\n        while (p < a.rows() && a(p,\
    \ c) == T{}) ++p;\n        if (p == a.rows()) continue;\n        if (p != r) {\n\
    \            for (std::size_t j = c; j < a.cols(); ++j) std::swap(a(p, j), a(r,\
    \ j));\n            det = T{} - det;\n        }\n        const T d = a(r, c),\
    \ inv = T{1} / d;\n        det = det * d;\n        for (std::size_t j = c; j <\
    \ a.cols(); ++j) a(r, j) = a(r, j) * inv;\n        for (std::size_t i = 0; i <\
    \ a.rows(); ++i) {\n            if (i == r || a(i, c) == T{}) continue;\n    \
    \        const T f = a(i, c);\n            for (std::size_t j = c; j < a.cols();\
    \ ++j) a(i, j) = a(i, j) - f * a(r, j);\n        }\n        pivots.push_back(c);\n\
    \    }\n    std::optional<T> determinant;\n    if (a.rows() == variables) determinant\
    \ = pivots.size() == variables ? det : T{};\n    return {std::move(a), std::move(pivots),\
    \ determinant};\n}\n\ntemplate<class T>\nFieldReduction<T> field_rref(DenseMatrix<T>\
    \ a) {\n    auto cols = a.cols();\n    return field_rref(std::move(a), cols);\n\
    }\n\ntemplate<class T>\nstruct FieldSolutions {\n    std::vector<T> particular;\n\
    \    std::vector<std::vector<T>> nullspace;\n};\n\ntemplate<class T>\nstd::optional<FieldSolutions<T>>\
    \ field_solve(const DenseMatrix<T>& a, const std::vector<T>& b) {\n    if (b.size()\
    \ != a.rows()) throw std::invalid_argument(\"right-hand side size\");\n    const\
    \ auto m = a.cols();\n    if (m == std::numeric_limits<std::size_t>::max()) throw\
    \ std::length_error(\"matrix too wide\");\n    DenseMatrix<T> aug(a.rows(), m\
    \ + 1);\n    for (std::size_t i = 0; i < a.rows(); ++i) {\n        for (std::size_t\
    \ j = 0; j < m; ++j) aug(i, j) = a(i, j);\n        aug(i, m) = b[i];\n    }\n\
    \    auto r = field_rref(std::move(aug), m);\n    const auto rank = r.pivots.size();\n\
    \    for (std::size_t i = rank; i < a.rows(); ++i)\n        if (r.matrix(i, m)\
    \ != T{}) return std::nullopt;\n    FieldSolutions<T> s;\n    s.particular.resize(m);\n\
    \    for (std::size_t i = 0; i < rank; ++i) s.particular[r.pivots[i]] = r.matrix(i,\
    \ m);\n    for (std::size_t j = 0, i = 0; j < m; ++j) {\n        if (i < rank\
    \ && r.pivots[i] == j) { ++i; continue; }\n        auto& v = s.nullspace.emplace_back(m);\n\
    \        v[j] = T{1};\n        for (std::size_t p = 0; p < rank; ++p) v[r.pivots[p]]\
    \ = T{} - r.matrix(p, j);\n    }\n    return s;\n}\n\ntemplate<class T>\nstd::optional<DenseMatrix<T>>\
    \ field_inverse(const DenseMatrix<T>& a) {\n    const auto n = a.rows();\n   \
    \ if (n != a.cols()) throw std::invalid_argument(\"inverse needs square matrix\"\
    );\n    if (n > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error(\"\
    matrix too wide\");\n    DenseMatrix<T> aug(n, n * 2);\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        for (std::size_t j = 0; j < n; ++j) aug(i, j) =\
    \ a(i, j);\n        aug(i, i + n) = T{1};\n    }\n    auto r = field_rref(std::move(aug),\
    \ n);\n    if (r.pivots.size() != n) return std::nullopt;\n    DenseMatrix<T>\
    \ inv(n, n);\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < n; ++j) inv(i, j) = r.matrix(i, j + n);\n    return inv;\n}\n\n}\
    \  // namespace eez::daily\n#line 6 \"daily/fps/ReedSolomonDecode.hpp\"\n#include\
    \ <span>\n#line 10 \"daily/fps/ReedSolomonDecode.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct ReedSolomonDecoded {\n    std::vector<F> coefficients;\n\
    \    std::vector<std::size_t> errors;\n};\n\n// Recover a degree < k polynomial\
    \ from >= k+2e samples with <= e errors.\ntemplate<class F>\nstd::optional<ReedSolomonDecoded<F>>\
    \ reed_solomon_decode(std::span<const F> x,\n    std::span<const F> y,std::size_t\
    \ k,std::size_t e) {\n    const auto n=x.size();\n    if(y.size()!=n || !k ||\
    \ k>n || e>(n-k)/2)\n        throw std::invalid_argument(\"invalid Reed-Solomon\
    \ decode dimensions\");\n    for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<i;++j)\n\
    \        if(x[i]==x[j]) throw std::invalid_argument(\"duplicate Reed-Solomon evaluation\
    \ point\");\n    const auto qsize=k+e,vars=qsize+e;\n    if(vars>=std::vector<F>().max_size())\n\
    \        throw std::length_error(\"Reed-Solomon system too large\");\n    DenseMatrix<F>\
    \ a(n,vars+1);\n    const F zero{0},one{1};\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        auto p=one;\n        for(std::size_t j=0;j<qsize;++j) {\n       \
    \     a(i,j)=p;\n            if(j<e) a(i,qsize+j)=zero-y[i]*p;\n            if(j==e)\
    \ a(i,vars)=y[i]*p;\n            p=p*x[i];\n        }\n    }\n    const auto reduced=field_rref(std::move(a),vars);\n\
    \    const auto r=reduced.pivots.size();\n    for(auto i=r;i<n;++i) if(!(reduced.matrix(i,vars)==zero))\
    \ return std::nullopt;\n    std::vector<F> q(qsize,zero),locator(e+1,zero);\n\
    \    locator[e]=one;\n    for(std::size_t i=0;i<r;++i) {\n        const auto j=reduced.pivots[i];\n\
    \        const auto v=reduced.matrix(i,vars);\n        if(j<qsize) q[j]=v;\n \
    \       else locator[j-qsize]=v;\n    }\n    ReedSolomonDecoded<F> out{std::vector<F>(k,zero),{}};\n\
    \    for(auto i=k;i-- >0;) {\n        const auto t=q[e+i];\n        out.coefficients[i]=t;\n\
    \        for(std::size_t j=0;j<e;++j) q[i+j]=q[i+j]-t*locator[j];\n    }\n   \
    \ for(std::size_t j=0;j<e;++j) if(!(q[j]==zero)) return std::nullopt;\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        F v{0};\n        for(auto j=k;j-- >0;) v=v*x[i]+out.coefficients[j];\n\
    \        if(!(v==y[i])) {\n            out.errors.push_back(i);\n            if(out.errors.size()>e)\
    \ return std::nullopt;\n        }\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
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
    };\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/NonAdjacentForm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/NonAdjacentForm.hpp.html\n\
    #line 6 \"daily/math/NonAdjacentForm.hpp\"\n\nnamespace eez::daily {\nstruct SignedBinaryDigit\
    \ {\n    unsigned bit;\n    std::int64_t digit;\n};\n\n// n=sum(digit*2^bit),\
    \ nonzero digits separated by at least width positions.\ninline std::vector<SignedBinaryDigit>\
    \ non_adjacent_form(std::uint64_t n,unsigned width=2) {\n    using U=std::uint64_t;\n\
    \    using I=std::int64_t;\n    if(width<2 || width>64) throw std::invalid_argument(\"\
    invalid signed binary window width\");\n    const auto mask=width==64?~U{0}:(U{1}<<width)-1,half=U{1}<<(width-1);\n\
    \    std::vector<SignedBinaryDigit> out;\n    for(unsigned bit=0;n;++bit) {\n\
    \        if(!(n&1)) { n>>=1;continue; }\n        const auto r=n&mask;\n      \
    \  if(r<half) {\n            out.push_back({bit,static_cast<I>(r)});\n       \
    \     n=(n-r)>>1;\n        } else {\n            const auto magnitude=(U{0}-r)&mask;\n\
    \            out.push_back({bit,-static_cast<I>(magnitude)});\n            //\
    \ n and magnitude are odd; their sum may require a 65th bit.\n            n=(n>>1)+(magnitude>>1)+1;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/optimization/LargeTargetCoinChange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LargeTargetCoinChange.hpp.html\n\
    #line 7 \"daily/optimization/LargeTargetCoinChange.hpp\"\n#include <numeric>\n\
    #include <set>\n#line 10 \"daily/optimization/LargeTargetCoinChange.hpp\"\n#include\
    \ <tuple>\n#line 13 \"daily/optimization/LargeTargetCoinChange.hpp\"\n\nnamespace\
    \ eez::daily {\n\nenum class CoinChangeStatus { Optimal, Impossible, OutsideBudget\
    \ };\nstruct CoinChangeCount { CoinChangeStatus status; std::uint64_t count=0;\
    \ };\nstruct CoinChangePlan {\n    CoinChangeCount summary;\n    std::vector<std::pair<std::uint64_t,std::uint64_t>>\
    \ denomination_counts;\n};\n\nclass LargeTargetCoinChange {\n    using U=std::uint64_t;\n\
    \    using I=std::size_t;\n    static constexpr auto inf=std::numeric_limits<U>::max();\n\
    \    struct Label { U deficit=inf, paid=inf; I coin=0; };\n    U gcd_=0,mod_=0;\n\
    \    std::vector<U> coins_,dp_;\n    std::vector<I> choice_;\n    std::vector<Label>\
    \ dist_;\n\npublic:\n    // small_limit is expressed in units of gcd(denominations).\n\
    \    LargeTargetCoinChange(std::vector<U> denominations,I residue_budget=100000,I\
    \ small_limit=100000)\n        : coins_(std::move(denominations)) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(coins_.empty() || small_limit>=dp_.max_size()) throw std::invalid_argument(\"\
    invalid coin-change bounds\");\n        for(auto c:coins_) {\n            if(!c)\
    \ throw std::invalid_argument(\"coin denomination must be positive\");\n     \
    \       gcd_=std::gcd(gcd_,c);\n        }\n        std::sort(coins_.begin(),coins_.end());\n\
    \        coins_.erase(std::unique(coins_.begin(),coins_.end()),coins_.end());\n\
    \        for(auto& c:coins_) c/=gcd_;\n        mod_=coins_.back();\n        if(mod_>std::numeric_limits<std::uint32_t>::max()\
    \ || mod_>residue_budget)\n            throw std::length_error(\"coin-change residue\
    \ budget exceeded\");\n        dist_.resize(static_cast<I>(mod_));\n        dist_[0]={0,0,0};\n\
    \        using Entry=std::tuple<U,U,U>;\n        std::set<Entry> queue;\n    \
    \    queue.emplace(0,0,0);\n        while(!queue.empty()) {\n            const\
    \ auto [def,paid,r]=*queue.begin();\n            queue.erase(queue.begin());\n\
    \            for(I j=0;j+1<coins_.size();++j) {\n                const auto c=coins_[j],v=(r+c)%mod_,nd=def+mod_-c,np=paid+c;\n\
    \                auto& cur=dist_[v];\n                if(std::pair{nd,np}>=std::pair{cur.deficit,cur.paid})\
    \ continue;\n                if(cur.deficit!=inf) queue.erase({cur.deficit,cur.paid,v});\n\
    \                cur={nd,np,j};\n                queue.emplace(nd,np,v);\n   \
    \         }\n        }\n        dp_.assign(small_limit+1,inf);\n        choice_.resize(small_limit+1);\n\
    \        dp_[0]=0;\n        for(I x=1;x<=small_limit;++x) for(I j=0;j<coins_.size()\
    \ && coins_[j]<=x;++j) {\n            const auto from=dp_[x-coins_[j]];\n    \
    \        if(from!=inf && from+1<dp_[x]) { dp_[x]=from+1;choice_[x]=j; }\n    \
    \    }\n    }\n\n    CoinChangeCount minimum_count(U amount) const {\n       \
    \ using S=CoinChangeStatus;\n        if(amount%gcd_) return {S::Impossible};\n\
    \        const auto x=amount/gcd_;\n        const auto& l=dist_[x%mod_];\n   \
    \     if(l.deficit==inf) return {S::Impossible};\n        if(x>=l.paid) return\
    \ {S::Optimal,(x-l.paid)/mod_+(l.deficit+l.paid)/mod_};\n        if(x>=dp_.size())\
    \ return {S::OutsideBudget};\n        return dp_[x]==inf?CoinChangeCount{S::Impossible}:CoinChangeCount{S::Optimal,dp_[x]};\n\
    \    }\n\n    CoinChangePlan representation(U amount) const {\n        const auto\
    \ out=minimum_count(amount);\n        CoinChangePlan plan{out,{}};\n        if(out.status!=CoinChangeStatus::Optimal)\
    \ return plan;\n        auto x=amount/gcd_;\n        std::vector<U> count(coins_.size(),0);\n\
    \        auto r=x%mod_;\n        if(x>=dist_[r].paid) {\n            count.back()=(x-dist_[r].paid)/mod_;\n\
    \            while(r) {\n                const auto j=dist_[r].coin;\n       \
    \         ++count[j];\n                r=(r+mod_-coins_[j])%mod_;\n          \
    \  }\n        } else {\n            while(x) {\n                const auto j=choice_[x];\n\
    \                ++count[j];x-=coins_[j];\n            }\n        }\n        for(I\
    \ j=0;j<coins_.size();++j) if(count[j])\n            plan.denomination_counts.push_back({coins_[j]*gcd_,count[j]});\n\
    \        return plan;\n    }\n};\n}  // namespace eez::daily\n#line 6 \"tests/daily_certificates_and_digits.cpp\"\
    \n\n#line 14 \"tests/daily_certificates_and_digits.cpp\"\n#include <random>\n\
    #line 16 \"tests/daily_certificates_and_digits.cpp\"\n\nusing namespace eez::daily;\n\
    using I=std::size_t;\nusing U=std::uint64_t;\nusing F=ModInt<101>;\nusing F3=ModInt<3>;\n\
    using F5=ModInt<5>;\n\ntemplate<class T>\nT value(const std::vector<T>& a,T x)\
    \ {\n    T v=0;\n    for(auto i=a.size();i-- >0;) v=v*x+a[i];\n    return v;\n\
    }\n\nvoid check_digits(U n,unsigned width) {\n    const auto terms=non_adjacent_form(n,width);\n\
    \    U low=0,high=0;\n    unsigned previous=0;\n    for(I i=0;i<terms.size();++i)\
    \ {\n        const auto [bit,d]=terms[i];\n        assert(bit<=64 && (!i || bit-previous>=width));\n\
    \        assert((d%2!=0) && d!=std::numeric_limits<std::int64_t>::min());\n  \
    \      const U mag=d<0?U{0}-static_cast<U>(d):static_cast<U>(d);\n        assert(mag<(U{1}<<(width-1)));\n\
    \        const U lo=bit>=64?0:mag<<bit;\n        const U hi=bit>=64?mag<<(bit-64):bit?mag>>(64-bit):0;\n\
    \        if(d>0) { low+=lo;high+=hi+(low<lo); }\n        else { high-=hi+(low<lo);low-=lo;\
    \ }\n        previous=bit;\n    }\n    assert(low==n && high==0);\n}\n\nint main()\
    \ {\n    std::mt19937_64 rng(589273);\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    for(int rep=0;rep<850;++rep) {\n        const I n=rng()%8,m=rng()%7;\n  \
    \      using V=std::vector<F3>;\n        std::vector<V> a(n,V(m));\n        for(auto&\
    \ row:a) for(auto& x:row) x=F3(rng());\n        const LinearConsistencyPlan<F3>\
    \ plan(m,a);\n        const auto apply=[&](const V& x) {\n            V y(n);\n\
    \            for(I i=0;i<n;++i) y[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),F3(0));\n\
    \            return y;\n        };\n        const auto left=plan.left_kernel(),right=plan.right_kernel();\n\
    \        assert(left.size()+plan.rank()==n && right.size()+plan.rank()==m);\n\
    \        for(const auto& x:right) assert(apply(x)==V(n));\n        for(const auto&\
    \ y:left) for(I j=0;j<m;++j) {\n            F3 s=0;\n            for(I i=0;i<n;++i)\
    \ s+=y[i]*a[i][j];\n            assert(s==F3(0));\n        }\n        for(int\
    \ test=0;test<4;++test) {\n            V b(n),x(m);\n            for(auto& xj:x)\
    \ xj=F3(rng());\n            if(test&1) b=apply(x);\n            else for(auto&\
    \ v:b) v=F3(rng());\n            U all=1,count=0;\n            for(I i=0;i<m;++i)\
    \ all*=3;\n            for(U t=0;t<all;++t) {\n                U w=t;\n      \
    \          for(auto& v:x) { v=F3(w%3);w/=3; }\n                count+=apply(x)==b;\n\
    \            }\n            const auto s=plan.solve(b);\n            assert(s.consistent==(count!=0));\n\
    \            if(s.consistent) {\n                assert(apply(s.particular)==b);\n\
    \                U expected=1;\n                for(I i=0;i<right.size();++i)\
    \ expected*=3;\n                assert(count==expected);\n            } else {\n\
    \                const auto& y=s.contradiction;\n                assert(std::inner_product(y.begin(),y.end(),b.begin(),F3(0))==F3(1));\n\
    \                for(I j=0;j<m;++j) {\n                    F3 s0=0;\n        \
    \            for(I i=0;i<n;++i) s0+=y[i]*a[i][j];\n                    assert(s0==F3(0));\n\
    \                }\n            }\n        }\n    }\n\n    for(int rep=0;rep<1100;++rep)\
    \ {\n        const I k=1+rng()%14,e=rng()%7,n=k+2*e+rng()%6;\n        std::vector<F>\
    \ x(n),y(n),a(k);\n        std::iota(x.begin(),x.end(),0);\n        std::shuffle(x.begin(),x.end(),rng);\n\
    \        for(auto& v:a) v=F(rng());\n        for(I i=0;i<n;++i) y[i]=value(a,x[i]);\n\
    \        std::vector<I> ids(n);\n        std::iota(ids.begin(),ids.end(),I{0});\n\
    \        std::shuffle(ids.begin(),ids.end(),rng);\n        ids.resize(rng()%(e+1));\n\
    \        std::sort(ids.begin(),ids.end());\n        for(auto i:ids) y[i]+=F(1+rng()%100);\n\
    \        const auto got=reed_solomon_decode<F>(x,y,k,e).value();\n        assert(got.coefficients==a\
    \ && got.errors==ids);\n    }\n    {\n        const std::vector<F5> x{0,1,2,3,4};\n\
    \        std::vector<F5> y(5);\n        for(U id=0;id<3125;++id) {\n         \
    \   U val=id;\n            for(auto& a:y) { a=F5(val%5);val/=5; }\n          \
    \  std::optional<std::vector<F5>> want;\n            for(unsigned i=0;i<5;++i)\
    \ for(unsigned j=0;j<5;++j) {\n                unsigned diff=0;\n            \
    \    for(I k=0;k<5;++k) diff+=F5(i)+F5(j)*x[k]!=y[k];\n                if(diff<=1)\
    \ { assert(!want);want=std::vector<F5>{F5(i),F5(j)}; }\n            }\n      \
    \      const auto got=reed_solomon_decode<F5>(x,y,2,1);\n            assert(bool(want)==bool(got));\n\
    \            if(got) assert(got->coefficients==*want);\n        }\n    }\n\n \
    \   for(int rep=0;rep<1200;++rep) {\n        std::vector<U> coins(1+rng()%8);\n\
    \        for(auto& c:coins) c=1+rng()%65;\n        const U gcd=std::accumulate(coins.begin(),coins.end(),U{0},[](U\
    \ x,U y){return std::gcd(x,y);});\n        const auto maxc=*std::max_element(coins.begin(),coins.end())/gcd;\n\
    \        const LargeTargetCoinChange index(coins,100,60);\n        const I n=2900;\n\
    \        std::vector<U> want(n+1,max);\n        want[0]=0;\n        for(I x=1;x<=n;++x)\
    \ for(auto c:coins) if(c<=x && want[x-c]!=max)\n            want[x]=std::min(want[x],want[x-c]+1);\n\
    \        for(I x=0;x<=n;++x) {\n            const auto got=index.minimum_count(x);\n\
    \            if(got.status==CoinChangeStatus::OutsideBudget) {\n             \
    \   assert(x%gcd==0 && x>60*gcd && x/gcd<maxc*maxc);\n                continue;\n\
    \            }\n            assert((got.status==CoinChangeStatus::Optimal)==(want[x]!=max));\n\
    \            if(got.status==CoinChangeStatus::Optimal) {\n                assert(got.count==want[x]);\n\
    \                if(x%71==0) {\n                    const auto plan=index.representation(x);\n\
    \                    U amount=0,count=0;\n                    for(const auto&\
    \ [coin,k]:plan.denomination_counts) {\n                        assert(std::find(coins.begin(),coins.end(),coin)!=coins.end());\n\
    \                        amount+=coin*k;count+=k;\n                    }\n   \
    \                 assert(amount==x && count==want[x]);\n                }\n  \
    \          }\n        }\n    }\n    {\n        const LargeTargetCoinChange a({1,8,10},10,0);\n\
    \        assert(a.minimum_count(2).status==CoinChangeStatus::OutsideBudget);\n\
    \        const LargeTargetCoinChange b({1,2},2,0);\n        const auto r=b.representation(max);\n\
    \        assert(r.summary.count==(U{1}<<63));\n        assert(r.denomination_counts.size()==2\
    \ && r.denomination_counts[0].second==1);\n        const LargeTargetCoinChange\
    \ c({max},1,0);\n        assert(c.minimum_count(max).count==1 && c.minimum_count(max-1).status==CoinChangeStatus::Impossible);\n\
    \    }\n\n    std::vector<unsigned> shortest(10001);\n    shortest[1]=1;\n   \
    \ for(U i=2;i<shortest.size();++i) {\n        shortest[i]=i%2?1+std::min(shortest[i/2],shortest[i/2+1]):shortest[i/2];\n\
    \        assert(non_adjacent_form(i).size()==shortest[i]);\n    }\n    for(unsigned\
    \ width=2;width<=64;++width) {\n        check_digits(0,width);check_digits(max,width);\n\
    \        for(int t=0;t<210;++t) check_digits(rng(),width);\n    }\n}\n"
  code: "#include \"../daily/fps/ReedSolomonDecode.hpp\"\n#include \"../daily/linear-algebra/LinearConsistencyPlan.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/NonAdjacentForm.hpp\"\
    \n#include \"../daily/optimization/LargeTargetCoinChange.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <random>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing I=std::size_t;\nusing U=std::uint64_t;\n\
    using F=ModInt<101>;\nusing F3=ModInt<3>;\nusing F5=ModInt<5>;\n\ntemplate<class\
    \ T>\nT value(const std::vector<T>& a,T x) {\n    T v=0;\n    for(auto i=a.size();i--\
    \ >0;) v=v*x+a[i];\n    return v;\n}\n\nvoid check_digits(U n,unsigned width)\
    \ {\n    const auto terms=non_adjacent_form(n,width);\n    U low=0,high=0;\n \
    \   unsigned previous=0;\n    for(I i=0;i<terms.size();++i) {\n        const auto\
    \ [bit,d]=terms[i];\n        assert(bit<=64 && (!i || bit-previous>=width));\n\
    \        assert((d%2!=0) && d!=std::numeric_limits<std::int64_t>::min());\n  \
    \      const U mag=d<0?U{0}-static_cast<U>(d):static_cast<U>(d);\n        assert(mag<(U{1}<<(width-1)));\n\
    \        const U lo=bit>=64?0:mag<<bit;\n        const U hi=bit>=64?mag<<(bit-64):bit?mag>>(64-bit):0;\n\
    \        if(d>0) { low+=lo;high+=hi+(low<lo); }\n        else { high-=hi+(low<lo);low-=lo;\
    \ }\n        previous=bit;\n    }\n    assert(low==n && high==0);\n}\n\nint main()\
    \ {\n    std::mt19937_64 rng(589273);\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    for(int rep=0;rep<850;++rep) {\n        const I n=rng()%8,m=rng()%7;\n  \
    \      using V=std::vector<F3>;\n        std::vector<V> a(n,V(m));\n        for(auto&\
    \ row:a) for(auto& x:row) x=F3(rng());\n        const LinearConsistencyPlan<F3>\
    \ plan(m,a);\n        const auto apply=[&](const V& x) {\n            V y(n);\n\
    \            for(I i=0;i<n;++i) y[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),F3(0));\n\
    \            return y;\n        };\n        const auto left=plan.left_kernel(),right=plan.right_kernel();\n\
    \        assert(left.size()+plan.rank()==n && right.size()+plan.rank()==m);\n\
    \        for(const auto& x:right) assert(apply(x)==V(n));\n        for(const auto&\
    \ y:left) for(I j=0;j<m;++j) {\n            F3 s=0;\n            for(I i=0;i<n;++i)\
    \ s+=y[i]*a[i][j];\n            assert(s==F3(0));\n        }\n        for(int\
    \ test=0;test<4;++test) {\n            V b(n),x(m);\n            for(auto& xj:x)\
    \ xj=F3(rng());\n            if(test&1) b=apply(x);\n            else for(auto&\
    \ v:b) v=F3(rng());\n            U all=1,count=0;\n            for(I i=0;i<m;++i)\
    \ all*=3;\n            for(U t=0;t<all;++t) {\n                U w=t;\n      \
    \          for(auto& v:x) { v=F3(w%3);w/=3; }\n                count+=apply(x)==b;\n\
    \            }\n            const auto s=plan.solve(b);\n            assert(s.consistent==(count!=0));\n\
    \            if(s.consistent) {\n                assert(apply(s.particular)==b);\n\
    \                U expected=1;\n                for(I i=0;i<right.size();++i)\
    \ expected*=3;\n                assert(count==expected);\n            } else {\n\
    \                const auto& y=s.contradiction;\n                assert(std::inner_product(y.begin(),y.end(),b.begin(),F3(0))==F3(1));\n\
    \                for(I j=0;j<m;++j) {\n                    F3 s0=0;\n        \
    \            for(I i=0;i<n;++i) s0+=y[i]*a[i][j];\n                    assert(s0==F3(0));\n\
    \                }\n            }\n        }\n    }\n\n    for(int rep=0;rep<1100;++rep)\
    \ {\n        const I k=1+rng()%14,e=rng()%7,n=k+2*e+rng()%6;\n        std::vector<F>\
    \ x(n),y(n),a(k);\n        std::iota(x.begin(),x.end(),0);\n        std::shuffle(x.begin(),x.end(),rng);\n\
    \        for(auto& v:a) v=F(rng());\n        for(I i=0;i<n;++i) y[i]=value(a,x[i]);\n\
    \        std::vector<I> ids(n);\n        std::iota(ids.begin(),ids.end(),I{0});\n\
    \        std::shuffle(ids.begin(),ids.end(),rng);\n        ids.resize(rng()%(e+1));\n\
    \        std::sort(ids.begin(),ids.end());\n        for(auto i:ids) y[i]+=F(1+rng()%100);\n\
    \        const auto got=reed_solomon_decode<F>(x,y,k,e).value();\n        assert(got.coefficients==a\
    \ && got.errors==ids);\n    }\n    {\n        const std::vector<F5> x{0,1,2,3,4};\n\
    \        std::vector<F5> y(5);\n        for(U id=0;id<3125;++id) {\n         \
    \   U val=id;\n            for(auto& a:y) { a=F5(val%5);val/=5; }\n          \
    \  std::optional<std::vector<F5>> want;\n            for(unsigned i=0;i<5;++i)\
    \ for(unsigned j=0;j<5;++j) {\n                unsigned diff=0;\n            \
    \    for(I k=0;k<5;++k) diff+=F5(i)+F5(j)*x[k]!=y[k];\n                if(diff<=1)\
    \ { assert(!want);want=std::vector<F5>{F5(i),F5(j)}; }\n            }\n      \
    \      const auto got=reed_solomon_decode<F5>(x,y,2,1);\n            assert(bool(want)==bool(got));\n\
    \            if(got) assert(got->coefficients==*want);\n        }\n    }\n\n \
    \   for(int rep=0;rep<1200;++rep) {\n        std::vector<U> coins(1+rng()%8);\n\
    \        for(auto& c:coins) c=1+rng()%65;\n        const U gcd=std::accumulate(coins.begin(),coins.end(),U{0},[](U\
    \ x,U y){return std::gcd(x,y);});\n        const auto maxc=*std::max_element(coins.begin(),coins.end())/gcd;\n\
    \        const LargeTargetCoinChange index(coins,100,60);\n        const I n=2900;\n\
    \        std::vector<U> want(n+1,max);\n        want[0]=0;\n        for(I x=1;x<=n;++x)\
    \ for(auto c:coins) if(c<=x && want[x-c]!=max)\n            want[x]=std::min(want[x],want[x-c]+1);\n\
    \        for(I x=0;x<=n;++x) {\n            const auto got=index.minimum_count(x);\n\
    \            if(got.status==CoinChangeStatus::OutsideBudget) {\n             \
    \   assert(x%gcd==0 && x>60*gcd && x/gcd<maxc*maxc);\n                continue;\n\
    \            }\n            assert((got.status==CoinChangeStatus::Optimal)==(want[x]!=max));\n\
    \            if(got.status==CoinChangeStatus::Optimal) {\n                assert(got.count==want[x]);\n\
    \                if(x%71==0) {\n                    const auto plan=index.representation(x);\n\
    \                    U amount=0,count=0;\n                    for(const auto&\
    \ [coin,k]:plan.denomination_counts) {\n                        assert(std::find(coins.begin(),coins.end(),coin)!=coins.end());\n\
    \                        amount+=coin*k;count+=k;\n                    }\n   \
    \                 assert(amount==x && count==want[x]);\n                }\n  \
    \          }\n        }\n    }\n    {\n        const LargeTargetCoinChange a({1,8,10},10,0);\n\
    \        assert(a.minimum_count(2).status==CoinChangeStatus::OutsideBudget);\n\
    \        const LargeTargetCoinChange b({1,2},2,0);\n        const auto r=b.representation(max);\n\
    \        assert(r.summary.count==(U{1}<<63));\n        assert(r.denomination_counts.size()==2\
    \ && r.denomination_counts[0].second==1);\n        const LargeTargetCoinChange\
    \ c({max},1,0);\n        assert(c.minimum_count(max).count==1 && c.minimum_count(max-1).status==CoinChangeStatus::Impossible);\n\
    \    }\n\n    std::vector<unsigned> shortest(10001);\n    shortest[1]=1;\n   \
    \ for(U i=2;i<shortest.size();++i) {\n        shortest[i]=i%2?1+std::min(shortest[i/2],shortest[i/2+1]):shortest[i/2];\n\
    \        assert(non_adjacent_form(i).size()==shortest[i]);\n    }\n    for(unsigned\
    \ width=2;width<=64;++width) {\n        check_digits(0,width);check_digits(max,width);\n\
    \        for(int t=0;t<210;++t) check_digits(rng(),width);\n    }\n}\n"
  dependsOn:
  - daily/fps/ReedSolomonDecode.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/linear-algebra/LinearConsistencyPlan.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/NonAdjacentForm.hpp
  - daily/optimization/LargeTargetCoinChange.hpp
  isVerificationFile: false
  path: tests/daily_certificates_and_digits.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_certificates_and_digits.cpp
layout: document
redirect_from:
- /library/tests/daily_certificates_and_digits.cpp
- /library/tests/daily_certificates_and_digits.cpp.html
title: tests/daily_certificates_and_digits.cpp
---
