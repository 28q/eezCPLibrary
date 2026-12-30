---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
  bundledCode: "#line 2 \"daily/algorithm/RandomRoadEndpointLoadAveraging.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 7 \"daily/linear-algebra/DenseMatrix.hpp\"\
    \n#include <functional>\n#line 10 \"daily/linear-algebra/DenseMatrix.hpp\"\n\n\
    namespace eez::daily {\n\ntemplate<class T>\nclass DenseMatrix {\n    std::size_t\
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
    \ r;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 6 \"daily/algorithm/RandomRoadEndpointLoadAveraging.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct RandomRoadEndpointLoadAveraging\
    \ {\n    template<std::uint32_t P=1000000007>static std::vector<std::uint32_t>\
    \ solve(std::span<const std::int64_t> a,std::span<const std::pair<int,int>> e,std::uint64_t\
    \ k){\n        using namespace transport_detail;int n=size(a.size());using M=ModInt<P>;for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n);\n\
    \        std::vector<std::uint32_t> ans;if(!k){for(auto x:a)ans.push_back(M(x).value());return\
    \ ans;}\n        check(!e.empty());M inv=(M(2)*M(e.size())).inv();DenseMatrix<M>\
    \ step(n,n),x(n,1);\n        for(int i=0;i<n;++i){step(i,i)=1;x(i,0)=M(a[i]);}\n\
    \        for(auto[u,v]:e){step(u,u)-=inv;step(v,v)-=inv;step(u,v)+=inv;step(v,u)+=inv;}\n\
    \        while(k){if(k&1)x=matrix_product(step,x);k>>=1;if(k)step=matrix_product(step,step);}\n\
    \        for(int i=0;i<n;++i)ans.push_back(x(i,0).value());\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../linear-algebra/DenseMatrix.hpp\"\
    \n#include \"../math/ModInt.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RandomRoadEndpointLoadAveraging {\n    template<std::uint32_t P=1000000007>static\
    \ std::vector<std::uint32_t> solve(std::span<const std::int64_t> a,std::span<const\
    \ std::pair<int,int>> e,std::uint64_t k){\n        using namespace transport_detail;int\
    \ n=size(a.size());using M=ModInt<P>;for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n);\n\
    \        std::vector<std::uint32_t> ans;if(!k){for(auto x:a)ans.push_back(M(x).value());return\
    \ ans;}\n        check(!e.empty());M inv=(M(2)*M(e.size())).inv();DenseMatrix<M>\
    \ step(n,n),x(n,1);\n        for(int i=0;i<n;++i){step(i,i)=1;x(i,0)=M(a[i]);}\n\
    \        for(auto[u,v]:e){step(u,u)-=inv;step(v,v)-=inv;step(u,v)+=inv;step(v,u)+=inv;}\n\
    \        while(k){if(k&1)x=matrix_product(step,x);k>>=1;if(k)step=matrix_product(step,step);}\n\
    \        for(int i=0;i<n;++i)ans.push_back(x(i,0).value());\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
layout: document
title: "\u4E00\u69D8\u306B\u8FBA\u3092\u9078\u3093\u3067\u7AEF\u70B9\u3092\u5E73\u5747\
  \u5316\u3059\u308B\u53CD\u5FA9\u5F8C\u306E\u671F\u5F85\u5024\u5217"
---

## 問題

毎回一様独立に道路を選び、両端の積荷量を二駅の平均値に更新する。K 回後の各駅の期待値を法の下で求める。

## API

`RandomRoadEndpointLoadAveraging::solve<P>(loads, edges, k)`。省略時 $P=10^9+7$。初期量は符号付き64 bit。`k>0` は道路を一本以上必要とし、$2M$ が法 $P$ で可逆でない場合は例外。平行道路はそれぞれ一票。

## 計算量

時間 $O(M+N^2+N^3\log(K+1))$、空間 $O(N^2)$。$K=0$ で初期値を返す。

## なぜ正しいか

一本の辺 $(u,v)$ が選ばれると $u$ の値の増分は $(a_v-a_u)/2$。全辺にわたり平均すれば、期待量の更新は固定行列による線形写像になる。線形性と各手の独立性より、その $K$ 乗を初期ベクトルに掛けてよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RandomRoadEndpointLoadAveraging.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> a{2,8};const std::vector<std::pair<int,int>> e{{0,1}};
    assert((RandomRoadEndpointLoadAveraging::solve(a,e,3)==std::vector<std::uint32_t>{5,5}));
}
~~~
{% endraw %}
