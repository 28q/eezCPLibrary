---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ResidueProduct.hpp
    title: "\u7D20\u6570\u51AA\u3092\u6CD5\u3068\u3059\u308B\u4E57\u6CD5\u7573\u307F\
      \u8FBC\u307F\u30FB\u8EE2\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/residue_product.cpp\"\n\
    #include <cassert>\n#include <random>\nstruct Z8{\n int v;\n explicit Z8(int a=0):v(a&7){}\n\
    \ Z8 operator+(Z8 b)const{return Z8(v+b.v);}\n Z8 operator*(Z8 b)const{return\
    \ Z8(v*b.v);}\n bool operator==(const Z8&)const=default;\n};\nstruct MinPlus{\n\
    \ int v;\n explicit MinPlus(int a=0):v(a? a:1000000){}\n MinPlus operator+(MinPlus\
    \ b)const{return MinPlus(std::min(v,b.v));}\n MinPlus operator*(MinPlus b)const{return\
    \ MinPlus(v==1000000||b.v==1000000?0:v+b.v);}\n bool operator==(const MinPlus&)const=default;\n\
    };\ntemplate<class F>void run(int rounds){\n std::mt19937 rng(58131);\n auto conv=[](const\
    \ std::vector<F>& a,const std::vector<F>& b){\n  std::vector<F> c(a.size()+b.size()-1,F(0));\n\
    \  for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \  return c;\n };\n for(auto [p,k]:std::vector<std::pair<int,int>>{{2,0},{17,0},{2,1},{2,2},{2,3},{2,4},{2,7},{3,2},{3,4},{5,3},{7,2},{11,2},{17,2}}){\n\
    \  eez::fast::ResidueProduct plan(p,k);int n=plan.size();\n  for(int z=0;z<rounds;++z){\n\
    \   std::vector<F> a(n),b(n),w(n),ans(n),dual(n);\n   for(int i=0;i<n;++i){a[i]=F(int(rng()%9));b[i]=F(int(rng()%9));w[i]=F(int(rng()%9));}\n\
    \   for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n    int h=int(1LL*i*j%n);\n   \
    \ ans[h]=ans[h]+a[i]*b[j];dual[j]=dual[j]+a[i]*w[h];\n   }\n   assert(plan.multiply(a,b,conv)==ans&&plan.transpose(a,w,conv)==dual);\n\
    \  }\n }\n}\nint main(){\n run<Z8>(100);run<MinPlus>(70);\n int bad=0;\n try{(void)eez::fast::ResidueProduct(9,3);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::ResidueProduct(2,-1);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::ResidueProduct(2,30);}catch(const\
    \ std::length_error&){++bad;}\n eez::fast::ResidueProduct a(3,3);\n auto wrong=[](const\
    \ auto&,const auto&){return std::vector<Z8>{};};\n try{(void)a.multiply(std::vector<Z8>(27),std::vector<Z8>(27),wrong);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n try{(void)a.transpose(std::vector<Z8>(1),std::vector<Z8>(27),wrong);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==5);\n}\n"
  code: "#include \"../fast/convolution/ResidueProduct.hpp\"\n#include <cassert>\n\
    #include <random>\nstruct Z8{\n int v;\n explicit Z8(int a=0):v(a&7){}\n Z8 operator+(Z8\
    \ b)const{return Z8(v+b.v);}\n Z8 operator*(Z8 b)const{return Z8(v*b.v);}\n bool\
    \ operator==(const Z8&)const=default;\n};\nstruct MinPlus{\n int v;\n explicit\
    \ MinPlus(int a=0):v(a? a:1000000){}\n MinPlus operator+(MinPlus b)const{return\
    \ MinPlus(std::min(v,b.v));}\n MinPlus operator*(MinPlus b)const{return MinPlus(v==1000000||b.v==1000000?0:v+b.v);}\n\
    \ bool operator==(const MinPlus&)const=default;\n};\ntemplate<class F>void run(int\
    \ rounds){\n std::mt19937 rng(58131);\n auto conv=[](const std::vector<F>& a,const\
    \ std::vector<F>& b){\n  std::vector<F> c(a.size()+b.size()-1,F(0));\n  for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \  return c;\n };\n for(auto [p,k]:std::vector<std::pair<int,int>>{{2,0},{17,0},{2,1},{2,2},{2,3},{2,4},{2,7},{3,2},{3,4},{5,3},{7,2},{11,2},{17,2}}){\n\
    \  eez::fast::ResidueProduct plan(p,k);int n=plan.size();\n  for(int z=0;z<rounds;++z){\n\
    \   std::vector<F> a(n),b(n),w(n),ans(n),dual(n);\n   for(int i=0;i<n;++i){a[i]=F(int(rng()%9));b[i]=F(int(rng()%9));w[i]=F(int(rng()%9));}\n\
    \   for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n    int h=int(1LL*i*j%n);\n   \
    \ ans[h]=ans[h]+a[i]*b[j];dual[j]=dual[j]+a[i]*w[h];\n   }\n   assert(plan.multiply(a,b,conv)==ans&&plan.transpose(a,w,conv)==dual);\n\
    \  }\n }\n}\nint main(){\n run<Z8>(100);run<MinPlus>(70);\n int bad=0;\n try{(void)eez::fast::ResidueProduct(9,3);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::ResidueProduct(2,-1);}catch(const\
    \ std::invalid_argument&){++bad;}\n try{(void)eez::fast::ResidueProduct(2,30);}catch(const\
    \ std::length_error&){++bad;}\n eez::fast::ResidueProduct a(3,3);\n auto wrong=[](const\
    \ auto&,const auto&){return std::vector<Z8>{};};\n try{(void)a.multiply(std::vector<Z8>(27),std::vector<Z8>(27),wrong);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n try{(void)a.transpose(std::vector<Z8>(1),std::vector<Z8>(27),wrong);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==5);\n}\n"
  dependsOn:
  - fast/convolution/ResidueProduct.hpp
  isVerificationFile: false
  path: tests/residue_product.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/residue_product.cpp
layout: document
redirect_from:
- /library/tests/residue_product.cpp
- /library/tests/residue_product.cpp.html
title: tests/residue_product.cpp
---
