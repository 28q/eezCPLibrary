---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/residue_product.cpp
    title: tests/residue_product.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-mul-modp-convolution.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-mul-modp-convolution.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/ResidueProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/ResidueProduct.hpp
  bundledCode: "#line 2 \"fast/convolution/ResidueProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/ResidueProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Convolution on the multiplicative monoid of Z / p^k Z (including zero).\n\
    // Coefficients need a commutative semiring, F(0), and an ordinary linear\n//\
    \ convolution callback. No division or subtraction is used here.\nclass ResidueProduct\
    \ {\n    using I = std::int64_t;\n    template<class F> using Row = std::vector<F>;\n\
    \    template<class F> using Level = std::vector<Row<F>>;\n    template<class\
    \ F> using Triangle = std::vector<std::vector<Level<F>>>;\n\n    int p_, k_, n_\
    \ = 1;\n    // Coordinates at valuation t: (sign, exponent in a cyclic subgroup).\n\
    \    std::vector<Level<int>> ids_;\n\n    static int power(I x, int e, int m)\
    \ {\n        I a = 1;\n        for (; e; e /= 2, x = x*x%m) if (e&1) a = a*x%m;\n\
    \        return int(a);\n    }\n    int generator() const {\n        if (p_ ==\
    \ 2) return 5;\n        int t = p_-1;\n        std::vector<int> primes;\n    \
    \    for (int d = 2; I(d)*d <= t; ++d) if (!(t%d)) {\n            primes.push_back(d);\n\
    \            do t /= d; while (!(t%d));\n        }\n        if (t > 1) primes.push_back(t);\n\
    \        for (int g = 2; ; ++g) {\n            bool ok = true;\n            for\
    \ (int d : primes) if (power(g,(p_-1)/d,p_) == 1) {\n                ok = false;\n\
    \                break;\n            }\n            if (ok) return k_ > 1 && power(g,p_-1,p_*p_)\
    \ == 1 ? g+p_ : g;\n        }\n    }\n\n    template<class F>\n    Level<F> collect(const\
    \ Row<F>& a, int t) const {\n        Level<F> y;\n        for (const auto& group\
    \ : ids_[t]) {\n            auto& b = y.emplace_back();\n            b.reserve(group.size());\n\
    \            for (int i : group) b.push_back(a[i]);\n        }\n        return\
    \ y;\n    }\n    template<class F>\n    Level<F> zeros(int t) const {\n      \
    \  return Level<F>(ids_[t].size(),Row<F>(ids_[t][0].size(),F(0)));\n    }\n\n\
    \    // Projection onto the next smaller unit group. The transpose copies\n  \
    \  // a coefficient to all its lifts, with no division by the fiber size.\n  \
    \  template<class F>\n    static void transfer(Level<F>& large, Level<F>& small,\
    \ bool adjoint) {\n        for (std::size_t s = 0; s < large.size(); ++s) {\n\
    \            auto& a = large[s];\n            auto& b = small[s % small.size()];\n\
    \            std::size_t j = 0;\n            for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n                if (adjoint) a[i] = a[i] + b[j];\n                else\
    \ b[j] = b[j] + a[i];\n                if (++j == b.size()) j = 0;\n         \
    \   }\n        }\n    }\n\n    template<class F>\n    Triangle<F> project(const\
    \ Row<F>& a, bool empty) const {\n        Triangle<F> z(k_);\n        for (int\
    \ t = 0; t < k_; ++t) {\n            z[t].reserve(t+1);\n            for (int\
    \ i = 0; i < t; ++i) {\n                z[t].push_back(zeros<F>(t));\n       \
    \         if (!empty) transfer(z[t-1][i],z[t][i],false);\n            }\n    \
    \        z[t].push_back(empty ? zeros<F>(t) : collect(a,t));\n        }\n    \
    \    return z;\n    }\n\n    template<class F>\n    std::vector<F> suffix(const\
    \ Triangle<F>& layers, const Row<F>& input) const {\n        std::vector<F> sum(k_+1,F(0));\n\
    \        sum[k_] = input[0];\n        for (int i = k_-1; i >= 0; --i) {\n    \
    \        sum[i] = sum[i+1];\n            for (const auto& row : layers[i][i])\n\
    \                for (const auto& v : row) sum[i] = sum[i]+v;\n        }\n   \
    \     return sum;\n    }\n\n    template<class F, class Conv>\n    static void\
    \ accumulate(const Level<F>& a, const Level<F>& b, Level<F>& c, Conv& conv) {\n\
    \        const std::size_t d = c[0].size();\n        for (std::size_t i = 0; i\
    \ < c.size(); ++i)\n            for (std::size_t j = 0; j < c.size(); ++j) {\n\
    \                auto v = conv(a[i],b[j]);\n                if (v.size() != 2*d-1)\
    \ throw std::invalid_argument(\"linear convolution length\");\n              \
    \  auto& row = c[i^j];\n                for (std::size_t e = 0; e < d; ++e) row[e]\
    \ = row[e]+v[e];\n                for (std::size_t e = d; e < v.size(); ++e) row[e-d]\
    \ = row[e-d]+v[e];\n            }\n    }\n\n    template<class F, class Conv>\n\
    \    Row<F> run(const Row<F>& a, const Row<F>& b, Conv& conv, bool adjoint) const\
    \ {\n        if (a.size() != std::size_t(n_) || b.size() != a.size())\n      \
    \      throw std::invalid_argument(\"residue array size\");\n        auto x =\
    \ project(a,false), y = project(b,adjoint);\n        auto sums = suffix(x,a);\n\
    \        Row<F> out(n_,F(0));\n        out[0] = sums[0]*b[0];\n        for (int\
    \ t = k_-1; t >= 0; --t) {\n            Level<F> c = adjoint ? collect(b,t) :\
    \ zeros<F>(t);\n            for (int i = 0; i <= t; ++i) {\n                int\
    \ j = t-i;\n                if (!adjoint) accumulate(x[t][i],y[t][j],c,conv);\n\
    \                else {\n                    // Inversion fixes the sign and negates\
    \ the exponent.\n                    for (auto& row : x[t][i]) std::reverse(row.begin()+1,row.end());\n\
    \                    accumulate(x[t][i],c,y[t][j],conv);\n                   \
    \ if (j < t) transfer(y[t-1][j],y[t][j],true);\n                }\n          \
    \  }\n            const auto& values = adjoint ? y[t][t] : c;\n            for\
    \ (std::size_t s = 0; s < values.size(); ++s)\n                for (std::size_t\
    \ e = 0; e < values[s].size(); ++e) {\n                    int id = ids_[t][s][e];\n\
    \                    out[id] = values[s][e];\n                    if (adjoint)\
    \ out[id] = out[id]+sums[k_-t]*b[0];\n                    else out[0] = out[0]+sums[k_-t]*b[id];\n\
    \                }\n        }\n        return out;\n    }\n\npublic:\n    ResidueProduct(int\
    \ prime, int exponent) : p_(prime), k_(exponent) {\n        if (p_ < 2 || k_ <\
    \ 0) throw std::invalid_argument(\"prime power\");\n        for (int d = 2; I(d)*d\
    \ <= p_; ++d)\n            if (!(p_%d)) throw std::invalid_argument(\"composite\
    \ base\");\n        for (int i = 0; i < k_; ++i) {\n            if (I(n_)*p_ >\
    \ INT_MAX/4) throw std::length_error(\"residue modulus\");\n            n_ *=\
    \ p_;\n        }\n        if (!k_) return;\n        int g = generator();\n   \
    \     for (int m = n_; m > 1; m /= p_) {\n            int signs = p_ == 2 && m\
    \ >= 4 ? 2 : 1;\n            int d = (m-m/p_)/signs, scale = n_/m;\n         \
    \   auto& layer = ids_.emplace_back(signs,Row<int>(d));\n            I x = 1;\n\
    \            for (int i = 0; i < d; ++i) {\n                layer[0][i] = int(x)*scale;\n\
    \                if (signs == 2) layer[1][i] = n_-layer[0][i];\n             \
    \   x = x*g%m;\n            }\n        }\n    }\n    int size() const { return\
    \ n_; }\n\n    // out[k] = sum_{ij = k mod n} a[i] b[j].\n    template<class F,\
    \ class Conv>\n    Row<F> multiply(const Row<F>& a, const Row<F>& b, Conv conv)\
    \ const {\n        return run(a,b,conv,false);\n    }\n    // out[j] = sum_i fixed[i]\
    \ weights[ij mod n].\n    template<class F, class Conv>\n    Row<F> transpose(const\
    \ Row<F>& fixed, const Row<F>& weights, Conv conv) const {\n        return run(fixed,weights,conv,true);\n\
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/ResidueProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/ResidueProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Convolution on the multiplicative monoid of Z / p^k Z (including zero).\n\
    // Coefficients need a commutative semiring, F(0), and an ordinary linear\n//\
    \ convolution callback. No division or subtraction is used here.\nclass ResidueProduct\
    \ {\n    using I = std::int64_t;\n    template<class F> using Row = std::vector<F>;\n\
    \    template<class F> using Level = std::vector<Row<F>>;\n    template<class\
    \ F> using Triangle = std::vector<std::vector<Level<F>>>;\n\n    int p_, k_, n_\
    \ = 1;\n    // Coordinates at valuation t: (sign, exponent in a cyclic subgroup).\n\
    \    std::vector<Level<int>> ids_;\n\n    static int power(I x, int e, int m)\
    \ {\n        I a = 1;\n        for (; e; e /= 2, x = x*x%m) if (e&1) a = a*x%m;\n\
    \        return int(a);\n    }\n    int generator() const {\n        if (p_ ==\
    \ 2) return 5;\n        int t = p_-1;\n        std::vector<int> primes;\n    \
    \    for (int d = 2; I(d)*d <= t; ++d) if (!(t%d)) {\n            primes.push_back(d);\n\
    \            do t /= d; while (!(t%d));\n        }\n        if (t > 1) primes.push_back(t);\n\
    \        for (int g = 2; ; ++g) {\n            bool ok = true;\n            for\
    \ (int d : primes) if (power(g,(p_-1)/d,p_) == 1) {\n                ok = false;\n\
    \                break;\n            }\n            if (ok) return k_ > 1 && power(g,p_-1,p_*p_)\
    \ == 1 ? g+p_ : g;\n        }\n    }\n\n    template<class F>\n    Level<F> collect(const\
    \ Row<F>& a, int t) const {\n        Level<F> y;\n        for (const auto& group\
    \ : ids_[t]) {\n            auto& b = y.emplace_back();\n            b.reserve(group.size());\n\
    \            for (int i : group) b.push_back(a[i]);\n        }\n        return\
    \ y;\n    }\n    template<class F>\n    Level<F> zeros(int t) const {\n      \
    \  return Level<F>(ids_[t].size(),Row<F>(ids_[t][0].size(),F(0)));\n    }\n\n\
    \    // Projection onto the next smaller unit group. The transpose copies\n  \
    \  // a coefficient to all its lifts, with no division by the fiber size.\n  \
    \  template<class F>\n    static void transfer(Level<F>& large, Level<F>& small,\
    \ bool adjoint) {\n        for (std::size_t s = 0; s < large.size(); ++s) {\n\
    \            auto& a = large[s];\n            auto& b = small[s % small.size()];\n\
    \            std::size_t j = 0;\n            for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n                if (adjoint) a[i] = a[i] + b[j];\n                else\
    \ b[j] = b[j] + a[i];\n                if (++j == b.size()) j = 0;\n         \
    \   }\n        }\n    }\n\n    template<class F>\n    Triangle<F> project(const\
    \ Row<F>& a, bool empty) const {\n        Triangle<F> z(k_);\n        for (int\
    \ t = 0; t < k_; ++t) {\n            z[t].reserve(t+1);\n            for (int\
    \ i = 0; i < t; ++i) {\n                z[t].push_back(zeros<F>(t));\n       \
    \         if (!empty) transfer(z[t-1][i],z[t][i],false);\n            }\n    \
    \        z[t].push_back(empty ? zeros<F>(t) : collect(a,t));\n        }\n    \
    \    return z;\n    }\n\n    template<class F>\n    std::vector<F> suffix(const\
    \ Triangle<F>& layers, const Row<F>& input) const {\n        std::vector<F> sum(k_+1,F(0));\n\
    \        sum[k_] = input[0];\n        for (int i = k_-1; i >= 0; --i) {\n    \
    \        sum[i] = sum[i+1];\n            for (const auto& row : layers[i][i])\n\
    \                for (const auto& v : row) sum[i] = sum[i]+v;\n        }\n   \
    \     return sum;\n    }\n\n    template<class F, class Conv>\n    static void\
    \ accumulate(const Level<F>& a, const Level<F>& b, Level<F>& c, Conv& conv) {\n\
    \        const std::size_t d = c[0].size();\n        for (std::size_t i = 0; i\
    \ < c.size(); ++i)\n            for (std::size_t j = 0; j < c.size(); ++j) {\n\
    \                auto v = conv(a[i],b[j]);\n                if (v.size() != 2*d-1)\
    \ throw std::invalid_argument(\"linear convolution length\");\n              \
    \  auto& row = c[i^j];\n                for (std::size_t e = 0; e < d; ++e) row[e]\
    \ = row[e]+v[e];\n                for (std::size_t e = d; e < v.size(); ++e) row[e-d]\
    \ = row[e-d]+v[e];\n            }\n    }\n\n    template<class F, class Conv>\n\
    \    Row<F> run(const Row<F>& a, const Row<F>& b, Conv& conv, bool adjoint) const\
    \ {\n        if (a.size() != std::size_t(n_) || b.size() != a.size())\n      \
    \      throw std::invalid_argument(\"residue array size\");\n        auto x =\
    \ project(a,false), y = project(b,adjoint);\n        auto sums = suffix(x,a);\n\
    \        Row<F> out(n_,F(0));\n        out[0] = sums[0]*b[0];\n        for (int\
    \ t = k_-1; t >= 0; --t) {\n            Level<F> c = adjoint ? collect(b,t) :\
    \ zeros<F>(t);\n            for (int i = 0; i <= t; ++i) {\n                int\
    \ j = t-i;\n                if (!adjoint) accumulate(x[t][i],y[t][j],c,conv);\n\
    \                else {\n                    // Inversion fixes the sign and negates\
    \ the exponent.\n                    for (auto& row : x[t][i]) std::reverse(row.begin()+1,row.end());\n\
    \                    accumulate(x[t][i],c,y[t][j],conv);\n                   \
    \ if (j < t) transfer(y[t-1][j],y[t][j],true);\n                }\n          \
    \  }\n            const auto& values = adjoint ? y[t][t] : c;\n            for\
    \ (std::size_t s = 0; s < values.size(); ++s)\n                for (std::size_t\
    \ e = 0; e < values[s].size(); ++e) {\n                    int id = ids_[t][s][e];\n\
    \                    out[id] = values[s][e];\n                    if (adjoint)\
    \ out[id] = out[id]+sums[k_-t]*b[0];\n                    else out[0] = out[0]+sums[k_-t]*b[id];\n\
    \                }\n        }\n        return out;\n    }\n\npublic:\n    ResidueProduct(int\
    \ prime, int exponent) : p_(prime), k_(exponent) {\n        if (p_ < 2 || k_ <\
    \ 0) throw std::invalid_argument(\"prime power\");\n        for (int d = 2; I(d)*d\
    \ <= p_; ++d)\n            if (!(p_%d)) throw std::invalid_argument(\"composite\
    \ base\");\n        for (int i = 0; i < k_; ++i) {\n            if (I(n_)*p_ >\
    \ INT_MAX/4) throw std::length_error(\"residue modulus\");\n            n_ *=\
    \ p_;\n        }\n        if (!k_) return;\n        int g = generator();\n   \
    \     for (int m = n_; m > 1; m /= p_) {\n            int signs = p_ == 2 && m\
    \ >= 4 ? 2 : 1;\n            int d = (m-m/p_)/signs, scale = n_/m;\n         \
    \   auto& layer = ids_.emplace_back(signs,Row<int>(d));\n            I x = 1;\n\
    \            for (int i = 0; i < d; ++i) {\n                layer[0][i] = int(x)*scale;\n\
    \                if (signs == 2) layer[1][i] = n_-layer[0][i];\n             \
    \   x = x*g%m;\n            }\n        }\n    }\n    int size() const { return\
    \ n_; }\n\n    // out[k] = sum_{ij = k mod n} a[i] b[j].\n    template<class F,\
    \ class Conv>\n    Row<F> multiply(const Row<F>& a, const Row<F>& b, Conv conv)\
    \ const {\n        return run(a,b,conv,false);\n    }\n    // out[j] = sum_i fixed[i]\
    \ weights[ij mod n].\n    template<class F, class Conv>\n    Row<F> transpose(const\
    \ Row<F>& fixed, const Row<F>& weights, Conv conv) const {\n        return run(fixed,weights,conv,true);\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/ResidueProduct.hpp
  requiredBy:
  - tests/residue_product.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-mul-modp-convolution.test.cpp
  - verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
documentation_of: fast/convolution/ResidueProduct.hpp
layout: document
title: "\u7D20\u6570\u51AA\u3092\u6CD5\u3068\u3059\u308B\u4E57\u6CD5\u7573\u307F\u8FBC\
  \u307F\u30FB\u8EE2\u7F6E"
---

$$N=p^k$$ の剰余を掛け合わせて分類する畳み込み。単元に限らず、0 や $$p$$ の倍数も含む。係数の法と添字の法は別であり、係数環に $$p$$ を逆元として持つ必要はない。

## API

`eez::fast::ResidueProduct(p,k)`。法の底 $$p$$ は素数（実行時に試し割り）、$$k\ge0$$。$$k=0$$ は剰余 0 だけの法 1。$$p^k>\texttt{INT_MAX/4}$$ は `std::length_error`。不正な底・指数は `std::invalid_argument`。

- `size()`: $$N$$。`multiply(a,b,conv)`: $$c_r=\sum_{ij\equiv r\bmod N}a_i b_j$$。入力配列は長さ $$N$$。
- `transpose(a,w,conv)`: 固定した $$a$$ に対し $$v_j=\sum_i a_iw_{ij\bmod N}$$。長さ $$N$$ の $$w$$ に対して $$\langle b,v\rangle=\langle\texttt{multiply}(a,b),w\rangle$$。
- 係数型 $$F$$ は $$F(0)$$、加法・乗法を持つ可換半環。引き算、逆元、除算は不要。$$\texttt{conv}(x,y)$$ は同じ型で、長さ $$d$$ の二配列の**線形**畳み込みを末尾のゼロを含めて厳密に $$2d-1$$ 項返す。入力長や返り値長が違えば `std::invalid_argument`。畳み込みの法・変換長・数値上限は呼び出し側の責任。

```cpp
#include "fast/convolution/ResidueProduct.hpp"
#include <cassert>
int main(){
    using V=std::vector<int>;
    auto conv=[](const V& a,const V& b){
        V r(a.size()+b.size()-1,0);
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)r[i+j]+=a[i]*b[j];
        return r;
    };
    eez::fast::ResidueProduct plan(2,2);
    V a{1,0,2,0},b{0,3,4,0};
    assert((plan.multiply(a,b,conv)==V{15,0,6,0}));
    assert((plan.transpose(a,V{0,0,1,0},conv)==V{0,2,0,2}));
}
```

## 仕組みと計算量

非零添字を $$p^t u$$（$$u$$ は $$p^{k-t}$$ における単元）に分ける。付値 $$i,j$$ の組は $$i+j<k$$ なら出力付値 $$t=i+j$$。両単元をその層の法へ射影してから掛ける。$$i+j\ge k$$ や入力添字 0 の寄与は、層の総和の接尾辞で出力 0 へ集約する。

奇素数では原始根の指数で単元を巡回群に添字化。$$p-1$$ を試し割りで因数分解し、各素因数 $$q$$ に対する $$g^{(p-1)/q}\ne1\bmod p$$ で候補を検査する。法 $$p^2$$ で $$g^{p-1}=1$$ となる場合、$$(g+p)^{p-1}$$ の一次項は $$p^2$$ の倍数でないので $$g+p$$ に替えられる。$$p^2$$ での位数から二項展開で各冪への持ち上げが従う。$$p=2$$ では法 2 の単元は一個、法 $$2^h$$（$$h\ge2$$）では $$(-1)^s5^e$$ と表す（$$h=2$$ の指数部分は自明）。指数の巡回畳み込みは線形畳み込みを折り返し、符号成分は XOR で合成する。

転置では指数を反転させた相関と、射影の逆向きの集計を用いる。射影の転置は重みを各持ち上げ元に**コピー**する操作であり、持ち上げ数で割らない。出力 0 に向かう寄与も接尾辞の総和から各入力へ戻す。

初期化は底の素数確認と $$p-1$$ の因数分解の試し割り、奇素数の場合は高々 $$p$$ 原始根候補（それぞれ高々 $$\omega(p-1)$$ 回の $$O(\log p)$$ 累乗）、および $$O(N)$$ の添字表作成。層 $$t$$ の単元数は $$O(N/p^t)$$、そこへ合流する組は $$t+1$$。$$\texttt{conv}$$ が長さ $$L$$ に対して $$O(L\log L)$$ なら、幾何級数より積・転置は $$O(N\log N)$$ 時間、$$O(N)$$ 空間と畳み込み側の作業領域。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行中央値。法 729×8 では積＋転置 4.99 ms 対全対を列挙する直接法 28.9 ms、法 625×8 は 2.82 ms 対 20.6 ms。法 9×1,000 は 1.43 ms 対直接 0.478 ms で、小さい法は直接法が有利。

密な法 $$3^{10}$$ の積／転置は 53.8／47.1 ms、法 $$5^7$$ は 43.4／37.3 ms、法 $$2^{16}$$ は 79.0／86.4 ms。密入力の 16 係数を直接比較し、全体の内積恒等式も照合。法 $$2^{16}$$ で片側に 4 個しか非零項がない入力×2 は積＋転置 0.214 秒に対し直接 3.40 ms で、疎な入力にも専用法が有利。

Library Checker の [Mul Mod P Convolution](https://judge.yosupo.jp/problem/mul_modp_convolution) 40 ケース、[Mul Mod 2^N Convolution](https://judge.yosupo.jp/problem/mul_mod2n_convolution) 47 ケースをローカル照合（計 87、積のみ）。独立検証は 2,200 以上の比較と他の素数冪を含み、転置・非単元・半環も検査する。
