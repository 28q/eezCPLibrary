---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/BandedLinearSystem.hpp
    title: "\u5E2F\u884C\u5217\u306E\u884C\u5217\u5F0F\u3068\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/BernoulliNumbers.hpp
    title: "Bernoulli \u6570\u3068\u7D2F\u4E57\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/JosephusSurvivor.hpp
    title: "\u30E8\u30BB\u30D5\u30B9\u554F\u984C\uFF08\u5186\u74B0\u4E0A\u306E k \u756A\
      \u76EE\u9664\u53BB\u5F8C\u306E\u6700\u5F8C\u306E\u6DFB\u5B57\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/NecklaceBraceletCount.hpp
    title: "\u56DE\u8EE2\u30FB\u53CD\u8EE2\u3092\u540C\u4E00\u8996\u3057\u305F\u74B0\
      \u72B6\u5F69\u8272\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/BandedLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BandedLinearSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Row i stores the clipped columns\
    \ [max(0,i-lower), min(n,i+upper+1)).\ntemplate<class F>\nclass BandedLinearSystem\
    \ {\n    struct Step {\n        std::size_t pivot = 0;\n        F inverse = F{0};\n\
    \        std::vector<F> factors;\n    };\n    std::vector<Step> steps_;\n    std::vector<std::map<std::size_t,F>>\
    \ u_;\n    F det_{1};\npublic:\n    BandedLinearSystem(const std::vector<std::vector<F>>&\
    \ rows, std::size_t lower, std::size_t upper)\n        : steps_(rows.size()),\
    \ u_(rows.size()) {\n        const auto n = rows.size();\n        const F zero{0};\n\
    \        for (std::size_t i=0; i<n; ++i) {\n            const auto begin = i -\
    \ std::min(i,lower), end = i + 1 + std::min(n-i-1,upper);\n            if (rows[i].size()\
    \ != end-begin) throw std::invalid_argument(\"incorrect band row length\");\n\
    \            for (std::size_t j=begin; j<end; ++j)\n                if (!(rows[i][j-begin]==zero))\
    \ u_[i].emplace_hint(u_[i].end(),j,rows[i][j-begin]);\n        }\n        for\
    \ (std::size_t i=0; i<n; ++i) {\n            const auto end = i+1+std::min(n-i-1,lower);\n\
    \            auto p=i;\n            while(p<end && !u_[p].contains(i)) ++p;\n\
    \            if(p==end) { det_=zero; return; }\n            if(p!=i) {\n     \
    \           u_[i].swap(u_[p]);\n                det_=zero-det_;\n            }\n\
    \            auto& step=steps_[i];\n            const auto pivot=u_[i].find(i);\n\
    \            det_=det_*pivot->second;\n            step.pivot=p;\n           \
    \ step.inverse=F{1}/pivot->second;\n            step.factors.assign(end-i-1,zero);\n\
    \            for(auto j=i+1;j<end;++j) {\n                const auto a=u_[j].find(i);\n\
    \                if(a==u_[j].end()) continue;\n                const auto c=a->second*step.inverse;\n\
    \                step.factors[j-i-1]=c;\n                u_[j].erase(a);\n   \
    \             for(auto t=std::next(pivot);t!=u_[i].end();++t) {\n            \
    \        const auto b=u_[j].lower_bound(t->first);\n                    const\
    \ bool exists=b!=u_[j].end() && b->first==t->first;\n                    const\
    \ auto v=(exists?b->second:zero)-c*t->second;\n                    if(exists)\
    \ {\n                        if(v==zero) u_[j].erase(b);\n                   \
    \     else b->second=v;\n                    } else if(!(v==zero)) u_[j].emplace_hint(b,t->first,v);\n\
    \                }\n            }\n        }\n    }\n\n    const F& determinant()\
    \ const { return det_; }\n\n    std::optional<std::vector<F>> solve(std::span<const\
    \ F> rhs) const {\n        const auto n=u_.size();\n        if(rhs.size()!=n)\
    \ throw std::invalid_argument(\"incorrect band RHS length\");\n        if(det_==F{0})\
    \ return std::nullopt;\n        std::vector<F> b(rhs.begin(),rhs.end());\n   \
    \     for(std::size_t i=0;i<n;++i) {\n            const auto& step=steps_[i];\n\
    \            std::swap(b[i],b[step.pivot]);\n            for(std::size_t j=0;j<step.factors.size();++j)\n\
    \                b[i+j+1]=b[i+j+1]-step.factors[j]*b[i];\n        }\n        for(auto\
    \ i=n;i-- >0;) {\n            for(auto t=std::next(u_[i].begin());t!=u_[i].end();++t)\n\
    \                b[i]=b[i]-t->second*b[t->first];\n            b[i]=b[i]*steps_[i].inverse;\n\
    \        }\n        return b;\n    }\n};\n}  // namespace eez::daily\n#line 2\
    \ \"daily/linear-algebra/FieldLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#line 6 \"daily/linear-algebra/DenseMatrix.hpp\"\n#include\
    \ <cstdint>\n#include <functional>\n#line 10 \"daily/linear-algebra/DenseMatrix.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nclass DenseMatrix {\n    std::size_t\
    \ rows_, cols_;\n    std::vector<T> data_;\n\npublic:\n    DenseMatrix(std::size_t\
    \ n, std::size_t m, const T& fill = T{}) : rows_(n), cols_(m) {\n        if (m\
    \ && n > data_.max_size() / m) throw std::length_error(\"matrix too large\");\n\
    \        data_.assign(n * m, fill);\n    }\n    std::size_t rows() const { return\
    \ rows_; }\n    std::size_t cols() const { return cols_; }\n    typename std::vector<T>::reference\
    \ operator()(std::size_t i, std::size_t j) {\n        assert(i < rows_ && j <\
    \ cols_);\n        return data_[i * cols_ + j];\n    }\n    typename std::vector<T>::const_reference\
    \ operator()(std::size_t i, std::size_t j) const {\n        assert(i < rows_ &&\
    \ j < cols_);\n        return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class\
    \ T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T>\
    \ matrix_product(const DenseMatrix<T>& a, const DenseMatrix<T>& b,\n         \
    \                     T zero = T{}, Add add = {}, Mul mul = {}) {\n    if (a.cols()\
    \ != b.rows()) throw std::invalid_argument(\"matrix product dimensions\");\n \
    \   DenseMatrix<T> c(a.rows(), b.cols(), zero);\n    for (std::size_t i = 0; i\
    \ < a.rows(); ++i)\n        for (std::size_t k = 0; k < a.cols(); ++k)\n     \
    \       for (std::size_t j = 0; j < b.cols(); ++j)\n                c(i, j) =\
    \ add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n}\n\ntemplate<class T,\
    \ class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_power(DenseMatrix<T>\
    \ a, std::uint64_t k, T zero = T{},\n                            T one = T{1},\
    \ Add add = {}, Mul mul = {}) {\n    if (a.rows() != a.cols()) throw std::invalid_argument(\"\
    matrix power needs square matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(),\
    \ zero);\n    for (std::size_t i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for\
    \ (; k; k >>= 1) {\n        if (k & 1) r = matrix_product(r, a, zero, add, mul);\n\
    \        if (k > 1) a = matrix_product(a, a, zero, add, mul);\n    }\n    return\
    \ r;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n#include <limits>\n#line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n\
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
    \  // namespace eez::daily\n#line 2 \"daily/math/BernoulliNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html\n\
    #line 7 \"daily/math/BernoulliNumbers.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ bernoulli_detail {\ntemplate<class F>\nF divide(const F& x,const F& y) {\n \
    \   if constexpr(requires { x/y; }) return x/y;\n    else return x*y.inv();\n\
    }\n}  // namespace bernoulli_detail\n\n// Inv inverts the provided ordinary power\
    \ series through n coefficients.\ntemplate<class F,class Inv>\nstd::vector<F>\
    \ bernoulli_numbers(std::size_t n,Inv inv) {\n    if(!n) return {};\n    if(n==std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"Bernoulli coefficient count too large\");\n\
    \    F fact{1};\n    for(std::size_t i=2;i<=n;++i) fact=fact*static_cast<F>(i);\n\
    \    if(fact==F{0}) throw std::invalid_argument(\"need invertible n!\");\n   \
    \ std::vector<F> f(n,F{0});\n    F inverse=bernoulli_detail::divide(F{1},fact);\n\
    \    for(auto i=n;i>0;--i) {\n        f[i-1]=inverse;\n        inverse=inverse*static_cast<F>(i);\n\
    \    }\n    auto a=inv(f,n);\n    if(a.size()!=n) throw std::invalid_argument(\"\
    FPS inverse returned wrong length\");\n    fact=F{1};\n    for(std::size_t i=1;i<n;++i)\
    \ {\n        fact=fact*static_cast<F>(i);\n        a[i]=a[i]*fact;\n    }\n  \
    \  return a;\n}\n\n// Faulhaber query sum_{i=0}^{n-1} i^k; B is an ordinary Bernoulli\
    \ table.\ntemplate<class F>\nF bernoulli_power_sum(F n,std::size_t k,const std::vector<F>&\
    \ b) {\n    if(k>=b.size()) throw std::invalid_argument(\"Bernoulli table too\
    \ short\");\n    F choose{1}, acc{0};\n    for(std::size_t i=0;i<=k;++i) {\n \
    \       acc=acc*n+choose*b[i];\n        if(i<k) {\n            const auto den=static_cast<F>(i+1);\n\
    \            if(den==F{0}) throw std::invalid_argument(\"nonunit Faulhaber denominator\"\
    );\n            choose=bernoulli_detail::divide(choose*static_cast<F>(k+1-i),den);\n\
    \        }\n    }\n    const auto den=static_cast<F>(k+1);\n    if(den==F{0})\
    \ throw std::invalid_argument(\"nonunit Faulhaber denominator\");\n    return\
    \ bernoulli_detail::divide(acc*n,den);\n}\n}  // namespace eez::daily\n#line 2\
    \ \"daily/math/JosephusSurvivor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/JosephusSurvivor.hpp.html\n\
    #line 6 \"daily/math/JosephusSurvivor.hpp\"\n\nnamespace eez::daily {\n\n// Zero-based\
    \ survivor, first removal is at index (k-1) % n.\ninline std::uint64_t josephus_survivor(std::uint64_t\
    \ n, std::uint64_t k) {\n    using U=std::uint64_t;\n    if(!n || !k) throw std::invalid_argument(\"\
    Josephus size and step must be positive\");\n    if(k==1) return n-1;\n    std::vector<U>\
    \ levels;\n    while(n/k>=2) {\n        levels.push_back(n);\n        n-=n/k;\n\
    \    }\n    U r=0;\n    for(U m=2;m<=n;++m) {\n        const auto t=k%m;\n   \
    \     r=r>=m-t?r-(m-t):r+t;\n    }\n    for(auto it=levels.rbegin();it!=levels.rend();++it)\
    \ {\n        const auto m=*it, rem=m%k;\n        if(r<rem) r=m-(rem-r);\n    \
    \    else {\n            r-=rem;\n            r+=r/(k-1);\n        }\n    }\n\
    \    return r;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/NecklaceBraceletCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html\n\
    #line 8 \"daily/math/NecklaceBraceletCount.hpp\"\n\nnamespace eez::daily {\ntemplate<class\
    \ C>\nstruct NecklaceBraceletCounts {\n    C rotation_orbits, dihedral_orbits;\n\
    };\n\n// Divide must divide the exact Burnside numerator by the supplied group\
    \ order.\n// For modular counts, use an invertible group order or retain a multiple\
    \ of it in the modulus.\ntemplate<class C,class Divide>\nNecklaceBraceletCounts<C>\
    \ necklace_bracelet_count(std::uint64_t n,C colors,Divide divide) {\n    using\
    \ U=std::uint64_t;\n    if(!n) return {C{1},C{1}};\n    if(n>std::numeric_limits<U>::max()/2)\
    \ throw std::length_error(\"dihedral order overflows\");\n    const auto power=[&colors](U\
    \ e){\n        C a=colors,r{1};\n        while(e) {\n            if(e&1) r=r*a;\n\
    \            e>>=1;\n            if(e) a=a*a;\n        }\n        return r;\n\
    \    };\n    std::vector<std::pair<U,U>> div{{1,1}}; // divisor and its totient\n\
    \    const auto add_prime=[&div](U p,U& rem) {\n        const auto base=div.size();\n\
    \        U q=1,phi=1;\n        do {\n            rem/=p;\n            phi*=q==1?p-1:p;\n\
    \            q*=p;\n            for(std::size_t i=0;i<base;++i)\n            \
    \    div.push_back({div[i].first*q,div[i].second*phi});\n        } while(rem%p==0);\n\
    \    };\n    auto rem=n;\n    if(rem%2==0) add_prime(2,rem);\n    for(U p=3;p<=rem/p;p+=2)\
    \ if(rem%p==0) add_prime(p,rem);\n    if(rem>1) add_prime(rem,rem);\n    C rot{0};\n\
    \    for(const auto& [d,phi]:div) rot=rot+static_cast<C>(phi)*power(n/d);\n  \
    \  C refl = n%2 ? static_cast<C>(n)*power(n/2+1)\n                  : static_cast<C>(n/2)*(power(n/2)+power(n/2+1));\n\
    \    return {divide(rot,n),divide(rot+refl,2*n)};\n}\n}  // namespace eez::daily\n\
    #line 11 \"tests/daily_banded_and_counting.cpp\"\n#include <numeric>\n#include\
    \ <random>\n#include <set>\n#line 15 \"tests/daily_banded_and_counting.cpp\"\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing F=ModInt<101>;\n\n\
    int main() {\n    std::mt19937 rng(79231);\n    for(int rep=0;rep<3600;++rep)\
    \ {\n        const std::size_t n=rng()%23, lo=rng()%14, hi=rng()%14;\n       \
    \ std::vector<std::vector<F>> rows(n);\n        DenseMatrix<F> dense(n,n);\n \
    \       for(std::size_t i=0;i<n;++i) {\n            for(auto j=i-std::min(i,lo);j<i+1+std::min(n-i-1,hi);++j)\
    \ {\n                const auto val=F(rng()%5);\n                rows[i].push_back(val);\n\
    \                dense(i,j)=val;\n            }\n        }\n        BandedLinearSystem<F>\
    \ a(rows,lo,hi);\n        assert(a.determinant()==field_rref(dense).determinant.value());\n\
    \        for(int q=0;q<3;++q) {\n            std::vector<F> b(n);\n          \
    \  for(auto& x:b) x=F(rng());\n            const auto sol=a.solve(b);\n      \
    \      assert(sol.has_value()==(a.determinant()!=F(0)));\n            if(sol)\
    \ for(std::size_t i=0;i<n;++i) {\n                F x=0;\n                for(std::size_t\
    \ j=0;j<n;++j) x+=dense(i,j)*(*sol)[j];\n                assert(x==b[i]);\n  \
    \          }\n        }\n    }\n    {\n        const std::size_t n=100000;\n \
    \       std::vector<std::vector<F>> rows(n,{0,0,1,0,0});\n        rows[0]={1,0,0};\
    \ rows[1]={0,1,0,0};\n        rows[n-2]={0,0,1,0}; rows[n-1]={0,0,1};\n      \
    \  const BandedLinearSystem<F> a(rows,2,2);\n        const std::vector<F> b(n,F(17));\n\
    \        assert(a.determinant()==F(1) && *a.solve(b)==b);\n    }\n\n    for(U\
    \ n=1;n<=65;++n)\n        for(U k=1;k<=120;++k) {\n            std::vector<U>\
    \ alive(n);\n            std::iota(alive.begin(),alive.end(),U{0});\n        \
    \    std::size_t p=0;\n            while(alive.size()>1) {\n                p=(p+(k-1)%alive.size())%alive.size();\n\
    \                alive.erase(alive.begin()+p);\n            }\n            assert(josephus_survivor(n,k)==alive[0]);\n\
    \        }\n    for(int rep=0;rep<500;++rep) {\n        U n=1+rng()%5000, k=std::numeric_limits<U>::max()-rng();\n\
    \        U t=0;\n        for(U m=2;m<=n;++m) t=(t+k%m)%m;\n        assert(josephus_survivor(n,k)==t);\n\
    \    }\n    assert(josephus_survivor(std::numeric_limits<U>::max(),2)==std::numeric_limits<U>::max()-1);\n\
    \n    const auto b=bernoulli_numbers<F>(100,[](const auto& p,std::size_t n){\n\
    \        std::vector<F> q(n,F(0));\n        q[0]=F(1);\n        for(std::size_t\
    \ i=1;i<n;++i)\n            for(std::size_t j=1;j<=i;++j) q[i]-=p[j]*q[i-j];\n\
    \        return q;\n    });\n    for(std::size_t n=0;n<100;++n) {\n        std::vector<F>\
    \ row(n+2,F(0));\n        row[0]=F(1);\n        for(std::size_t i=1;i<=n+1;++i)\n\
    \            for(auto j=i;j>0;--j) row[j]+=row[j-1];\n        F sum=0;\n     \
    \   for(std::size_t k=0;k<=n;++k) sum+=row[k]*b[k];\n        assert(sum==F(n==0));\n\
    \    }\n    for(U k=0;k<100;++k)\n        for(U n=0;n<220;n+=7) {\n          \
    \  F total=0;\n            for(U i=0;i<n;++i) {\n                F a=1;\n    \
    \            for(U j=0;j<k;++j) a*=F(i);\n                total+=a;\n        \
    \    }\n            assert(bernoulli_power_sum(F(n),k,b)==total);\n        }\n\
    \n    auto divide=[](U x,U d) { assert(x%d==0); return x/d; };\n    assert(necklace_bracelet_count(0,U(0),divide).rotation_orbits==1);\n\
    \    for(U colors=1;colors<=4;++colors) {\n        U all=1;\n        for(U n=1;n<=8;++n)\
    \ {\n            all*=colors;\n            std::set<std::vector<U>> rot,refl;\n\
    \            for(U id=0;id<all;++id) {\n                std::vector<U> s(n);\n\
    \                U t=id;\n                for(auto& x:s) { x=t%colors; t/=colors;\
    \ }\n                auto a=s,best=s;\n                for(U r=0;r<n;++r) {\n\
    \                    std::rotate(a.begin(),a.begin()+1,a.end());\n           \
    \         best=std::min(best,a);\n                }\n                rot.insert(best);\n\
    \                std::reverse(a.begin(),a.end());\n                for(U r=0;r<n;++r)\
    \ {\n                    std::rotate(a.begin(),a.begin()+1,a.end());\n       \
    \             best=std::min(best,a);\n                }\n                refl.insert(best);\n\
    \            }\n            const auto got=necklace_bracelet_count(n,colors,divide);\n\
    \            assert(got.rotation_orbits==rot.size() && got.dihedral_orbits==refl.size());\n\
    \        }\n    }\n    const auto known=necklace_bracelet_count(60,U(1),divide);\n\
    \    assert(known.rotation_orbits==1 && known.dihedral_orbits==1);\n}\n"
  code: "#include \"../daily/linear-algebra/BandedLinearSystem.hpp\"\n#include \"\
    ../daily/linear-algebra/FieldLinearSystem.hpp\"\n#include \"../daily/math/BernoulliNumbers.hpp\"\
    \n#include \"../daily/math/JosephusSurvivor.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include \"../daily/math/NecklaceBraceletCount.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <set>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing F=ModInt<101>;\n\nint main() {\n    std::mt19937\
    \ rng(79231);\n    for(int rep=0;rep<3600;++rep) {\n        const std::size_t\
    \ n=rng()%23, lo=rng()%14, hi=rng()%14;\n        std::vector<std::vector<F>> rows(n);\n\
    \        DenseMatrix<F> dense(n,n);\n        for(std::size_t i=0;i<n;++i) {\n\
    \            for(auto j=i-std::min(i,lo);j<i+1+std::min(n-i-1,hi);++j) {\n   \
    \             const auto val=F(rng()%5);\n                rows[i].push_back(val);\n\
    \                dense(i,j)=val;\n            }\n        }\n        BandedLinearSystem<F>\
    \ a(rows,lo,hi);\n        assert(a.determinant()==field_rref(dense).determinant.value());\n\
    \        for(int q=0;q<3;++q) {\n            std::vector<F> b(n);\n          \
    \  for(auto& x:b) x=F(rng());\n            const auto sol=a.solve(b);\n      \
    \      assert(sol.has_value()==(a.determinant()!=F(0)));\n            if(sol)\
    \ for(std::size_t i=0;i<n;++i) {\n                F x=0;\n                for(std::size_t\
    \ j=0;j<n;++j) x+=dense(i,j)*(*sol)[j];\n                assert(x==b[i]);\n  \
    \          }\n        }\n    }\n    {\n        const std::size_t n=100000;\n \
    \       std::vector<std::vector<F>> rows(n,{0,0,1,0,0});\n        rows[0]={1,0,0};\
    \ rows[1]={0,1,0,0};\n        rows[n-2]={0,0,1,0}; rows[n-1]={0,0,1};\n      \
    \  const BandedLinearSystem<F> a(rows,2,2);\n        const std::vector<F> b(n,F(17));\n\
    \        assert(a.determinant()==F(1) && *a.solve(b)==b);\n    }\n\n    for(U\
    \ n=1;n<=65;++n)\n        for(U k=1;k<=120;++k) {\n            std::vector<U>\
    \ alive(n);\n            std::iota(alive.begin(),alive.end(),U{0});\n        \
    \    std::size_t p=0;\n            while(alive.size()>1) {\n                p=(p+(k-1)%alive.size())%alive.size();\n\
    \                alive.erase(alive.begin()+p);\n            }\n            assert(josephus_survivor(n,k)==alive[0]);\n\
    \        }\n    for(int rep=0;rep<500;++rep) {\n        U n=1+rng()%5000, k=std::numeric_limits<U>::max()-rng();\n\
    \        U t=0;\n        for(U m=2;m<=n;++m) t=(t+k%m)%m;\n        assert(josephus_survivor(n,k)==t);\n\
    \    }\n    assert(josephus_survivor(std::numeric_limits<U>::max(),2)==std::numeric_limits<U>::max()-1);\n\
    \n    const auto b=bernoulli_numbers<F>(100,[](const auto& p,std::size_t n){\n\
    \        std::vector<F> q(n,F(0));\n        q[0]=F(1);\n        for(std::size_t\
    \ i=1;i<n;++i)\n            for(std::size_t j=1;j<=i;++j) q[i]-=p[j]*q[i-j];\n\
    \        return q;\n    });\n    for(std::size_t n=0;n<100;++n) {\n        std::vector<F>\
    \ row(n+2,F(0));\n        row[0]=F(1);\n        for(std::size_t i=1;i<=n+1;++i)\n\
    \            for(auto j=i;j>0;--j) row[j]+=row[j-1];\n        F sum=0;\n     \
    \   for(std::size_t k=0;k<=n;++k) sum+=row[k]*b[k];\n        assert(sum==F(n==0));\n\
    \    }\n    for(U k=0;k<100;++k)\n        for(U n=0;n<220;n+=7) {\n          \
    \  F total=0;\n            for(U i=0;i<n;++i) {\n                F a=1;\n    \
    \            for(U j=0;j<k;++j) a*=F(i);\n                total+=a;\n        \
    \    }\n            assert(bernoulli_power_sum(F(n),k,b)==total);\n        }\n\
    \n    auto divide=[](U x,U d) { assert(x%d==0); return x/d; };\n    assert(necklace_bracelet_count(0,U(0),divide).rotation_orbits==1);\n\
    \    for(U colors=1;colors<=4;++colors) {\n        U all=1;\n        for(U n=1;n<=8;++n)\
    \ {\n            all*=colors;\n            std::set<std::vector<U>> rot,refl;\n\
    \            for(U id=0;id<all;++id) {\n                std::vector<U> s(n);\n\
    \                U t=id;\n                for(auto& x:s) { x=t%colors; t/=colors;\
    \ }\n                auto a=s,best=s;\n                for(U r=0;r<n;++r) {\n\
    \                    std::rotate(a.begin(),a.begin()+1,a.end());\n           \
    \         best=std::min(best,a);\n                }\n                rot.insert(best);\n\
    \                std::reverse(a.begin(),a.end());\n                for(U r=0;r<n;++r)\
    \ {\n                    std::rotate(a.begin(),a.begin()+1,a.end());\n       \
    \             best=std::min(best,a);\n                }\n                refl.insert(best);\n\
    \            }\n            const auto got=necklace_bracelet_count(n,colors,divide);\n\
    \            assert(got.rotation_orbits==rot.size() && got.dihedral_orbits==refl.size());\n\
    \        }\n    }\n    const auto known=necklace_bracelet_count(60,U(1),divide);\n\
    \    assert(known.rotation_orbits==1 && known.dihedral_orbits==1);\n}\n"
  dependsOn:
  - daily/linear-algebra/BandedLinearSystem.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/math/BernoulliNumbers.hpp
  - daily/math/JosephusSurvivor.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/NecklaceBraceletCount.hpp
  isVerificationFile: false
  path: tests/daily_banded_and_counting.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_banded_and_counting.cpp
layout: document
redirect_from:
- /library/tests/daily_banded_and_counting.cpp
- /library/tests/daily_banded_and_counting.cpp.html
title: tests/daily_banded_and_counting.cpp
---
