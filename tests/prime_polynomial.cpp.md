---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/PrimePolynomial.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\
      \u30FB\u56E0\u6570\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/PrimePolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Runtime prime field. Monic inputs and factors, low coefficients first.\n\
    // Only discovery of equal-degree splits is randomized; verification is exact.\n\
    class PrimePolynomial {\npublic:\n    using Poly = std::vector<int>;\n    struct\
    \ Factor { Poly factor; int multiplicity; };\n\nprivate:\n    int p_;\n    using\
    \ I = std::int64_t;\n    static int deg(const Poly& f) { return int(f.size())\
    \ - 1; }\n    static void trim(Poly& f) {\n        while (!f.empty() && !f.back())\
    \ f.pop_back();\n    }\n    bool valid(const Poly& f) const {\n        return\
    \ !f.empty() && f.size() <= 4097 && f.back() == 1 &&\n               std::all_of(f.begin(),\
    \ f.end(), [&](int x){ return 0 <= x && x < p_; });\n    }\n    void check(const\
    \ Poly& f) const {\n        if (f.size() > 4097) throw std::length_error(\"polynomial\
    \ degree\");\n        if (!valid(f)) throw std::invalid_argument(\"expected a\
    \ monic prime-field polynomial\");\n    }\n    int sub(int x, int y) const { return\
    \ x < y ? x + (p_ - y) : x - y; }\n    int mul(int x, int y) const { return int(I(x)*y\
    \ % p_); }\n    Poly monic(Poly f) const {\n        if (f.empty() || f.back()\
    \ == 1) return f;\n        int x = f.back(), scale = 1;\n        for (int k =\
    \ p_-2; k; k /= 2, x = mul(x,x))\n            if (k & 1) scale = mul(scale,x);\n\
    \        for (int& c : f) c = mul(c,scale);\n        return f;\n    }\n    //\
    \ g is monic and nonzero. The quotient is requested only for exact divisions.\n\
    \    Poly divide(Poly a, const Poly& g, bool quotient = false) const {\n     \
    \   int d = deg(g);\n        if (deg(a) < d) return quotient ? Poly{} : std::move(a);\n\
    \        Poly q;\n        if (quotient) q.resize(a.size()-d);\n        for (int\
    \ i = deg(a)-d; i >= 0; --i) {\n            int x = a[i+d];\n            if (quotient)\
    \ q[i] = x;\n            if (x) for (int j = 0; j < d; ++j)\n                a[i+j]\
    \ = sub(a[i+j],mul(x,g[j]));\n        }\n        if (quotient) return q;\n   \
    \     a.resize(d);\n        trim(a);\n        return a;\n    }\n    Poly gcd(Poly\
    \ f, Poly g) const {\n        g = monic(std::move(g));\n        while (!g.empty())\
    \ {\n            Poly r = divide(std::move(f),g);\n            f = std::move(g);\n\
    \            g = monic(std::move(r));\n        }\n        return monic(std::move(f));\n\
    \    }\n    Poly product(const Poly& f, const Poly& g) const {\n        if (f.empty()\
    \ || g.empty()) return {};\n        Poly h(f.size()+g.size()-1);\n        for\
    \ (int i = 0; i <= deg(f); ++i) if (f[i])\n            for (int j = 0; j <= deg(g);\
    \ ++j)\n                h[i+j] = int((h[i+j]+I(f[i])*g[j])%p_);\n        return\
    \ h;\n    }\n    Poly power(Poly a, int k, const Poly& f) const {\n        Poly\
    \ b{1};\n        while (k) {\n            if (k & 1) b = divide(product(b,a),f);\n\
    \            k /= 2;\n            if (k) a = divide(product(a,a),f);\n       \
    \ }\n        return b;\n    }\n    Poly minus_term(Poly a, int j) const {\n  \
    \      if (deg(a) < j) a.resize(j+1);\n        a[j] = sub(a[j],1);\n        trim(a);\n\
    \        return a;\n    }\n\n    // Repeated Frobenius modulo a fixed f is linear\
    \ over F_p.  A table\n    // built before removing factors of f also works on\
    \ a later divisor\n    // after a final projection. Discard the table if the divisor\
    \ halves.\n    Poly frobenius(Poly x, const Poly& f, std::vector<Poly>& table)\
    \ const {\n        int n = deg(f);\n        if (n < 24 || p_ < 257) return power(std::move(x),p_,f);\n\
    \        if (table.empty() || int(table.size()) > 2*n) {\n            table.clear();\n\
    \            table.emplace_back(n,0);\n            table[0][0] = 1;\n        \
    \    Poly b = power({0,1},p_,f);\n            table.push_back(b);\n          \
    \  for (int j = 2; j < n; ++j)\n                table.push_back(divide(product(table.back(),b),f));\n\
    \            for (auto& col : table) col.resize(n);\n        }\n        int m\
    \ = int(table.size());\n        std::vector<std::uint64_t> sum(m);\n        for\
    \ (int i = 0; i <= deg(x); ++i) {\n            std::uint64_t coeff = x[i];\n \
    \           for (int j = 0; j < m; ++j) sum[j] += coeff*table[i][j];\n       \
    \     // (p-1) + 4(p-1)^2 < 2^64 for every allowed p.\n            if ((i&3) ==\
    \ 3) for (auto& a : sum) a %= p_;\n        }\n        Poly y(m);\n        for\
    \ (int j = 0; j < m; ++j) y[j] = int(sum[j]%p_);\n        trim(y);\n        if\
    \ (m == n) return y;\n        return divide(std::move(y),f);\n    }\n\n    //\
    \ The trace of a uniform residue is independent and uniform in F_p on\n    //\
    \ each degree-d component, even when p divides d.\n    bool split(const Poly&\
    \ f, int d, int mult, int attempts, std::mt19937_64& rng,\n               std::vector<Factor>&\
    \ out) const {\n        std::uniform_int_distribution<int> draw(0,p_-1);\n   \
    \     std::vector<Poly> stack{f};\n        while (!stack.empty()) {\n        \
    \    Poly a = std::move(stack.back());\n            stack.pop_back();\n      \
    \      int n = deg(a);\n            if (n == d) {\n                out.push_back({std::move(a),mult});\n\
    \                continue;\n            }\n            bool found = false;\n \
    \           for (int trial = 0; trial < attempts; ++trial) {\n               \
    \ Poly x(n), trace(n);\n                for (int& y : x) y = draw(rng);\n    \
    \            trim(x);\n                for (int j = 0; j < d; ++j) {\n       \
    \             if (j) x = power(std::move(x),p_,a);\n                    for (int\
    \ i = 0; i <= deg(x); ++i)\n                        trace[i] = int((I(trace[i])+x[i])%p_);\n\
    \                }\n                trim(trace);\n                if (p_ != 2)\
    \ trace = minus_term(power(std::move(trace),(p_-1)/2,a),0);\n                Poly\
    \ b = gcd(a,std::move(trace));\n                if (deg(b) == 0 || deg(b) == n)\
    \ continue;\n                stack.push_back(divide(std::move(a),b,true));\n \
    \               stack.push_back(std::move(b));\n                found = true;\n\
    \                break;\n            }\n            if (!found) return false;\n\
    \        }\n        return true;\n    }\n    bool distinct(Poly f, int mult, int\
    \ attempts, std::mt19937_64& rng,\n                  std::vector<Factor>& out)\
    \ const {\n        Poly x{0,1};\n        std::vector<Poly> table;\n        for\
    \ (int d = 1; 2*d <= deg(f); ++d) {\n            if (d < 4) x = power(std::move(x),p_,f);\n\
    \            else x = frobenius(std::move(x),f,table);\n            Poly g = gcd(f,minus_term(x,1));\n\
    \            if (deg(g) == 0) continue;\n            if (!split(g,d,mult,attempts,rng,out))\
    \ return false;\n            f = divide(std::move(f),g,true);\n            x =\
    \ divide(std::move(x),f);\n        }\n        if (deg(f) > 0) out.push_back({std::move(f),mult});\n\
    \        return true;\n    }\n\npublic:\n    explicit PrimePolynomial(int prime)\
    \ : p_(prime) {\n        if (p_ < 2) throw std::invalid_argument(\"prime\");\n\
    \        for (int d = 2; I(d)*d <= p_; ++d)\n            if (p_%d == 0) throw\
    \ std::invalid_argument(\"composite modulus\");\n    }\n\n    bool irreducible(const\
    \ Poly& f) const {\n        check(f);\n        int n = deg(f);\n        if (n\
    \ <= 1) return n == 1;\n        std::vector<bool> test(n+1);\n        int r =\
    \ n;\n        for (int d = 2; d*d <= r; ++d) if (r%d == 0) {\n            test[n/d]\
    \ = true;\n            do r /= d; while (r%d == 0);\n        }\n        if (r\
    \ > 1) test[n/r] = true;\n        Poly x{0,1};\n        std::vector<Poly> table;\n\
    \        for (int i = 1; i <= n; ++i) {\n            x = frobenius(std::move(x),f,table);\n\
    \            if (test[i] && deg(gcd(f,minus_term(x,1))) > 0) return false;\n \
    \       }\n        return x == Poly{0,1};\n    }\n\n    // Distinct factors in\
    \ degree then coefficient order. nullopt means only\n    // that the attempt budget\
    \ at one nontrivial split was exhausted.\n    std::optional<std::vector<Factor>>\
    \ factor(const Poly& input,\n            std::uint64_t seed = 0x88642064ca17581bULL,\
    \ int attempts = 64) const {\n        check(input);\n        if (attempts < 0)\
    \ throw std::invalid_argument(\"negative split budget\");\n        std::mt19937_64\
    \ rng(seed);\n        std::vector<Factor> out;\n        Poly f = input;\n    \
    \    int scale = 1;\n        while (deg(f) > 0) {\n            Poly derivative(deg(f));\n\
    \            for (int j = 1; j <= deg(f); ++j) derivative[j-1] = mul(j,f[j]);\n\
    \            trim(derivative);\n            Poly c = gcd(f,std::move(derivative));\n\
    \            Poly w = divide(std::move(f),c,true);\n            for (int i = 1;\
    \ deg(w) > 0; ++i) {\n                Poly y = gcd(w,c);\n                Poly\
    \ z = divide(std::move(w),y,true);\n                if (deg(z) > 0 && !distinct(std::move(z),i*scale,attempts,rng,out))\n\
    \                    return std::nullopt;\n                w = std::move(y);\n\
    \                c = divide(std::move(c),w,true);\n            }\n           \
    \ if (deg(c) == 0) break;\n            // The remaining factors have multiplicities\
    \ divisible by p.\n            f.resize(deg(c)/p_ + 1);\n            for (int\
    \ j = 0; j <= deg(f); ++j) f[j] = c[j*p_];\n            scale *= p_;\n       \
    \ }\n        std::sort(out.begin(),out.end(),[](const Factor& a, const Factor&\
    \ b) {\n            int i = deg(a.factor), j = deg(b.factor);\n            return\
    \ i != j ? i < j : a.factor < b.factor;\n        });\n        return out;\n  \
    \  }\n\n    // Order-independent deterministic check; no use of the random splitter.\n\
    \    bool verify(const Poly& f, const std::vector<Factor>& factors) const {\n\
    \        check(f);\n        if (factors.size() > std::size_t(deg(f))) return false;\n\
    \        Poly left = f;\n        for (std::size_t i = 0; i < factors.size(); ++i)\
    \ {\n            const auto& [a,m] = factors[i];\n            if (!valid(a) ||\
    \ deg(a) == 0 || m <= 0 || m > deg(left)/deg(a))\n                return false;\n\
    \            for (std::size_t j = 0; j < i; ++j)\n                if (a == factors[j].factor)\
    \ return false;\n            if (!irreducible(a)) return false;\n            for\
    \ (int k = 0; k < m; ++k) {\n                if (!divide(left,a).empty()) return\
    \ false;\n                left = divide(std::move(left),a,true);\n           \
    \ }\n        }\n        return deg(left) == 0;\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/prime_polynomial.cpp\"\n#include <cassert>\n#include <map>\n#line\
    \ 5 \"tests/prime_polynomial.cpp\"\nusing S=eez::fast::PrimePolynomial;using V=S::Poly;\n\
    V mul(const V&a,const V&b,int p){\n V c(a.size()+b.size()-1);\n for(int i=0;i<int(a.size());++i)for(int\
    \ j=0;j<int(b.size());++j)c[i+j]=(c[i+j]+1LL*a[i]*b[j])%p;\n return c;\n}\nstd::pair<V,bool>\
    \ div(V a,const V& b,int p){\n if(a.size()<b.size())return {V{},false};\n int\
    \ s=int(a.size()-b.size());V q(s+1);\n for(int i=s;i>=0;--i){\n  int c=q[i]=a[i+b.size()-1];\n\
    \  if(c)for(size_t j=0;j<b.size();++j){auto v=(a[i+j]-1LL*c*b[j])%p;a[i+j]=v<0?v+p:v;}\n\
    \ }\n for(int x:a)if(x)return {V{},false};\n return {q,true};\n}\nstd::map<V,int>\
    \ brute(V a,int p){\n std::map<V,int> out;\n for(int d=1;2*d<=int(a.size())-1;++d){\n\
    \  int num=1;for(int i=0;i<d;++i)num*=p;\n  V f(d+1);f.back()=1;\n  for(int id=0;id<num&&2*d<=int(a.size())-1;++id){\n\
    \   for(int z=id,j=0;j<d;++j,z/=p)f[j]=z%p;\n   for(;;){auto [q,ok]=div(a,f,p);if(!ok)break;++out[f];a=std::move(q);}\n\
    \  }\n }\n if(a.size()>1)++out[a];\n return out;\n}\n\nint main(){\n std::mt19937_64\
    \ rng(56137);\n for(int tc=0;tc<1500;++tc){\n  int p=tc%3==0?2:tc%3==1?3:5,n=rng()%11;\n\
    \  V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;\n  S s(p);auto z=s.factor(a,rng(),128);\n\
    \  assert(z&&s.verify(a,*z));\n  std::map<V,int> observed;\n  for(const auto&\
    \ f:*z)assert(observed.emplace(f.factor,f.multiplicity).second);\n  auto expected=brute(a,p);assert(observed==expected);\n\
    \  assert(s.irreducible(a)==(expected.size()==1&&expected.begin()->second==1));\n\
    \  if(!z->empty()){\n   ++z->front().multiplicity;assert(!s.verify(a,*z));\n \
    \ }\n }\n for(int p:{257,998244353,2147483647}){\n  S s(p);\n  for(int tc=0;tc<18;++tc){\n\
    \   int n=24+rng()%31;\n   V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;\n   auto\
    \ z=s.factor(a,rng(),128);assert(z&&s.verify(a,*z));\n   V prod{1};\n   for(const\
    \ auto& y:*z)for(int j=0;j<y.multiplicity;++j)prod=mul(prod,y.factor,p);\n   assert(prod==a);\n\
    \  }\n }\n S two(2);V f(2049);f[0]=f[2048]=1;\n auto z=two.factor(f);assert(z&&z->size()==1&&z->front().factor==V({1,1})&&z->front().multiplicity==2048);\n\
    \ S five(5);assert(!five.factor({4,0,1},17,0));assert(five.factor({1},17,0)->empty());\n\
    \ int bad=0;\n try{(void)S(21);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)five.factor({0,2});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)five.factor({1},17,-1);}catch(const std::invalid_argument&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  code: "#include \"../fast/fps/PrimePolynomial.hpp\"\n#include <cassert>\n#include\
    \ <map>\n#include <random>\nusing S=eez::fast::PrimePolynomial;using V=S::Poly;\n\
    V mul(const V&a,const V&b,int p){\n V c(a.size()+b.size()-1);\n for(int i=0;i<int(a.size());++i)for(int\
    \ j=0;j<int(b.size());++j)c[i+j]=(c[i+j]+1LL*a[i]*b[j])%p;\n return c;\n}\nstd::pair<V,bool>\
    \ div(V a,const V& b,int p){\n if(a.size()<b.size())return {V{},false};\n int\
    \ s=int(a.size()-b.size());V q(s+1);\n for(int i=s;i>=0;--i){\n  int c=q[i]=a[i+b.size()-1];\n\
    \  if(c)for(size_t j=0;j<b.size();++j){auto v=(a[i+j]-1LL*c*b[j])%p;a[i+j]=v<0?v+p:v;}\n\
    \ }\n for(int x:a)if(x)return {V{},false};\n return {q,true};\n}\nstd::map<V,int>\
    \ brute(V a,int p){\n std::map<V,int> out;\n for(int d=1;2*d<=int(a.size())-1;++d){\n\
    \  int num=1;for(int i=0;i<d;++i)num*=p;\n  V f(d+1);f.back()=1;\n  for(int id=0;id<num&&2*d<=int(a.size())-1;++id){\n\
    \   for(int z=id,j=0;j<d;++j,z/=p)f[j]=z%p;\n   for(;;){auto [q,ok]=div(a,f,p);if(!ok)break;++out[f];a=std::move(q);}\n\
    \  }\n }\n if(a.size()>1)++out[a];\n return out;\n}\n\nint main(){\n std::mt19937_64\
    \ rng(56137);\n for(int tc=0;tc<1500;++tc){\n  int p=tc%3==0?2:tc%3==1?3:5,n=rng()%11;\n\
    \  V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;\n  S s(p);auto z=s.factor(a,rng(),128);\n\
    \  assert(z&&s.verify(a,*z));\n  std::map<V,int> observed;\n  for(const auto&\
    \ f:*z)assert(observed.emplace(f.factor,f.multiplicity).second);\n  auto expected=brute(a,p);assert(observed==expected);\n\
    \  assert(s.irreducible(a)==(expected.size()==1&&expected.begin()->second==1));\n\
    \  if(!z->empty()){\n   ++z->front().multiplicity;assert(!s.verify(a,*z));\n \
    \ }\n }\n for(int p:{257,998244353,2147483647}){\n  S s(p);\n  for(int tc=0;tc<18;++tc){\n\
    \   int n=24+rng()%31;\n   V a(n+1,1);for(int i=0;i<n;++i)a[i]=rng()%p;\n   auto\
    \ z=s.factor(a,rng(),128);assert(z&&s.verify(a,*z));\n   V prod{1};\n   for(const\
    \ auto& y:*z)for(int j=0;j<y.multiplicity;++j)prod=mul(prod,y.factor,p);\n   assert(prod==a);\n\
    \  }\n }\n S two(2);V f(2049);f[0]=f[2048]=1;\n auto z=two.factor(f);assert(z&&z->size()==1&&z->front().factor==V({1,1})&&z->front().multiplicity==2048);\n\
    \ S five(5);assert(!five.factor({4,0,1},17,0));assert(five.factor({1},17,0)->empty());\n\
    \ int bad=0;\n try{(void)S(21);}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)five.factor({0,2});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)five.factor({1},17,-1);}catch(const std::invalid_argument&){++bad;}\n\
    \ assert(bad==3);\n}\n"
  dependsOn:
  - fast/fps/PrimePolynomial.hpp
  isVerificationFile: false
  path: tests/prime_polynomial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/prime_polynomial.cpp
layout: document
redirect_from:
- /library/tests/prime_polynomial.cpp
- /library/tests/prime_polynomial.cpp.html
title: tests/prime_polynomial.cpp
---
