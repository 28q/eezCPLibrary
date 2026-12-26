---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/real_root_isolation.cpp
    title: tests/real_root_isolation.cpp
  - icon: ':warning:'
    path: verify/custom/real_root_isolation.cpp
    title: verify/custom/real_root_isolation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/RealRootIsolation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/RealRootIsolation.hpp
  bundledCode: "#line 2 \"daily/math/RealRootIsolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RealRootIsolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ntemplate<class\
    \ Int>\nclass RealRootIsolation {\npublic:\n    struct Rational { Int numerator,denominator;\
    \ };\n    // An exact singleton or a half-open interval (left,right].\n    struct\
    \ Root { Rational left,right; std::size_t multiplicity; bool exact; };\nprivate:\n\
    \    using Poly=std::vector<Int>;\n    using Sequence=std::vector<Poly>;\n   \
    \ struct Factor { Sequence sturm; std::size_t multiplicity; };\n    Poly original_;\n\
    \    Sequence sturm_;\n    std::vector<Factor> factors_;\n    Int bound_=1;\n\n\
    \    static Int absval(Int a){if(a<0)a=-a;return a;}\n    static Int gcd_int(Int\
    \ a,Int b){\n        a=absval(std::move(a));b=absval(std::move(b));\n        while(b!=0){Int\
    \ r=a%b;a=std::move(b);b=std::move(r);}\n        return a;\n    }\n    static\
    \ void trim(Poly& p){while(!p.empty() && p.back()==0)p.pop_back();}\n    static\
    \ void primitive(Poly& p,bool positive=false){\n        trim(p);\n        if(p.empty())return;\n\
    \        Int c=0;\n        for(const auto& x:p){c=gcd_int(c,x);if(c==1)break;}\n\
    \        if(positive && p.back()<0)c=-c;\n        if(c!=1)for(auto& x:p)x/=c;\n\
    \    }\n    static Poly derivative(const Poly& p){\n        Poly q;\n        for(std::size_t\
    \ j=1;j<p.size();++j)q.push_back(p[j]*Int(j));\n        return q;\n    }\n   \
    \ static Poly prem(Poly a,const Poly& b){\n        const Int scale=absval(b.back());\n\
    \        while(!a.empty() && a.size()>=b.size()){\n            const std::size_t\
    \ shift=a.size()-b.size();\n            Int lead=a.back();\n            if(b.back()<0)lead=-lead;\n\
    \            for(auto& x:a)x*=scale;\n            for(std::size_t i=0;i<b.size();++i)a[i+shift]-=lead*b[i];\n\
    \            primitive(a);\n        }\n        return a;\n    }\n    static Poly\
    \ gcd_poly(Poly a,Poly b){\n        primitive(a,true);primitive(b,true);\n   \
    \     while(!b.empty()){\n            auto r=prem(std::move(a),b);\n         \
    \   a=std::move(b);b=std::move(r);\n            if(!b.empty() && b.back()<0)for(auto&\
    \ x:b)x=-x;\n        }\n        return a;\n    }\n    static Poly divide_exact(Poly\
    \ a,const Poly& b){\n        if(b.empty() || a.size()<b.size())throw std::logic_error(\"\
    invalid exact polynomial quotient\");\n        Poly q(a.size()-b.size()+1,Int(0));\n\
    \        for(std::size_t k=q.size();k--!=0;){\n            const Int lead=a[k+b.size()-1];\n\
    \            if(lead%b.back()!=0)throw std::logic_error(\"nonintegral polynomial\
    \ quotient\");\n            q[k]=lead/b.back();\n            for(std::size_t j=0;j<b.size();++j)a[k+j]-=q[k]*b[j];\n\
    \        }\n        trim(a);\n        if(!a.empty())throw std::logic_error(\"\
    nonzero exact polynomial remainder\");\n        trim(q);\n        return q;\n\
    \    }\n    static Sequence sturm(Poly p){\n        Sequence seq;\n        seq.push_back(std::move(p));\n\
    \        if(seq.front().size()<=1)return seq;\n        seq.push_back(derivative(seq.front()));\n\
    \        primitive(seq.back());\n        while(seq.back().size()>1){\n       \
    \     Poly r=prem(seq[seq.size()-2],seq.back());\n            if(r.empty())break;\n\
    \            for(auto& x:r)x=-x;\n            seq.push_back(std::move(r));\n \
    \       }\n        return seq;\n    }\n    static int sign(const Poly& p,const\
    \ Rational& x){\n        Int h=p.back(),scale=1;\n        for(std::size_t k=p.size()-1;k--!=0;){\n\
    \            scale*=x.denominator;\n            h=h*x.numerator+p[k]*scale;\n\
    \        }\n        return (h>0)-(h<0);\n    }\n    static std::size_t variation(const\
    \ Sequence& seq,const Rational& x){\n        std::size_t n=0;\n        int last=0;\n\
    \        for(const auto& p:seq)if(int v=sign(p,x);v){\n            n+=last!=0\
    \ && last!=v;\n            last=v;\n        }\n        return n;\n    }\n    static\
    \ Rational normalize(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive root endpoint denominator\");\n        const Int g=gcd_int(x.numerator,x.denominator);\n\
    \        x.numerator/=g;x.denominator/=g;\n        return x;\n    }\n    static\
    \ Rational midpoint(const Rational& a,const Rational& b){\n        const Int g=gcd_int(a.denominator,b.denominator);\n\
    \        const Int x=a.denominator/g,y=b.denominator/g;\n        return normalize({a.numerator*y+b.numerator*x,2*a.denominator*y});\n\
    \    }\n    std::size_t multiplicity(const Rational& a,const Rational& b,bool\
    \ exact) const {\n        for(const auto& f:factors_){\n            if(exact ?\
    \ sign(f.sturm.front(),b)==0 : variation(f.sturm,a)>variation(f.sturm,b))\n  \
    \              return f.multiplicity;\n        }\n        throw std::logic_error(\"\
    missing root multiplicity\");\n    }\npublic:\n    explicit RealRootIsolation(std::span<const\
    \ Int> coefficients,std::size_t degree_budget=256){\n        std::size_t n=coefficients.size();\n\
    \        while(n && coefficients[n-1]==0)--n;\n        if(!n)throw std::invalid_argument(\"\
    zero polynomial has infinitely many roots\");\n        if(n-1>degree_budget)throw\
    \ std::length_error(\"root degree budget exceeded\");\n        original_.assign(coefficients.begin(),coefficients.begin()+n);\n\
    \        primitive(original_);\n        if(n==1){sturm_=sturm(original_);return;}\n\
    \        const Int lead=absval(original_.back());\n        for(std::size_t i=0;i+1<n;++i){\n\
    \            const Int t=(absval(original_[i])+lead-1)/lead+1;\n            if(t>bound_)bound_=t;\n\
    \        }\n        Poly positive=original_;\n        primitive(positive,true);\n\
    \        Poly c=gcd_poly(positive,derivative(positive));\n        Poly w=divide_exact(positive,c);\n\
    \        sturm_=sturm(w);\n        for(std::size_t multiplicity=1;w.size()>1;++multiplicity){\n\
    \            auto y=gcd_poly(w,c);\n            auto z=divide_exact(w,y);\n  \
    \          if(z.size()>1)factors_.push_back({sturm(std::move(z)),multiplicity});\n\
    \            c=divide_exact(std::move(c),y);\n            w=std::move(y);\n  \
    \      }\n    }\n    int sign_at(const Rational& x) const {return sign(original_,normalize(x));}\n\
    \    std::size_t count(const Rational& a,const Rational& b) const {\n        const\
    \ auto x=normalize(a),y=normalize(b);\n        if(x.numerator*y.denominator>y.numerator*x.denominator)\n\
    \            throw std::invalid_argument(\"inverted root interval\");\n      \
    \  return variation(sturm_,x)-variation(sturm_,y);\n    }\n    std::vector<Root>\
    \ isolate(std::size_t precision=0,std::size_t probe_budget=1'000'000,\n      \
    \                        std::size_t precision_budget=4096) const {\n        if(precision>precision_budget)throw\
    \ std::length_error(\"root precision budget exceeded\");\n        if(original_.size()==1)return\
    \ {};\n        const Int scale=Int(1)<<precision;\n        struct Frame{Rational\
    \ a,b;std::size_t va,vb;};\n        Rational a{-bound_,1},b{bound_,1};\n     \
    \   std::vector<Frame> pending{{a,b,variation(sturm_,a),variation(sturm_,b)}};\n\
    \        std::vector<Root> out;\n        while(!pending.empty()){\n          \
    \  auto [l,r,vl,vr]=std::move(pending.back());pending.pop_back();\n          \
    \  if(vl==vr)continue;\n            if(vl-vr==1){\n                const bool\
    \ exact=sign(sturm_.front(),r)==0;\n                if(exact || (r.numerator*l.denominator-l.numerator*r.denominator)*scale\n\
    \                             <= l.denominator*r.denominator){\n             \
    \       const auto mult=multiplicity(l,r,exact);\n                    out.push_back({exact?r:l,r,mult,exact});\n\
    \                    continue;\n                }\n            }\n           \
    \ if(!probe_budget)throw std::length_error(\"root bisection probe budget exceeded\"\
    );\n            --probe_budget;\n            auto mid=midpoint(l,r);\n       \
    \     const auto vm=variation(sturm_,mid);\n            if(vm!=vr)pending.push_back({mid,std::move(r),vm,vr});\n\
    \            if(vl!=vm)pending.push_back({std::move(l),std::move(mid),vl,vm});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RealRootIsolation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/RealRootIsolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ntemplate<class\
    \ Int>\nclass RealRootIsolation {\npublic:\n    struct Rational { Int numerator,denominator;\
    \ };\n    // An exact singleton or a half-open interval (left,right].\n    struct\
    \ Root { Rational left,right; std::size_t multiplicity; bool exact; };\nprivate:\n\
    \    using Poly=std::vector<Int>;\n    using Sequence=std::vector<Poly>;\n   \
    \ struct Factor { Sequence sturm; std::size_t multiplicity; };\n    Poly original_;\n\
    \    Sequence sturm_;\n    std::vector<Factor> factors_;\n    Int bound_=1;\n\n\
    \    static Int absval(Int a){if(a<0)a=-a;return a;}\n    static Int gcd_int(Int\
    \ a,Int b){\n        a=absval(std::move(a));b=absval(std::move(b));\n        while(b!=0){Int\
    \ r=a%b;a=std::move(b);b=std::move(r);}\n        return a;\n    }\n    static\
    \ void trim(Poly& p){while(!p.empty() && p.back()==0)p.pop_back();}\n    static\
    \ void primitive(Poly& p,bool positive=false){\n        trim(p);\n        if(p.empty())return;\n\
    \        Int c=0;\n        for(const auto& x:p){c=gcd_int(c,x);if(c==1)break;}\n\
    \        if(positive && p.back()<0)c=-c;\n        if(c!=1)for(auto& x:p)x/=c;\n\
    \    }\n    static Poly derivative(const Poly& p){\n        Poly q;\n        for(std::size_t\
    \ j=1;j<p.size();++j)q.push_back(p[j]*Int(j));\n        return q;\n    }\n   \
    \ static Poly prem(Poly a,const Poly& b){\n        const Int scale=absval(b.back());\n\
    \        while(!a.empty() && a.size()>=b.size()){\n            const std::size_t\
    \ shift=a.size()-b.size();\n            Int lead=a.back();\n            if(b.back()<0)lead=-lead;\n\
    \            for(auto& x:a)x*=scale;\n            for(std::size_t i=0;i<b.size();++i)a[i+shift]-=lead*b[i];\n\
    \            primitive(a);\n        }\n        return a;\n    }\n    static Poly\
    \ gcd_poly(Poly a,Poly b){\n        primitive(a,true);primitive(b,true);\n   \
    \     while(!b.empty()){\n            auto r=prem(std::move(a),b);\n         \
    \   a=std::move(b);b=std::move(r);\n            if(!b.empty() && b.back()<0)for(auto&\
    \ x:b)x=-x;\n        }\n        return a;\n    }\n    static Poly divide_exact(Poly\
    \ a,const Poly& b){\n        if(b.empty() || a.size()<b.size())throw std::logic_error(\"\
    invalid exact polynomial quotient\");\n        Poly q(a.size()-b.size()+1,Int(0));\n\
    \        for(std::size_t k=q.size();k--!=0;){\n            const Int lead=a[k+b.size()-1];\n\
    \            if(lead%b.back()!=0)throw std::logic_error(\"nonintegral polynomial\
    \ quotient\");\n            q[k]=lead/b.back();\n            for(std::size_t j=0;j<b.size();++j)a[k+j]-=q[k]*b[j];\n\
    \        }\n        trim(a);\n        if(!a.empty())throw std::logic_error(\"\
    nonzero exact polynomial remainder\");\n        trim(q);\n        return q;\n\
    \    }\n    static Sequence sturm(Poly p){\n        Sequence seq;\n        seq.push_back(std::move(p));\n\
    \        if(seq.front().size()<=1)return seq;\n        seq.push_back(derivative(seq.front()));\n\
    \        primitive(seq.back());\n        while(seq.back().size()>1){\n       \
    \     Poly r=prem(seq[seq.size()-2],seq.back());\n            if(r.empty())break;\n\
    \            for(auto& x:r)x=-x;\n            seq.push_back(std::move(r));\n \
    \       }\n        return seq;\n    }\n    static int sign(const Poly& p,const\
    \ Rational& x){\n        Int h=p.back(),scale=1;\n        for(std::size_t k=p.size()-1;k--!=0;){\n\
    \            scale*=x.denominator;\n            h=h*x.numerator+p[k]*scale;\n\
    \        }\n        return (h>0)-(h<0);\n    }\n    static std::size_t variation(const\
    \ Sequence& seq,const Rational& x){\n        std::size_t n=0;\n        int last=0;\n\
    \        for(const auto& p:seq)if(int v=sign(p,x);v){\n            n+=last!=0\
    \ && last!=v;\n            last=v;\n        }\n        return n;\n    }\n    static\
    \ Rational normalize(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive root endpoint denominator\");\n        const Int g=gcd_int(x.numerator,x.denominator);\n\
    \        x.numerator/=g;x.denominator/=g;\n        return x;\n    }\n    static\
    \ Rational midpoint(const Rational& a,const Rational& b){\n        const Int g=gcd_int(a.denominator,b.denominator);\n\
    \        const Int x=a.denominator/g,y=b.denominator/g;\n        return normalize({a.numerator*y+b.numerator*x,2*a.denominator*y});\n\
    \    }\n    std::size_t multiplicity(const Rational& a,const Rational& b,bool\
    \ exact) const {\n        for(const auto& f:factors_){\n            if(exact ?\
    \ sign(f.sturm.front(),b)==0 : variation(f.sturm,a)>variation(f.sturm,b))\n  \
    \              return f.multiplicity;\n        }\n        throw std::logic_error(\"\
    missing root multiplicity\");\n    }\npublic:\n    explicit RealRootIsolation(std::span<const\
    \ Int> coefficients,std::size_t degree_budget=256){\n        std::size_t n=coefficients.size();\n\
    \        while(n && coefficients[n-1]==0)--n;\n        if(!n)throw std::invalid_argument(\"\
    zero polynomial has infinitely many roots\");\n        if(n-1>degree_budget)throw\
    \ std::length_error(\"root degree budget exceeded\");\n        original_.assign(coefficients.begin(),coefficients.begin()+n);\n\
    \        primitive(original_);\n        if(n==1){sturm_=sturm(original_);return;}\n\
    \        const Int lead=absval(original_.back());\n        for(std::size_t i=0;i+1<n;++i){\n\
    \            const Int t=(absval(original_[i])+lead-1)/lead+1;\n            if(t>bound_)bound_=t;\n\
    \        }\n        Poly positive=original_;\n        primitive(positive,true);\n\
    \        Poly c=gcd_poly(positive,derivative(positive));\n        Poly w=divide_exact(positive,c);\n\
    \        sturm_=sturm(w);\n        for(std::size_t multiplicity=1;w.size()>1;++multiplicity){\n\
    \            auto y=gcd_poly(w,c);\n            auto z=divide_exact(w,y);\n  \
    \          if(z.size()>1)factors_.push_back({sturm(std::move(z)),multiplicity});\n\
    \            c=divide_exact(std::move(c),y);\n            w=std::move(y);\n  \
    \      }\n    }\n    int sign_at(const Rational& x) const {return sign(original_,normalize(x));}\n\
    \    std::size_t count(const Rational& a,const Rational& b) const {\n        const\
    \ auto x=normalize(a),y=normalize(b);\n        if(x.numerator*y.denominator>y.numerator*x.denominator)\n\
    \            throw std::invalid_argument(\"inverted root interval\");\n      \
    \  return variation(sturm_,x)-variation(sturm_,y);\n    }\n    std::vector<Root>\
    \ isolate(std::size_t precision=0,std::size_t probe_budget=1'000'000,\n      \
    \                        std::size_t precision_budget=4096) const {\n        if(precision>precision_budget)throw\
    \ std::length_error(\"root precision budget exceeded\");\n        if(original_.size()==1)return\
    \ {};\n        const Int scale=Int(1)<<precision;\n        struct Frame{Rational\
    \ a,b;std::size_t va,vb;};\n        Rational a{-bound_,1},b{bound_,1};\n     \
    \   std::vector<Frame> pending{{a,b,variation(sturm_,a),variation(sturm_,b)}};\n\
    \        std::vector<Root> out;\n        while(!pending.empty()){\n          \
    \  auto [l,r,vl,vr]=std::move(pending.back());pending.pop_back();\n          \
    \  if(vl==vr)continue;\n            if(vl-vr==1){\n                const bool\
    \ exact=sign(sturm_.front(),r)==0;\n                if(exact || (r.numerator*l.denominator-l.numerator*r.denominator)*scale\n\
    \                             <= l.denominator*r.denominator){\n             \
    \       const auto mult=multiplicity(l,r,exact);\n                    out.push_back({exact?r:l,r,mult,exact});\n\
    \                    continue;\n                }\n            }\n           \
    \ if(!probe_budget)throw std::length_error(\"root bisection probe budget exceeded\"\
    );\n            --probe_budget;\n            auto mid=midpoint(l,r);\n       \
    \     const auto vm=variation(sturm_,mid);\n            if(vm!=vr)pending.push_back({mid,std::move(r),vm,vr});\n\
    \            if(vl!=vm)pending.push_back({std::move(l),std::move(mid),vl,vm});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/RealRootIsolation.hpp
  requiredBy:
  - verify/custom/real_root_isolation.cpp
  - tests/real_root_isolation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/RealRootIsolation.hpp
layout: document
title: "\u6574\u6570\u4FC2\u6570\u591A\u9805\u5F0F\u306E\u5B9F\u6839\u5206\u96E2"
---

整数係数多項式に対して全実根を分離し、各根の重複度を求める。また、有理数端点の半開区間内にある相異なる実根の個数を求める。 浮動小数点演算は使わない。

## API

- `eez::daily::RealRootIsolation<Int>(coefficients,degree_budget=256)`：係数は低次から並べます。
  Int は符号付きの厳密整数型です。途中の係数も収まる必要があるため、
  `boost::multiprecision::cpp_int` などを利用してください。
  高次の連続した0係数を取り除いて次数を決める。ゼロ多項式は `invalid_argument`、次数上限の超過は `length_error`。非零の定数は実根0個。
- `Rational{numerator,denominator}`：分母は正でなければなりません。
  `sign_at(x)` は元の多項式の符号を −1・0・1 で返します。
- `count(a,b)`：半開区間 (a,b] の相異なる実根数。重複度は合算しない。$a=b$ なら0。分母0以下や $a>b$ は `invalid_argument`。
- `isolate(precision=0,probe_budget=1000000,precision_budget=4096)`：
  全実根を昇順に返す。探索区間の指定は不要。
  各 `Root{left,right,multiplicity,exact}` は、幅が $2^{-\mathrm{precision}}$ 以下で相異なる実根を1個だけ含む $(\mathrm{left},\mathrm{right}]$。右端が根と確定した場合は `exact=true` で `left=right` の一点を表す。有理根をすべて厳密値として返すわけではない。
  精度上限・二分回数の予算を超えると `length_error`。

## 計算量

次数 $d>0$ で、前処理後の `sign_at` は $O(d)$、`count` は $O(d^2)$ 回の多倍長算術（有理数の正規化は別）。定数多項式は正規化を除けば定数回。
Sturm 列には高々 d+1 本の多項式があり、各多項式を O(d) 回の演算で評価できるためです。

平方因子を分解して重複度を区別し、符号を保つ擬除算で Sturm 列を作ります。
二分ごとに Sturm 列を有理点で評価します。ビット計算量は係数の大きさ、
根間の距離、精度に依存します。二分回数は明示的な予算で制限できます。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/RealRootIsolation.hpp"
int main() {
    using Z=boost::multiprecision::cpp_int;
    const Z p[] = {1,-2,1};
    const eez::daily::RealRootIsolation<Z> roots(p);
    assert(roots.count({0,1},{1,1})==1);
    assert(roots.isolate()[0].multiplicity==2);
}
```

参考: [Sturm, Mémoire sur la résolution des équations numériques (1835)](https://pnp.mathematik.uni-stuttgart.de/igt/eiserm/enseignement/Sturm-memoire-transcrit.pdf)。
