---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/lattice.cpp
    title: tests/lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"geometry/lattice.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    // eezCPLibrary add-on. C++20, GCC/Clang.\n#include <algorithm>\n#include <array>\n\
    #include <climits>\n#include <ostream>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <string>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#ifdef EEZ_LATTICE_BIGINT\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #endif\n\nnamespace lattice {\nusing ll = long long;\n#ifdef EEZ_LATTICE_BIGINT\n\
    using Z = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                       boost::multiprecision::et_off>;\ninline\
    \ std::string str(const Z& a) { return a.str(); }\n#else\n// Trap intermediate\
    \ overflow even when the result itself would fit.\nstruct Z {\n    using I = __int128_t;\n\
    \    I v = 0;\n    constexpr Z() = default;\n    template<class T> requires (std::is_integral_v<T>\
    \ || std::is_same_v<T,I>)\n    constexpr Z(T x): v(x) {}\n    explicit operator\
    \ ll() const {\n        if (v < LLONG_MIN || v > LLONG_MAX) fail();\n        return\
    \ ll(v);\n    }\n    [[noreturn]] static void fail() {\n        throw std::overflow_error(\"\
    lattice: use EEZ_LATTICE_BIGINT\");\n    }\n    friend bool operator==(Z,Z) =\
    \ default;\n    friend auto operator<=>(Z,Z) = default;\n    friend Z operator+(Z\
    \ a,Z b) { I r; if(__builtin_add_overflow(a.v,b.v,&r)) fail(); return r; }\n \
    \   friend Z operator-(Z a,Z b) { I r; if(__builtin_sub_overflow(a.v,b.v,&r))\
    \ fail(); return r; }\n    friend Z operator*(Z a,Z b) { I r; if(__builtin_mul_overflow(a.v,b.v,&r))\
    \ fail(); return r; }\n    friend Z operator-(Z a) { return Z(0)-a; }\n    static\
    \ void check(Z a,Z b) {\n        if(!b.v) throw std::domain_error(\"lattice: zero\
    \ divisor\");\n        if(b.v==-1 && a.v==std::numeric_limits<I>::min()) fail();\n\
    \    }\n    friend Z operator/(Z a,Z b) { check(a,b); return a.v/b.v; }\n    friend\
    \ Z operator%(Z a,Z b) { check(a,b); return a.v%b.v; }\n    Z& operator+=(Z x)\
    \ { return *this=*this+x; }\n    Z& operator-=(Z x) { return *this=*this-x; }\n\
    \    Z& operator*=(Z x) { return *this=*this*x; }\n};\ninline std::string str(Z\
    \ a) {\n    std::string s;\n    auto x=a.v;\n    do { int d=int(x%10); s+=char('0'+(d<0?-d:d));\
    \ x/=10; } while(x);\n    if(a<0) s+='-';\n    std::reverse(s.begin(),s.end());\n\
    \    return s;\n}\n#endif\ninline std::ostream& print(std::ostream& o,const Z&\
    \ z) { return o<<str(z); }\n#ifndef EEZ_LATTICE_BIGINT\ninline std::ostream& operator<<(std::ostream&\
    \ o,Z z) { return print(o,z); }\n#endif\nstruct Sums {\n    Z count=0, sum_x=0,\
    \ sum_y=0;\n    Sums& operator+=(const Sums& b) {\n        count+=b.count; sum_x+=b.sum_x;\
    \ sum_y+=b.sum_y; return *this;\n    }\n    friend Sums operator+(Sums a,const\
    \ Sums& b) { return a+=b; }\n    friend Sums operator-(Sums a) { return {-a.count,-a.sum_x,-a.sum_y};\
    \ }\n    friend Sums operator-(Sums a,Sums b) { return a+(-b); }\n};\nenum class\
    \ Shape { convex, concave };\nnamespace detail {\ninline int sg(Z a) { return\
    \ (a>0)-(a<0); }\ninline Z absz(Z a) { return a<0?-a:a; }\ninline Z fd(Z a,Z b)\
    \ { Z q=a/b; return q-((a%b!=0)&&((a<0)!=(b<0))); }\ninline Z tri(Z a) { return\
    \ a%2==0 ? a/2*(a+1) : a*((a+1)/2); }\ninline Z gcdz(Z a,Z b) {\n    a=absz(a);\
    \ b=absz(b);\n    while(b!=0) { Z c=a%b; a=b; b=c; }\n    return a;\n}\ninline\
    \ Z isqrt(Z a) {\n    if(a<0) throw std::domain_error(\"lattice: negative radicand\"\
    );\n    if(a<2) return a;\n#ifdef EEZ_LATTICE_BIGINT\n    return boost::multiprecision::sqrt(a);\n\
    #else\n    auto x=static_cast<__uint128_t>(a.v);\n    auto hi=static_cast<unsigned\
    \ long long>(x>>64);\n    int bits=hi?128-__builtin_clzll(hi):64-__builtin_clzll((unsigned\
    \ long long)x);\n    Z r=Z::I(1)<<((bits+1)/2);\n    for(;;) { Z t=(r+a/r)/2;\
    \ if(t>=r) return r; r=t; }\n#endif\n}\ntemplate<class Pred> ll first(ll a,ll\
    \ b,Pred pred) {\n    while(a<b) { ll m=std::midpoint(a,b); if(pred(m)) b=m; else\
    \ a=m+1; }\n    return a;\n}\ninline void span_ok(ll l,ll r) {\n    if(l>r ||\
    \ Z(r)-l>LLONG_MAX) throw std::invalid_argument(\"lattice: invalid interval\"\
    );\n}\n// Moments of t_i=floor((a*i+b)/m), i in [0,n): sum t, sum i*t, sum T(t).\n\
    template<bool Moments> Sums euclid(Z n,Z a,Z b,Z m) {\n    if(n<=0) return {};\n\
    \    Z p=fd(a,m), q=fd(b,m);\n    a-=p*m; b-=q*m;\n    Z h=(a*(n-1)+b)/m;\n  \
    \  Sums u;\n    if(h>0) {\n        auto g=euclid<Moments>(h,m,m+a-1-b,a);\n  \
    \      u.count=n*h-g.count;\n        if constexpr(Moments) {\n            u.sum_x=tri(n-1)*h-g.sum_y+g.count;\n\
    \            u.sum_y=n*tri(h)-g.sum_x-g.count;\n        }\n    }\n    Z t=tri(n-1);\n\
    \    if constexpr(Moments) {\n        Z t2=t*(2*n-1)/3;\n        u.sum_y+=p*u.sum_x+q*u.count+tri(q)*n+p*q*t;\n\
    \        if(p!=0) u.sum_y+=p*p*(t2-t)/2+tri(p)*t;\n        u.sum_x+=p*t2+q*t;\n\
    \    }\n    u.count+=p*t+q*n;\n    return u;\n}\n// The intercept b is local to\
    \ x=l.\ntemplate<bool M> Sums line(ll l,ll r,Z a,Z b,Z d) {\n    if(d<0) { a=-a;\
    \ b=-b; d=-d; }\n    auto s=euclid<M>(Z(r)-l,a,b,d);\n    if constexpr(M) s.sum_x+=Z(l)*s.count;\n\
    \    return s;\n}\ntemplate<bool M> Sums col(ll x,Z y) {\n    if constexpr(M)\
    \ return {y,Z(x)*y,tri(y)};\n    return {y,0,0};\n}\n// An affine strip (lower,upper]\
    \ of area < 1/2 contains only collinear\n// lattice points. Locate the two extreme\
    \ points by prefix counts.\n// The caller supplies exact floor(k*f(x)) and sign(f(b)-f(a)-dy).\n\
    template<bool M,class Floor,class Diff>\nSums curve(ll l,ll r,Shape shape,const\
    \ Floor& floor_k,const Diff& diff) {\n    if(l>=r) return {};\n    if(r-l<9) {\n\
    \        Sums s;\n        for(ll x=l;x<r;++x) s+=col<M>(x,floor_k(x,Z(1)));\n\
    \        return s;\n    }\n    ll w=r-1-l, mid=l+w/2;\n    // Cheap rejection\
    \ before asking a sqrt oracle for a wide fixed-point value.\n    if(w>65536) {\n\
    \        Z a=floor_k(l,Z(1)), b=floor_k(r-1,Z(1)), c=floor_k(mid,Z(1));\n    \
    \    if(absz((c-a)*w-(b-a)*(mid-l))>2*Z(w)) {\n            ll split=std::midpoint(l,r);\n\
    \            return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);\n\
    \        }\n    }\n    Z k=Z(64)*w;\n    Z u=floor_k(l,k), v=floor_k(r-1,k), z=floor_k(mid,k);\n\
    \    Z a=v-u, b=u*w, d=k*w;\n    Z error=absz((z-u)*w-a*(mid-l));\n    // Midpoint\
    \ chord gap bounds the maximum gap by w/floor(w/2).\n    // The scaled samples\
    \ each have <1 error; padding by 12 is sufficient.\n    if(error>2*Z(w)) {\n \
    \       ll split=std::midpoint(l,r);\n        return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);\n\
    \    }\n    Z lo=b-12*Z(w), hi=b+12*Z(w);\n    Sums ans=line<M>(l,r,a,lo,d);\n\
    \    auto pref=[&](ll e) {\n        return line<false>(l,e,a,hi,d).count-line<false>(l,e,a,lo,d).count;\n\
    \    };\n    Z total=pref(r);\n    if(total==0) return ans;\n    auto at=[&](Z\
    \ id){return first(l,r,[&](ll x){return pref(x+1)>=id;});};\n    auto top=[&](ll\
    \ x){return fd(hi+a*(x-l),d);};\n    ll x0=at(1); Z y0=top(x0);\n    if(total==1)\
    \ {\n        if(floor_k(x0,Z(1))>=y0) ans+={1,M?Z(x0):Z(0),M?y0:Z(0)};\n     \
    \   return ans;\n    }\n    ll x1=at(total), n=static_cast<ll>(total);\n    ll\
    \ dx=(x1-x0)/(n-1); Z dy=(top(x1)-y0)/(n-1);\n    auto X=[&](ll i){return x0+i*dx;};\n\
    \    auto ok=[&](ll i){return floor_k(X(i),Z(1))>=y0+dy*i;};\n    auto add=[&](ll\
    \ i,ll j) {\n        Z len=j-i;\n        ans.count+=len;\n        if constexpr(M)\
    \ {\n            Z t=tri(j-1)-tri(i-1);\n            ans.sum_x+=len*x0+t*dx; ans.sum_y+=len*y0+t*dy;\n\
    \        }\n    };\n    bool cv=shape==Shape::convex;\n    if(ok(0)==!cv && ok(n-1)==!cv)\
    \ {\n        if(!cv) add(0,n);\n        return ans;\n    }\n    ll p=first(0,n-1,[&](ll\
    \ i){\n        int c=diff(X(i),X(i+1),dy);\n        return cv?c>=0:c<=0;\n   \
    \ });\n    auto inner=[&](ll i){return ok(i)!=cv;};\n    ll i=first(0,p,inner);\n\
    \    ll j=first(p,n,[&](ll t){return !inner(t);});\n    if(cv) { add(0,i); add(j,n);\
    \ }\n    else add(i,j);\n    return ans;\n}\n} // detail\ninline Z floor_div(Z\
    \ a,Z b) {\n    if(b==0) throw std::domain_error(\"lattice: zero divisor\");\n\
    \    return detail::fd(a,b);\n}\ninline int sign(Z a) {return detail::sg(a);}\n\
    inline Z isqrt(Z a) {return detail::isqrt(a);}\ntemplate<class Floor,class Diff>\n\
    Z convex_floor_sum(ll l,ll r,Shape shape,const Floor& floor_k,const Diff& diff)\
    \ {\n    detail::span_ok(l,r);\n    return detail::curve<false>(l,r,shape,floor_k,diff).count;\n\
    }\nnamespace fast {\ninline Z floor_sum(ll l,ll r,Z a,Z b,Z m) {\n    detail::span_ok(l,r);\n\
    \    if(m==0) throw std::domain_error(\"lattice: zero divisor\");\n    return\
    \ detail::line<false>(l,r,a,a*l+b,m).count;\n}\ninline Z quadratic_floor_sum(ll\
    \ l,ll r,Z a,Z b,Z c,Z m) {\n    using namespace detail;\n    if(m==0) throw std::domain_error(\"\
    lattice: zero divisor\");\n    if(a==0) return floor_sum(l,r,b,c,m);\n    auto\
    \ f=[&](ll x){return (a*x+b)*x+c;};\n    return convex_floor_sum(l,r,sg(a)==sg(m)?Shape::convex:Shape::concave,\n\
    \        [&](ll x,Z k){return fd(k*f(x),m);},\n        [&](ll x,ll y,Z dy){return\
    \ sg(f(y)-f(x)-dy*m)*sg(m);});\n}\n}\n} // lattice\n#include <map>\n#include <memory>\n\
    #include <functional>\n#include <unordered_map>\n\nnamespace lattice {\nstruct\
    \ Box {\n    ll xl,xr,yl,yr; // inclusive\n    Box(ll x0,ll x1,ll y0,ll y1):xl(x0),xr(x1),yl(y0),yr(y1){}\n\
    \    bool empty() const { return xl>xr || yl>yr; }\n    void check() const {\n\
    \        if(empty()) return;\n        if(xr==LLONG_MAX || yr==LLONG_MAX || yl==LLONG_MIN)\n\
    \            throw std::invalid_argument(\"lattice: no room for sentinel\");\n\
    \        detail::span_ok(xl,xr+1); detail::span_ok(yl,yr+1);\n    }\n};\nnamespace\
    \ detail {\n// Dense univariate coefficients in increasing order.\nstruct U {\n\
    \    std::vector<Z> c;\n    U()=default;\n    explicit U(Z t) { if(t!=0) c.push_back(t);\
    \ }\n    void trim() { while(!c.empty() && c.back()==0) c.pop_back(); }\n    int\
    \ deg() const { return int(c.size())-1; }\n    Z operator[](int i) const { return\
    \ i>deg()?Z(0):c[i]; }\n    Z eval(Z x) const {\n        Z r=0;\n        for(int\
    \ i=deg();i>=0;--i) r=r*x+c[i];\n        return r;\n    }\n    friend U operator+(U\
    \ a,const U& b) {\n        a.c.resize(std::max(a.c.size(),b.c.size()));\n    \
    \    for(int i=0;i<=b.deg();++i) a.c[i]+=b.c[i];\n        a.trim(); return a;\n\
    \    }\n    friend U operator-(U a) { for(Z& t:a.c)t=-t; return a; }\n    friend\
    \ U operator-(U a,const U& b) { return a+(-b); }\n    friend U operator*(const\
    \ U& a,const U& b) {\n        U r;\n        if(a.deg()<0 || b.deg()<0) return\
    \ r;\n        r.c.resize(a.deg()+b.deg()+1);\n        for(int i=0;i<=a.deg();++i)\
    \ for(int j=0;j<=b.deg();++j) r.c[i+j]+=a.c[i]*b.c[j];\n        return r;\n  \
    \  }\n    friend U operator*(U a,Z k) { for(auto& t:a.c)t*=k; a.trim(); return\
    \ a; }\n    U deriv() const {\n        U r;\n        for(int i=1;i<=deg();++i)\
    \ r.c.push_back(c[i]*i);\n        return r;\n    }\n    U delta() const {\n  \
    \      U r;\n        for(int i=deg();i>=0;--i) {\n            r.c.insert(r.c.begin(),Z(0));\n\
    \            for(int j=0;j<r.deg();++j) r.c[j]+=r.c[j+1];\n            r.c[0]+=c[i];\n\
    \        }\n        return r-*this;\n    }\n};\ninline void uniq(std::vector<ll>&\
    \ v) {\n    std::sort(v.begin(),v.end()); v.erase(std::unique(v.begin(),v.end()),v.end());\n\
    }\n// Isolate changes of sign on INTEGERS via forward differences, including tangencies.\n\
    inline void cuts(const U& p,ll l,ll r,std::vector<ll>& out) {\n    if(p.deg()<1\
    \ || r-l<2) return;\n    std::vector<ll> v{l,r-1};\n    if(p.deg()>1) cuts(p.delta(),l,r-1,v);\n\
    \    uniq(v);\n    for(size_t i=1;i<v.size();++i) {\n        ll a=v[i-1], b=v[i];\n\
    \        int s=sg(p.eval(a)), t=sg(p.eval(b));\n        if(s==t) continue;\n \
    \       int dir=t>s?1:-1;\n        ll u=first(a,b,[&](ll x){return sg(p.eval(x))!=s;});\n\
    \        out.push_back(u);\n        if(s*t<0 && p.eval(u)==0)\n            out.push_back(first(u,b,[&](ll\
    \ x){return sg(p.eval(x))==dir;}));\n    }\n}\nstruct Poly {\n    std::map<std::pair<int,int>,Z>\
    \ c;\n    Poly()=default;\n    explicit Poly(Z v,int i=0,int j=0) { if(v!=0) c[{i,j}]=v;\
    \ }\n    void add(int i,int j,Z v) {\n        auto k=std::pair{i,j};\n       \
    \ if((c[k]+=v)==0) c.erase(k);\n    }\n    bool constant() const { return c.empty()\
    \ || c.rbegin()->first==std::pair{0,0}; }\n    Z at(int i,int j) const { auto\
    \ it=c.find({i,j}); return it==c.end()?Z(0):it->second; }\n    bool linear() const\
    \ {\n        for(auto& [ij,v]:c) if(ij.first+ij.second>1) return false;\n    \
    \    return true;\n    }\n    bool supported() const {\n        for(auto& [ij,v]:c)\
    \ if(ij.second>1 && ij.first+ij.second>2) return false;\n        int d=0;\n  \
    \      for(auto& [ij,v]:c) d=std::max(d,ij.first+ij.second);\n        return d<=2\
    \ || at(0,2)==0;\n    }\n    friend Poly operator+(Poly a,const Poly& b) {\n \
    \       for(auto& [ij,v]:b.c) a.add(ij.first,ij.second,v);\n        return a;\n\
    \    }\n    friend Poly operator-(Poly a) { for(auto& [ij,v]:a.c) v=-v; return\
    \ a; }\n    friend Poly operator-(Poly a,const Poly& b) { return a+(-b); }\n \
    \   friend Poly operator*(const Poly& a,const Poly& b) {\n        Poly r;\n  \
    \      for(auto& [ij,u]:a.c) for(auto& [kl,v]:b.c)\n            r.add(ij.first+kl.first,ij.second+kl.second,u*v);\n\
    \        return r;\n    }\n    U coeff(int j) const {\n        U p;\n        for(auto&\
    \ [ij,v]:c) if(ij.second==j) {\n            p.c.resize(ij.first+1); p.c[ij.first]=v;\n\
    \        }\n        return p;\n    }\n    U column(ll x) const {\n        U p;\n\
    \        int d=-1;\n        for(auto& [ij,v]:c) d=std::max(d,ij.second);\n   \
    \     for(int j=0;j<=d;++j) p.c.push_back(coeff(j).eval(x));\n        p.trim();\
    \ return p;\n    }\n};\nstruct Oracle {\n    Shape shape;\n    std::function<Z(ll,Z)>\
    \ floor_k;\n    std::function<int(ll,ll,Z)> diff;\n};\nstruct Node {\n    using\
    \ Ptr=std::shared_ptr<const Node>;\n    char op;\n    Poly p;\n    Ptr a,b;\n\
    \    std::shared_ptr<const Oracle> oracle;\n    explicit Node(Poly v):op('p'),p(std::move(v)){}\n\
    \    explicit Node(Oracle f):op('p'),oracle(std::make_shared<Oracle>(std::move(f))){}\n\
    \    Node(char o,Ptr l,Ptr r):op(o),a(std::move(l)),b(std::move(r)){}\n};\n} //\
    \ detail\n\nstruct Region {\n    using Ptr=detail::Node::Ptr;\n    Ptr root;\n\
    \    explicit Region(Ptr n):root(std::move(n)){}\n    explicit Region(bool x):Region(std::make_shared<detail::Node>(detail::Poly(Z(!x)))){}\n\
    \    friend Region operator!(Region a) { return Region(std::make_shared<detail::Node>('!',a.root,nullptr));\
    \ }\n    friend Region operator&&(Region a,Region b) { return Region(std::make_shared<detail::Node>('&',a.root,b.root));\
    \ }\n    friend Region operator||(Region a,Region b) { return Region(std::make_shared<detail::Node>('|',a.root,b.root));\
    \ }\n    friend Region operator^(Region a,Region b) { return Region(std::make_shared<detail::Node>('^',a.root,b.root));\
    \ }\n    Region& operator&=(Region b) { return *this=*this&&b; }\n    Region&\
    \ operator|=(Region b) { return *this=*this||b; }\n};\ntemplate<class Floor,class\
    \ Diff>\nRegion below(Shape shape,Floor floor_k,Diff diff) {\n    return Region(std::make_shared<detail::Node>(\n\
    \        detail::Oracle{shape,std::move(floor_k),std::move(diff)}));\n}\nstruct\
    \ Expr {\n    using P=detail::Poly;\n    P p,q;\n    std::vector<P> holes;\n \
    \   template<class T> requires std::is_integral_v<T>\n    Expr(T v):p(Z(v)),q(Z(1)){}\n\
    \    Expr(Z v):p(v),q(Z(1)){}\n    Expr(P n,P d,std::vector<P> h={}):p(std::move(n)),q(std::move(d)),holes(std::move(h)){}\n\
    \    Expr merge(const Expr& b,P n,P d) const {\n        Expr r(std::move(n),std::move(d),holes);\n\
    \        r.holes.insert(r.holes.end(),b.holes.begin(),b.holes.end());\n      \
    \  return r;\n    }\n    friend Expr operator-(Expr a) { a.p=-a.p; return a; }\n\
    \    friend Expr operator+(const Expr& a,const Expr& b) {return a.merge(b,a.p*b.q+b.p*a.q,a.q*b.q);}\n\
    \    friend Expr operator-(const Expr& a,const Expr& b) {return a+(-b);}\n   \
    \ friend Expr operator*(const Expr& a,const Expr& b) {return a.merge(b,a.p*b.p,a.q*b.q);}\n\
    \    friend Expr operator/(const Expr& a,const Expr& b) {\n        auto r=a.merge(b,a.p*b.q,a.q*b.p);\n\
    \        if(!b.q.constant() || b.q.c.empty()) r.holes.push_back(b.q);\n      \
    \  return r;\n    }\n    static Region le(const P& p) {return Region(std::make_shared<detail::Node>(p));}\n\
    \    static Region nz(const P& p) {return !le(p)||!le(-p);}\n    Region compare(char\
    \ op) const {\n        auto test=[&](const P& n)->Region{\n            if(op=='<')\
    \ return !le(-n);\n            if(op=='=') return le(n)&&le(-n);\n           \
    \ if(op=='!') return nz(n);\n            return le(n);\n        };\n        Region\
    \ r(false);\n        if(q.constant()) {\n            int s=detail::sg(q.at(0,0));\n\
    \            if(!s) return r;\n            r=test(s>0?p:-p);\n        } else {\n\
    \            // q>0 and q<0 are separate, so q=0 never satisfies an atom.\n  \
    \          r=(!le(q)&&test(p))||(!le(-q)&&test(-p));\n        }\n        for(auto&\
    \ h:holes) r=r&&nz(h);\n        return r;\n    }\n    friend Region operator<=(const\
    \ Expr& a,const Expr& b) {return (a-b).compare('L');}\n    friend Region operator>=(const\
    \ Expr& a,const Expr& b) {return b<=a;}\n    friend Region operator<(const Expr&\
    \ a,const Expr& b) {return (a-b).compare('<');}\n    friend Region operator>(const\
    \ Expr& a,const Expr& b) {return b<a;}\n    friend Region operator==(const Expr&\
    \ a,const Expr& b) {return (a-b).compare('=');}\n    friend Region operator!=(const\
    \ Expr& a,const Expr& b) {return (a-b).compare('!');}\n};\ninline Expr X() {return\
    \ Expr(detail::Poly(1,1,0),detail::Poly(1));}\ninline Expr Y() {return Expr(detail::Poly(1,0,1),detail::Poly(1));}\n\
    inline Expr rat(Z a,Z b) {return Expr(a)/Expr(b);}\ninline Expr sq(const Expr&\
    \ a) {return a*a;}\ninline Expr pow(Expr a,unsigned n) {\n    Expr b(1);\n   \
    \ if(n==0) { b.holes=a.holes; b.holes.push_back(a.q); }\n    for(;n;n>>=1) { if(n&1)\
    \ b=b*a; if(n>1) a=a*a; }\n    return b;\n}\nnamespace detail {\nstruct Program\
    \ {\n    struct Op {char op; int a,b;};\n    std::vector<Poly> p;\n    std::vector<std::shared_ptr<const\
    \ Oracle>> oracle;\n    bool custom=false;\n    std::vector<Op> code;\n    std::vector<unsigned\
    \ char> val;\n    explicit Program(const Region& region) {\n        std::unordered_map<const\
    \ Node*,int> id;\n        std::vector<const Node*> stack{region.root.get()};\n\
    \        while(!stack.empty()) {\n            auto u=stack.back();\n         \
    \   if(id.contains(u)) { stack.pop_back(); continue; }\n            if(u->a &&\
    \ !id.contains(u->a.get())) { stack.push_back(u->a.get()); continue; }\n     \
    \       if(u->b && !id.contains(u->b.get())) { stack.push_back(u->b.get()); continue;\
    \ }\n            int a=u->a?id.at(u->a.get()):int(p.size()), b=u->b?id.at(u->b.get()):0;\n\
    \            if(u->op=='p') {\n                p.push_back(u->p); oracle.push_back(u->oracle);\n\
    \                if(u->oracle) custom=true;\n            }\n            id[u]=int(code.size());\
    \ code.push_back({u->op,a,b}); stack.pop_back();\n        }\n        val.resize(code.size());\n\
    \    }\n    bool eval(const std::vector<unsigned char>& x) {\n        int i=0;\n\
    \        for(auto [op,a,b]:code) {\n            bool z=op=='p'?x[a]:op=='!'?!val[a]:op=='&'?(val[a]&val[b]):\n\
    \                   op=='|'?(val[a]|val[b]):(val[a]^val[b]);\n            val[i++]=z;\n\
    \        }\n        return val.back();\n    }\n};\n} // detail\ninline bool contains(const\
    \ Region& f,ll x,ll y) {\n    detail::Program g(f);\n    std::vector<unsigned\
    \ char> v;\n    for(size_t i=0;i<g.p.size();++i)\n        v.push_back(g.oracle[i]?g.oracle[i]->floor_k(x,1)>=y:g.p[i].column(x).eval(y)<=0);\n\
    \    return g.eval(v);\n}\n} // lattice\n\nnamespace lattice::detail {\nstruct\
    \ Line {\n    Z a,b,d;\n    Z num(ll x) const { return a*x+b; }\n    int cmp(const\
    \ Line& h,ll x) const { return sg(num(x)*h.d-h.num(x)*d); }\n    int slope(const\
    \ Line& h) const { return sg(a*h.d-h.a*d); }\n    template<bool M> Sums sum(ll\
    \ l,ll r) const { return line<M>(l,r,a,num(l),d); }\n};\nstruct Lit { int id;\
    \ bool neg; };\nstruct Linear {\n    std::vector<Line> f;\n    std::vector<std::pair<Lit,Lit>>\
    \ clauses;\n    Box b;\n    bool units=true,complement=false;\n    explicit Linear(Box\
    \ box):b(box){}\n    bool compile(const Program& g) {\n        if(g.custom) return\
    \ false;\n        std::vector<char> flip;\n        for(auto& p:g.p) {\n      \
    \      if(!p.linear()) return false;\n            Z a=p.at(1,0),c=p.at(0,0),h=p.at(0,1);\n\
    \            flip.push_back(h<0);\n            if(h==0) {\n                //\
    \ On the box replace a vertical predicate by a steep graph.\n                Z\
    \ w=Z(b.yr)-b.yl+1;\n                f.push_back({-w*a,Z(b.yr)-w*c,1});\n    \
    \        } else f.push_back({-2*a*sg(h),(1-2*c)*sg(h),2*absz(h)});\n        }\n\
    \        int root=int(g.code.size())-1;\n        auto lit=[&](int i,bool neg)\
    \ {\n            while(g.code[i].op=='!') { neg=!neg; i=g.code[i].a; }\n     \
    \       auto [op,a,t]=g.code[i];\n            return op=='p'?Lit{a,bool(neg^flip[a])}:Lit{-1,false};\n\
    \        };\n        // First try CNF; also support pure unions via De Morgan.\n\
    \        for(int pass=0;pass<2;++pass) {\n            complement=pass==1; units=true;\
    \ clauses.clear();\n            std::vector<int> todo{root};\n            bool\
    \ ok=true;\n            while(!todo.empty()) {\n                int i=todo.back();\
    \ todo.pop_back();\n                auto [op,a,t]=g.code[i];\n               \
    \ if(op==(pass?'|':'&')) {todo.push_back(a);todo.push_back(t);continue;}\n   \
    \             Lit u=lit(i,complement),v=u;\n                if(!pass && op=='|')\
    \ { u=lit(a,false);v=lit(t,false); }\n                if(u.id<0 || v.id<0) { ok=false;break;\
    \ }\n                if(u.id==v.id && u.neg!=v.neg) continue;\n              \
    \  if(u.id!=v.id) units=false;\n                clauses.emplace_back(u,v);\n \
    \           }\n            if(ok) break;\n            if(pass) return false;\n\
    \        }\n        for(bool neg:{false,true}) {\n            Lit t{int(f.size()),neg};\n\
    \            f.push_back({0,neg?Z(b.yl)-1:Z(b.yr),1}); clauses.emplace_back(t,t);\n\
    \        }\n        return true;\n    }\n    using Piece=std::pair<ll,int>;\n\
    \    // Upper or lower envelope of affine functions on the integer domain.\n \
    \   std::vector<Piece> envelope(bool lower) const {\n        std::vector<int>\
    \ ids;\n        for(auto& [u,v]:clauses) if(u.neg==lower) ids.push_back(u.id);\n\
    \        int dir=lower?1:-1;\n        std::sort(ids.begin(),ids.end(),[&](int\
    \ i,int j) {\n            int s=f[i].slope(f[j]);\n            return s?dir*s<0:dir*f[i].cmp(f[j],b.xl)>0;\n\
    \        });\n        std::vector<Piece> hull;\n        for(int i:ids) {\n   \
    \         ll x=b.xl;\n            while(!hull.empty()) {\n                auto\
    \ [l,j]=hull.back();\n                if(f[i].slope(f[j])==0) {x=b.xr+1;break;}\n\
    \                x=first(l,b.xr+1,[&](ll t){return dir*f[i].cmp(f[j],t)>=0;});\n\
    \                if(x>l) break;\n                hull.pop_back();\n          \
    \  }\n            if(x<=b.xr) hull.emplace_back(x,i);\n        }\n        hull.emplace_back(b.xr+1,-1);\n\
    \        return hull;\n    }\n    template<bool M> Sums intersection() const {\n\
    \        auto lo=envelope(true), hi=envelope(false);\n        Sums ans;\n    \
    \    size_t i=0,j=0;\n        while(i+1<lo.size() && j+1<hi.size()) {\n      \
    \      ll l=std::max(lo[i].first,hi[j].first);\n            ll r=std::min(lo[i+1].first,hi[j+1].first);\n\
    \            auto& u=f[hi[j].second]; auto& v=f[lo[i].second];\n            if(lo[i+1].first==r)\
    \ ++i;\n            if(hi[j+1].first==r) ++j;\n            if(u.slope(v)>0) l=first(l,r,[&](ll\
    \ x){return u.cmp(v,x)>0;});\n            else r=first(l,r,[&](ll x){return u.cmp(v,x)<=0;});\n\
    \            if(l<r) ans+=u.sum<M>(l,r)-v.sum<M>(l,r);\n        }\n        return\
    \ ans;\n    }\n    template<bool M> Sums cnf() const {\n        int n=int(f.size());\n\
    \        std::vector<int> ord(n),pos(n);\n        std::iota(ord.begin(),ord.end(),0);\n\
    \        auto less=[&](int i,int j,ll x) {\n            int s=f[i].cmp(f[j],x);\n\
    \            return s?s<0:i<j;\n        };\n        std::sort(ord.begin(),ord.end(),[&](int\
    \ i,int j){return less(i,j,b.xl);});\n        for(int i=0;i<n;++i) pos[ord[i]]=i;\n\
    \        std::vector<ll> bad(n+2);\n        std::map<std::pair<int,int>,ll> cross;\n\
    \        for(auto [u,v]:clauses) {\n            int l=0,r=n+1;\n            for(auto\
    \ t:{u,v}) {\n                if(t.neg) r=std::min(r,pos[t.id]+1);\n         \
    \       else l=std::max(l,pos[t.id]+1);\n            }\n            if(l<r) {++bad[l];--bad[r];}\n\
    \            if(u.id!=v.id) cross[std::minmax(u.id,v.id)]+=u.neg==v.neg?1:-1;\n\
    \        }\n        std::partial_sum(bad.begin(),bad.end(),bad.begin());\n   \
    \     struct Event {ll x;int id;};\n        std::vector<Event> ev;\n        for(int\
    \ i=0;i<n;++i) for(int j=i+1;j<n;++j) {\n            int u=ord[i],v=ord[j];\n\
    \            if(less(v,u,b.xr)) {\n                ll x=first(b.xl,b.xr,[&](ll\
    \ t){return less(v,u,t);});\n                ev.push_back({x,v});\n          \
    \  }\n        }\n        std::sort(ev.begin(),ev.end(),[](auto u,auto v){return\
    \ u.x<v.x;});\n        Sums ans;\n        std::vector<ll> start(n,b.xl);\n   \
    \     auto flush=[&](int k,ll x){\n            int id=ord[k],sgn=(bad[k]==0)-(bad[k+1]==0);\n\
    \            if(sgn && start[id]<x) {\n                auto z=f[id].sum<M>(start[id],x);\n\
    \                ans+=sgn>0?z:-z;\n            }\n            start[id]=x;\n \
    \       };\n        for(size_t i=0,j;i<ev.size();i=j) {\n            ll x=ev[i].x;\n\
    \            for(j=i+1;j<ev.size() && ev[j].x==x;++j) {}\n            // Stable\
    \ insertion by old rank resolves all swaps in the same column.\n            std::sort(ev.begin()+i,ev.begin()+j,[&](auto\
    \ u,auto v){return pos[u.id]<pos[v.id];});\n            for(size_t t=i;t<j;++t)\
    \ {\n                int v=ev[t].id,k=pos[v];\n                while(k && less(v,ord[k-1],x))\
    \ {\n                    int u=ord[k-1];\n                    flush(k-1,x);flush(k,x);\n\
    \                    auto it=cross.find(std::minmax(u,v));\n                 \
    \   ll coef=it==cross.end()?0:it->second;\n                    bad[k]=bad[k-1]+bad[k+1]-bad[k]-coef;\n\
    \                    std::swap(ord[k],ord[k-1]); pos[u]=k;pos[v]=--k;\n      \
    \          }\n            }\n        }\n        for(int k=0;k<n;++k) flush(k,b.xr+1);\n\
    \        return ans;\n    }\n    template<bool M> Sums solve() const {\n     \
    \   auto z=units?intersection<M>():cnf<M>();\n        if(!complement) return z;\n\
    \        return line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1)-z;\n\
    \    }\n};\n} // lattice::detail\n// eezCPLibrary add-on: exact lattice counting\
    \ for Boolean regions.\n\nnamespace lattice {\nnamespace detail {\n// Sum integer\
    \ polynomial values by the Newton forward formula.\ninline Z poly_sum(U p,ll l,ll\
    \ r) {\n    Z n=Z(r)-l,choose=1,ans=0;\n    for(int i=1;p.deg()>=0 && i<=n;++i)\
    \ {\n        Z a=n-i+1,g=gcdz(a,i);\n        choose=choose/(Z(i)/g)*(a/g);\n \
    \       ans+=choose*p.eval(l);\n        p=p.delta();\n    }\n    return ans;\n\
    }\n// sign(a+b*sqrt(d)+c*sqrt(e)). Square only after checking signs.\ninline int\
    \ one(Z a,Z b,Z d) {\n    if(d==0 || b==0) return sg(a);\n    if(a==0 || sg(a)==sg(b))\
    \ return sg(b);\n    return sg(a)*sg(a*a-b*b*d);\n}\ninline int two(Z a,Z b,Z\
    \ d,Z c,Z e) {\n    if(c==0 || e==0) return one(a,b,d);\n    if(b==0 || d==0)\
    \ return one(a,c,e);\n    if(d==e) return one(a,b+c,d);\n    if(a==0) return sg(b)==sg(c)?sg(b):sg(b)*sg(b*b*d-c*c*e);\n\
    \    int s=one(a,b,d);\n    if(!s || s==sg(c)) return sg(c);\n    return s*one(a*a+b*b*d-c*c*e,2*a*b,d);\n\
    }\nstruct Arc {\n    // (p + s*sqrt(d))/q.  q>0 for radical arcs.\n    U p,q,d,bend;\n\
    \    int s,id;\n    Arc(U a,U b,int index,U rad=U(),int sign=0)\n        :p(std::move(a)),q(std::move(b)),d(std::move(rad)),s(sign),id(index)\
    \ {\n        if(s) bend=(d*d.deriv().deriv()*2-d.deriv()*d.deriv())*s;\n     \
    \   else {\n            // Numerator of f(x+2)-2f(x+1)+f(x), valid even when\n\
    \            // a rational function has two poles between adjacent columns.\n\
    \            U p1=p+p.delta(),q1=q+q.delta();\n            U p2=p1+p1.delta(),q2=q1+q1.delta();\n\
    \            bend=p2*q1*q-p1*q*q2*2+p*q1*q2;\n        }\n    }\n    Z scaled(ll\
    \ x,Z k) const {\n        Z a=p.eval(x), b=q.eval(x);\n        if(!s) return fd(k*a,b);\n\
    \        Z g=gcdz(k,b);\n        k=k/g; b=b/g;\n        Z t=d.eval(x)*k*k, z=detail::isqrt(t);\n\
    \        if(s<0) z=-z-(z*z!=t);\n        return fd(k*a+z,b);\n    }\n    int cmp(ll\
    \ x,const Arc& v,ll y,Z shift=0) const {\n        Z u=q.eval(x),w=v.q.eval(y);\n\
    \        Z a=p.eval(x)*w-v.p.eval(y)*u-shift*u*w;\n        return sg(u)*sg(w)*two(a,s*w,d.eval(x),-v.s*u,v.d.eval(y));\n\
    \    }\n    template<bool M> Sums sum(ll l,ll r) const {\n        if(!s && p.deg()<=1\
    \ && q.deg()==0)\n            return line<M>(l,r,p[1],p.eval(l),q[0]);\n     \
    \   if(!s && q.deg()==0) {\n            U a=p;\n            bool integral=true;\n\
    \            for(int i=2;i<=p.deg();++i) {\n                integral&=p[i]%q[0]==0;\n\
    \                a.c[i]=p[i]/q[0];\n            }\n            if(integral) {\n\
    \                if constexpr(!M) {\n                    a.c[0]=a.c[1]=0;\n  \
    \                  auto t=line<false>(l,r,p[1],p[0]+p[1]*l,q[0]);\n          \
    \          t.count+=poly_sum(a,l,r); return t;\n                } else if(p[1]%q[0]==0)\
    \ {\n                    a.c[0]=fd(p[0],q[0]); a.c[1]=p[1]/q[0];\n           \
    \         U x; x.c={0,1};\n                    return {poly_sum(a,l,r),poly_sum(a*x,l,r),poly_sum(a*(a+U(1)),l,r)/2};\n\
    \                }\n            }\n        }\n        int cur=sg(bend.eval(l))*sg(q.eval(l));\n\
    \        return curve<M>(l,r,cur>=0?Shape::convex:Shape::concave,\n          \
    \  [&](ll x,Z k){return scaled(x,k);},\n            [&](ll x,ll y,Z dy){return\
    \ cmp(y,*this,x,dy);});\n    }\n};\n// Cut wherever a sign used by the radical\
    \ comparison can change.\n// Extra cuts are harmless; this works also for coincident\
    \ components.\ninline void crossing(const Arc& u,const Arc& v,ll l,ll r,std::vector<ll>&\
    \ ev) {\n    U a=u.p*v.q-v.p*u.q;\n    cuts(a,l,r,ev);\n    if(!u.s && !v.s) return;\n\
    \    U b=v.q*u.s,c=u.q*(-v.s);\n    U h=b*b*u.d, k=c*c*v.d;\n    if(!v.s) { cuts(a*a-h,l,r,ev);\
    \ return; }\n    if(!u.s) { cuts(a*a-k,l,r,ev); return; }\n    if(a.deg()<0) {\
    \ cuts(h-k,l,r,ev); return; }\n    if((u.d-v.d).deg()<0) {\n        cuts(b+c,l,r,ev);\
    \ cuts(a*a-(b+c)*(b+c)*u.d,l,r,ev); return;\n    }\n    U aa=a*a, z=aa+h-k;\n\
    \    cuts(aa-h,l,r,ev); cuts(z,l,r,ev);\n    cuts(z*z-aa*h*4,l,r,ev);\n}\ntemplate<bool\
    \ M> Sums columns(Program& g,Box b) {\n    Sums ans;\n    std::vector<unsigned\
    \ char> v(g.p.size());\n    for(ll x=b.xl;x<=b.xr;++x) {\n        std::vector<U>\
    \ p;\n        std::vector<ll> e{b.yl,b.yr+1};\n        for(size_t i=0;i<g.p.size();++i)\
    \ {\n            if(g.oracle[i]) {\n                U u(-g.oracle[i]->floor_k(x,1));\
    \ u.c.resize(2); u.c[1]=1;\n                p.push_back(std::move(u));\n     \
    \       } else p.push_back(g.p[i].column(x));\n            cuts(p.back(),b.yl,b.yr+1,e);\n\
    \        }\n        uniq(e);\n        for(size_t i=1;i<e.size();++i) {\n     \
    \       for(size_t j=0;j<p.size();++j) v[j]=p[j].eval(e[i-1])<=0;\n          \
    \  if(g.eval(v)) ans+=col<M>(x,e[i]-1)-col<M>(x,e[i-1]-1);\n        }\n    }\n\
    \    return ans;\n}\ntemplate<bool M> Sums sweep(Program& g,Box b) {\n    ll l=b.xl,r=b.xr+1;\n\
    \    std::vector<ll> ev{l,r};\n    std::vector<Arc> arcs;\n    struct Init {Z\
    \ a; U b,c;};\n    std::vector<Init> base;\n    // For integers, P<=0 iff 2P-1<0.\
    \ No lattice point lies on a root.\n    for(int i=0;i<int(g.p.size());++i) {\n\
    \        auto& f=g.p[i];\n        Z a=2*f.at(0,2);\n        U h=f.coeff(1)*2,k=f.coeff(0)*2-U(1);\n\
    \        base.push_back({a,h,k});\n        if(a==0) {\n            cuts(h,l,r,ev);\
    \ cuts(k,l,r,ev);\n            if(h.deg()>=0) arcs.emplace_back(-k,h,i);\n   \
    \     } else {\n            U d=h*h-k*(4*a); cuts(d,l,r,ev); cuts(d.deriv(),l,r,ev);\n\
    \            for(int s:{-1,1}) arcs.emplace_back(h*(-sg(a)),U(2*absz(a)),i,d,s);\n\
    \        }\n    }\n    int bot=int(arcs.size()),top=bot+1;\n    arcs.emplace_back(U(2*Z(b.yl)-1),U(2),-1);\n\
    \    arcs.emplace_back(U(2*Z(b.yr)+1),U(2),-1);\n    int n=int(arcs.size());\n\
    \    for(int i=0;i<n;++i) {\n        cuts(arcs[i].bend,l,r,ev);\n        for(int\
    \ j=0;j<i;++j) crossing(arcs[i],arcs[j],l,r,ev);\n    }\n    uniq(ev);\n    Sums\
    \ ans;\n    std::vector<ll> start(n,l);\n    std::vector<int> old(n),now(n),ord,shape(n);\n\
    \    std::vector<unsigned char> v(base.size());\n    auto flush=[&](int i,ll x)\
    \ {\n        if(old[i] && start[i]<x) {\n            Sums z=arcs[i].template sum<M>(start[i],x);\n\
    \            ans+=old[i]>0?z:-z;\n        }\n        start[i]=x;\n    };\n   \
    \ for(size_t j=1;j<ev.size();++j) {\n        ll x=ev[j-1];\n        for(size_t\
    \ i=0;i<base.size();++i) {\n            auto& t=base[i]; int bsg=sg(t.b.eval(x));\n\
    \            v[i]=t.a!=0?t.a<0:bsg!=0?bsg>0:t.c.eval(x)<0;\n        }\n      \
    \  ord.clear();\n        for(int i=0;i<n;++i)\n            if(arcs[i].q.eval(x)!=0\
    \ && (!arcs[i].s || arcs[i].d.eval(x)>=0)) ord.push_back(i);\n        std::sort(ord.begin(),ord.end(),[&](int\
    \ i,int k){return arcs[i].cmp(x,arcs[k],x)<0;});\n        std::fill(now.begin(),now.end(),0);\n\
    \        int prev=-1;\n        for(int i:ord) {\n            if(prev!=-1 && g.eval(v))\
    \ { ++now[i]; --now[prev]; }\n            if(i==top) break;\n            if(i!=bot)\
    \ v[arcs[i].id]^=1;\n            if(i==bot || prev!=-1) prev=i;\n        }\n \
    \       for(int i=0;i<n;++i) {\n            const auto& a=arcs[i];\n         \
    \   // Do not merge across a pole, curvature change, or missing branch.\n    \
    \        int t=sg(a.q.eval(x))*(2+sg(a.bend.eval(x)));\n            if(a.s) t+=10*sg(a.d.deriv().eval(x));\n\
    \            if(old[i]!=now[i] || shape[i]!=t) flush(i,x);\n            old[i]=now[i];\
    \ shape[i]=t;\n        }\n    }\n    for(int i=0;i<n;++i) flush(i,r);\n    return\
    \ ans;\n}\n} // detail\n\nenum class Engine { automatic, curves, columns };\n\
    namespace detail {\n// One arbitrary convex/concave threshold (possibly negated).\
    \ Split at its\n// extremum, then at both box boundaries on each monotone part.\n\
    template<bool M> Sums single_oracle(Program& g,Box b) {\n    const auto& f=*g.oracle[0];\n\
    \    bool cv=f.shape==Shape::convex;\n    ll pivot=first(b.xl,b.xr,[&](ll x){\n\
    \        int s=f.diff(x,x+1,0);\n        return cv?s>=0:s<=0;\n    });\n    auto\
    \ whole=line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1);\n  \
    \  bool left=g.eval({0}), right=g.eval({1});\n    if(left==right) return left?whole:Sums{};\n\
    \    Sums ans;\n    auto part=[&](ll l,ll r,bool up) {\n        if(l==r) return;\n\
    \        std::vector<ll> ev{l,r};\n        for(ll h:{b.yl,b.yr}) ev.push_back(first(l,r,[&](ll\
    \ x){\n            return (f.floor_k(x,1)>=h)==up;\n        }));\n        uniq(ev);\n\
    \        for(size_t i=1;i<ev.size();++i) {\n            ll a=ev[i-1],z=ev[i];\n\
    \            Z h=f.floor_k(a,1);\n            if(h<b.yl) continue;\n         \
    \   auto s=h>=b.yr?line<M>(a,z,0,b.yr,1):curve<M>(a,z,f.shape,f.floor_k,f.diff);\n\
    \            ans+=s-line<M>(a,z,0,Z(b.yl)-1,1);\n        }\n    };\n    part(b.xl,pivot,!cv);\
    \ part(pivot,b.xr+1,cv);\n    return right?ans:whole-ans;\n}\ntemplate<bool M>\
    \ Sums solve(const Region& f,Box b,Engine mode) {\n    if(b.empty()) return {};\n\
    \    b.check();\n    Program g(f);\n    if(g.custom && g.p.size()==1 && mode!=Engine::columns)\
    \ return single_oracle<M>(g,b);\n    if(mode==Engine::automatic) {\n        Linear\
    \ lin(b);\n        if(lin.compile(g)) return lin.solve<M>();\n    }\n    bool\
    \ ok=!g.custom;\n    for(auto& t:g.p) ok&=t.supported();\n    if(!g.custom &&\
    \ !ok && mode!=Engine::columns) {\n        auto rev=g.p;\n        bool supported=true;\n\
    \        for(auto& t:rev) {\n            Poly s;\n            for(auto& [ij,v]:t.c)\
    \ s.add(ij.second,ij.first,v);\n            t=std::move(s);\n            supported&=t.supported();\n\
    \        }\n        if(supported || (mode==Engine::automatic && b.yr-b.yl<b.xr-b.xl))\
    \ {\n            Box bt(b.yl,b.yr,b.xl,b.xr);\n            if(bt.yl!=LLONG_MIN)\
    \ {\n                g.p=std::move(rev);\n                auto z=supported?sweep<M>(g,bt):columns<M>(g,bt);\n\
    \                std::swap(z.sum_x,z.sum_y);\n                return z;\n    \
    \        }\n        }\n    }\n    if(mode==Engine::curves && !ok) throw std::invalid_argument(\"\
    lattice: unsupported implicit degree\");\n    if(!ok || mode==Engine::columns)\
    \ return columns<M>(g,b);\n    return sweep<M>(g,b);\n}\n} // detail\ninline Sums\
    \ sum_points(const Region& f,Box b,Engine mode=Engine::automatic) {\n    return\
    \ detail::solve<true>(f,b,mode);\n}\ninline Z count_points(const Region& f,Box\
    \ b,Engine mode=Engine::automatic) {\n    return detail::solve<false>(f,b,mode).count;\n\
    }\nnamespace fast {\ninline Z count_2cnf(const Region& f,Box b) {\n    if(b.empty())\
    \ return 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f)))\
    \ throw std::invalid_argument(\"expected linear 2-CNF\");\n    return lin.solve<false>().count;\n\
    }\ninline Z count_halfplanes(const Region& f,Box b) {\n    if(b.empty()) return\
    \ 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f))\
    \ || !lin.units || lin.complement)\n        throw std::invalid_argument(\"expected\
    \ intersection of half-planes\");\n    return lin.solve<false>().count;\n}\n}\n\
    } // lattice\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n//\
    \ eezCPLibrary add-on. C++20, GCC/Clang.\n#include <algorithm>\n#include <array>\n\
    #include <climits>\n#include <ostream>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <string>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#ifdef EEZ_LATTICE_BIGINT\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #endif\n\nnamespace lattice {\nusing ll = long long;\n#ifdef EEZ_LATTICE_BIGINT\n\
    using Z = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                       boost::multiprecision::et_off>;\ninline\
    \ std::string str(const Z& a) { return a.str(); }\n#else\n// Trap intermediate\
    \ overflow even when the result itself would fit.\nstruct Z {\n    using I = __int128_t;\n\
    \    I v = 0;\n    constexpr Z() = default;\n    template<class T> requires (std::is_integral_v<T>\
    \ || std::is_same_v<T,I>)\n    constexpr Z(T x): v(x) {}\n    explicit operator\
    \ ll() const {\n        if (v < LLONG_MIN || v > LLONG_MAX) fail();\n        return\
    \ ll(v);\n    }\n    [[noreturn]] static void fail() {\n        throw std::overflow_error(\"\
    lattice: use EEZ_LATTICE_BIGINT\");\n    }\n    friend bool operator==(Z,Z) =\
    \ default;\n    friend auto operator<=>(Z,Z) = default;\n    friend Z operator+(Z\
    \ a,Z b) { I r; if(__builtin_add_overflow(a.v,b.v,&r)) fail(); return r; }\n \
    \   friend Z operator-(Z a,Z b) { I r; if(__builtin_sub_overflow(a.v,b.v,&r))\
    \ fail(); return r; }\n    friend Z operator*(Z a,Z b) { I r; if(__builtin_mul_overflow(a.v,b.v,&r))\
    \ fail(); return r; }\n    friend Z operator-(Z a) { return Z(0)-a; }\n    static\
    \ void check(Z a,Z b) {\n        if(!b.v) throw std::domain_error(\"lattice: zero\
    \ divisor\");\n        if(b.v==-1 && a.v==std::numeric_limits<I>::min()) fail();\n\
    \    }\n    friend Z operator/(Z a,Z b) { check(a,b); return a.v/b.v; }\n    friend\
    \ Z operator%(Z a,Z b) { check(a,b); return a.v%b.v; }\n    Z& operator+=(Z x)\
    \ { return *this=*this+x; }\n    Z& operator-=(Z x) { return *this=*this-x; }\n\
    \    Z& operator*=(Z x) { return *this=*this*x; }\n};\ninline std::string str(Z\
    \ a) {\n    std::string s;\n    auto x=a.v;\n    do { int d=int(x%10); s+=char('0'+(d<0?-d:d));\
    \ x/=10; } while(x);\n    if(a<0) s+='-';\n    std::reverse(s.begin(),s.end());\n\
    \    return s;\n}\n#endif\ninline std::ostream& print(std::ostream& o,const Z&\
    \ z) { return o<<str(z); }\n#ifndef EEZ_LATTICE_BIGINT\ninline std::ostream& operator<<(std::ostream&\
    \ o,Z z) { return print(o,z); }\n#endif\nstruct Sums {\n    Z count=0, sum_x=0,\
    \ sum_y=0;\n    Sums& operator+=(const Sums& b) {\n        count+=b.count; sum_x+=b.sum_x;\
    \ sum_y+=b.sum_y; return *this;\n    }\n    friend Sums operator+(Sums a,const\
    \ Sums& b) { return a+=b; }\n    friend Sums operator-(Sums a) { return {-a.count,-a.sum_x,-a.sum_y};\
    \ }\n    friend Sums operator-(Sums a,Sums b) { return a+(-b); }\n};\nenum class\
    \ Shape { convex, concave };\nnamespace detail {\ninline int sg(Z a) { return\
    \ (a>0)-(a<0); }\ninline Z absz(Z a) { return a<0?-a:a; }\ninline Z fd(Z a,Z b)\
    \ { Z q=a/b; return q-((a%b!=0)&&((a<0)!=(b<0))); }\ninline Z tri(Z a) { return\
    \ a%2==0 ? a/2*(a+1) : a*((a+1)/2); }\ninline Z gcdz(Z a,Z b) {\n    a=absz(a);\
    \ b=absz(b);\n    while(b!=0) { Z c=a%b; a=b; b=c; }\n    return a;\n}\ninline\
    \ Z isqrt(Z a) {\n    if(a<0) throw std::domain_error(\"lattice: negative radicand\"\
    );\n    if(a<2) return a;\n#ifdef EEZ_LATTICE_BIGINT\n    return boost::multiprecision::sqrt(a);\n\
    #else\n    auto x=static_cast<__uint128_t>(a.v);\n    auto hi=static_cast<unsigned\
    \ long long>(x>>64);\n    int bits=hi?128-__builtin_clzll(hi):64-__builtin_clzll((unsigned\
    \ long long)x);\n    Z r=Z::I(1)<<((bits+1)/2);\n    for(;;) { Z t=(r+a/r)/2;\
    \ if(t>=r) return r; r=t; }\n#endif\n}\ntemplate<class Pred> ll first(ll a,ll\
    \ b,Pred pred) {\n    while(a<b) { ll m=std::midpoint(a,b); if(pred(m)) b=m; else\
    \ a=m+1; }\n    return a;\n}\ninline void span_ok(ll l,ll r) {\n    if(l>r ||\
    \ Z(r)-l>LLONG_MAX) throw std::invalid_argument(\"lattice: invalid interval\"\
    );\n}\n// Moments of t_i=floor((a*i+b)/m), i in [0,n): sum t, sum i*t, sum T(t).\n\
    template<bool Moments> Sums euclid(Z n,Z a,Z b,Z m) {\n    if(n<=0) return {};\n\
    \    Z p=fd(a,m), q=fd(b,m);\n    a-=p*m; b-=q*m;\n    Z h=(a*(n-1)+b)/m;\n  \
    \  Sums u;\n    if(h>0) {\n        auto g=euclid<Moments>(h,m,m+a-1-b,a);\n  \
    \      u.count=n*h-g.count;\n        if constexpr(Moments) {\n            u.sum_x=tri(n-1)*h-g.sum_y+g.count;\n\
    \            u.sum_y=n*tri(h)-g.sum_x-g.count;\n        }\n    }\n    Z t=tri(n-1);\n\
    \    if constexpr(Moments) {\n        Z t2=t*(2*n-1)/3;\n        u.sum_y+=p*u.sum_x+q*u.count+tri(q)*n+p*q*t;\n\
    \        if(p!=0) u.sum_y+=p*p*(t2-t)/2+tri(p)*t;\n        u.sum_x+=p*t2+q*t;\n\
    \    }\n    u.count+=p*t+q*n;\n    return u;\n}\n// The intercept b is local to\
    \ x=l.\ntemplate<bool M> Sums line(ll l,ll r,Z a,Z b,Z d) {\n    if(d<0) { a=-a;\
    \ b=-b; d=-d; }\n    auto s=euclid<M>(Z(r)-l,a,b,d);\n    if constexpr(M) s.sum_x+=Z(l)*s.count;\n\
    \    return s;\n}\ntemplate<bool M> Sums col(ll x,Z y) {\n    if constexpr(M)\
    \ return {y,Z(x)*y,tri(y)};\n    return {y,0,0};\n}\n// An affine strip (lower,upper]\
    \ of area < 1/2 contains only collinear\n// lattice points. Locate the two extreme\
    \ points by prefix counts.\n// The caller supplies exact floor(k*f(x)) and sign(f(b)-f(a)-dy).\n\
    template<bool M,class Floor,class Diff>\nSums curve(ll l,ll r,Shape shape,const\
    \ Floor& floor_k,const Diff& diff) {\n    if(l>=r) return {};\n    if(r-l<9) {\n\
    \        Sums s;\n        for(ll x=l;x<r;++x) s+=col<M>(x,floor_k(x,Z(1)));\n\
    \        return s;\n    }\n    ll w=r-1-l, mid=l+w/2;\n    // Cheap rejection\
    \ before asking a sqrt oracle for a wide fixed-point value.\n    if(w>65536) {\n\
    \        Z a=floor_k(l,Z(1)), b=floor_k(r-1,Z(1)), c=floor_k(mid,Z(1));\n    \
    \    if(absz((c-a)*w-(b-a)*(mid-l))>2*Z(w)) {\n            ll split=std::midpoint(l,r);\n\
    \            return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);\n\
    \        }\n    }\n    Z k=Z(64)*w;\n    Z u=floor_k(l,k), v=floor_k(r-1,k), z=floor_k(mid,k);\n\
    \    Z a=v-u, b=u*w, d=k*w;\n    Z error=absz((z-u)*w-a*(mid-l));\n    // Midpoint\
    \ chord gap bounds the maximum gap by w/floor(w/2).\n    // The scaled samples\
    \ each have <1 error; padding by 12 is sufficient.\n    if(error>2*Z(w)) {\n \
    \       ll split=std::midpoint(l,r);\n        return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);\n\
    \    }\n    Z lo=b-12*Z(w), hi=b+12*Z(w);\n    Sums ans=line<M>(l,r,a,lo,d);\n\
    \    auto pref=[&](ll e) {\n        return line<false>(l,e,a,hi,d).count-line<false>(l,e,a,lo,d).count;\n\
    \    };\n    Z total=pref(r);\n    if(total==0) return ans;\n    auto at=[&](Z\
    \ id){return first(l,r,[&](ll x){return pref(x+1)>=id;});};\n    auto top=[&](ll\
    \ x){return fd(hi+a*(x-l),d);};\n    ll x0=at(1); Z y0=top(x0);\n    if(total==1)\
    \ {\n        if(floor_k(x0,Z(1))>=y0) ans+={1,M?Z(x0):Z(0),M?y0:Z(0)};\n     \
    \   return ans;\n    }\n    ll x1=at(total), n=static_cast<ll>(total);\n    ll\
    \ dx=(x1-x0)/(n-1); Z dy=(top(x1)-y0)/(n-1);\n    auto X=[&](ll i){return x0+i*dx;};\n\
    \    auto ok=[&](ll i){return floor_k(X(i),Z(1))>=y0+dy*i;};\n    auto add=[&](ll\
    \ i,ll j) {\n        Z len=j-i;\n        ans.count+=len;\n        if constexpr(M)\
    \ {\n            Z t=tri(j-1)-tri(i-1);\n            ans.sum_x+=len*x0+t*dx; ans.sum_y+=len*y0+t*dy;\n\
    \        }\n    };\n    bool cv=shape==Shape::convex;\n    if(ok(0)==!cv && ok(n-1)==!cv)\
    \ {\n        if(!cv) add(0,n);\n        return ans;\n    }\n    ll p=first(0,n-1,[&](ll\
    \ i){\n        int c=diff(X(i),X(i+1),dy);\n        return cv?c>=0:c<=0;\n   \
    \ });\n    auto inner=[&](ll i){return ok(i)!=cv;};\n    ll i=first(0,p,inner);\n\
    \    ll j=first(p,n,[&](ll t){return !inner(t);});\n    if(cv) { add(0,i); add(j,n);\
    \ }\n    else add(i,j);\n    return ans;\n}\n} // detail\ninline Z floor_div(Z\
    \ a,Z b) {\n    if(b==0) throw std::domain_error(\"lattice: zero divisor\");\n\
    \    return detail::fd(a,b);\n}\ninline int sign(Z a) {return detail::sg(a);}\n\
    inline Z isqrt(Z a) {return detail::isqrt(a);}\ntemplate<class Floor,class Diff>\n\
    Z convex_floor_sum(ll l,ll r,Shape shape,const Floor& floor_k,const Diff& diff)\
    \ {\n    detail::span_ok(l,r);\n    return detail::curve<false>(l,r,shape,floor_k,diff).count;\n\
    }\nnamespace fast {\ninline Z floor_sum(ll l,ll r,Z a,Z b,Z m) {\n    detail::span_ok(l,r);\n\
    \    if(m==0) throw std::domain_error(\"lattice: zero divisor\");\n    return\
    \ detail::line<false>(l,r,a,a*l+b,m).count;\n}\ninline Z quadratic_floor_sum(ll\
    \ l,ll r,Z a,Z b,Z c,Z m) {\n    using namespace detail;\n    if(m==0) throw std::domain_error(\"\
    lattice: zero divisor\");\n    if(a==0) return floor_sum(l,r,b,c,m);\n    auto\
    \ f=[&](ll x){return (a*x+b)*x+c;};\n    return convex_floor_sum(l,r,sg(a)==sg(m)?Shape::convex:Shape::concave,\n\
    \        [&](ll x,Z k){return fd(k*f(x),m);},\n        [&](ll x,ll y,Z dy){return\
    \ sg(f(y)-f(x)-dy*m)*sg(m);});\n}\n}\n} // lattice\n#include <map>\n#include <memory>\n\
    #include <functional>\n#include <unordered_map>\n\nnamespace lattice {\nstruct\
    \ Box {\n    ll xl,xr,yl,yr; // inclusive\n    Box(ll x0,ll x1,ll y0,ll y1):xl(x0),xr(x1),yl(y0),yr(y1){}\n\
    \    bool empty() const { return xl>xr || yl>yr; }\n    void check() const {\n\
    \        if(empty()) return;\n        if(xr==LLONG_MAX || yr==LLONG_MAX || yl==LLONG_MIN)\n\
    \            throw std::invalid_argument(\"lattice: no room for sentinel\");\n\
    \        detail::span_ok(xl,xr+1); detail::span_ok(yl,yr+1);\n    }\n};\nnamespace\
    \ detail {\n// Dense univariate coefficients in increasing order.\nstruct U {\n\
    \    std::vector<Z> c;\n    U()=default;\n    explicit U(Z t) { if(t!=0) c.push_back(t);\
    \ }\n    void trim() { while(!c.empty() && c.back()==0) c.pop_back(); }\n    int\
    \ deg() const { return int(c.size())-1; }\n    Z operator[](int i) const { return\
    \ i>deg()?Z(0):c[i]; }\n    Z eval(Z x) const {\n        Z r=0;\n        for(int\
    \ i=deg();i>=0;--i) r=r*x+c[i];\n        return r;\n    }\n    friend U operator+(U\
    \ a,const U& b) {\n        a.c.resize(std::max(a.c.size(),b.c.size()));\n    \
    \    for(int i=0;i<=b.deg();++i) a.c[i]+=b.c[i];\n        a.trim(); return a;\n\
    \    }\n    friend U operator-(U a) { for(Z& t:a.c)t=-t; return a; }\n    friend\
    \ U operator-(U a,const U& b) { return a+(-b); }\n    friend U operator*(const\
    \ U& a,const U& b) {\n        U r;\n        if(a.deg()<0 || b.deg()<0) return\
    \ r;\n        r.c.resize(a.deg()+b.deg()+1);\n        for(int i=0;i<=a.deg();++i)\
    \ for(int j=0;j<=b.deg();++j) r.c[i+j]+=a.c[i]*b.c[j];\n        return r;\n  \
    \  }\n    friend U operator*(U a,Z k) { for(auto& t:a.c)t*=k; a.trim(); return\
    \ a; }\n    U deriv() const {\n        U r;\n        for(int i=1;i<=deg();++i)\
    \ r.c.push_back(c[i]*i);\n        return r;\n    }\n    U delta() const {\n  \
    \      U r;\n        for(int i=deg();i>=0;--i) {\n            r.c.insert(r.c.begin(),Z(0));\n\
    \            for(int j=0;j<r.deg();++j) r.c[j]+=r.c[j+1];\n            r.c[0]+=c[i];\n\
    \        }\n        return r-*this;\n    }\n};\ninline void uniq(std::vector<ll>&\
    \ v) {\n    std::sort(v.begin(),v.end()); v.erase(std::unique(v.begin(),v.end()),v.end());\n\
    }\n// Isolate changes of sign on INTEGERS via forward differences, including tangencies.\n\
    inline void cuts(const U& p,ll l,ll r,std::vector<ll>& out) {\n    if(p.deg()<1\
    \ || r-l<2) return;\n    std::vector<ll> v{l,r-1};\n    if(p.deg()>1) cuts(p.delta(),l,r-1,v);\n\
    \    uniq(v);\n    for(size_t i=1;i<v.size();++i) {\n        ll a=v[i-1], b=v[i];\n\
    \        int s=sg(p.eval(a)), t=sg(p.eval(b));\n        if(s==t) continue;\n \
    \       int dir=t>s?1:-1;\n        ll u=first(a,b,[&](ll x){return sg(p.eval(x))!=s;});\n\
    \        out.push_back(u);\n        if(s*t<0 && p.eval(u)==0)\n            out.push_back(first(u,b,[&](ll\
    \ x){return sg(p.eval(x))==dir;}));\n    }\n}\nstruct Poly {\n    std::map<std::pair<int,int>,Z>\
    \ c;\n    Poly()=default;\n    explicit Poly(Z v,int i=0,int j=0) { if(v!=0) c[{i,j}]=v;\
    \ }\n    void add(int i,int j,Z v) {\n        auto k=std::pair{i,j};\n       \
    \ if((c[k]+=v)==0) c.erase(k);\n    }\n    bool constant() const { return c.empty()\
    \ || c.rbegin()->first==std::pair{0,0}; }\n    Z at(int i,int j) const { auto\
    \ it=c.find({i,j}); return it==c.end()?Z(0):it->second; }\n    bool linear() const\
    \ {\n        for(auto& [ij,v]:c) if(ij.first+ij.second>1) return false;\n    \
    \    return true;\n    }\n    bool supported() const {\n        for(auto& [ij,v]:c)\
    \ if(ij.second>1 && ij.first+ij.second>2) return false;\n        int d=0;\n  \
    \      for(auto& [ij,v]:c) d=std::max(d,ij.first+ij.second);\n        return d<=2\
    \ || at(0,2)==0;\n    }\n    friend Poly operator+(Poly a,const Poly& b) {\n \
    \       for(auto& [ij,v]:b.c) a.add(ij.first,ij.second,v);\n        return a;\n\
    \    }\n    friend Poly operator-(Poly a) { for(auto& [ij,v]:a.c) v=-v; return\
    \ a; }\n    friend Poly operator-(Poly a,const Poly& b) { return a+(-b); }\n \
    \   friend Poly operator*(const Poly& a,const Poly& b) {\n        Poly r;\n  \
    \      for(auto& [ij,u]:a.c) for(auto& [kl,v]:b.c)\n            r.add(ij.first+kl.first,ij.second+kl.second,u*v);\n\
    \        return r;\n    }\n    U coeff(int j) const {\n        U p;\n        for(auto&\
    \ [ij,v]:c) if(ij.second==j) {\n            p.c.resize(ij.first+1); p.c[ij.first]=v;\n\
    \        }\n        return p;\n    }\n    U column(ll x) const {\n        U p;\n\
    \        int d=-1;\n        for(auto& [ij,v]:c) d=std::max(d,ij.second);\n   \
    \     for(int j=0;j<=d;++j) p.c.push_back(coeff(j).eval(x));\n        p.trim();\
    \ return p;\n    }\n};\nstruct Oracle {\n    Shape shape;\n    std::function<Z(ll,Z)>\
    \ floor_k;\n    std::function<int(ll,ll,Z)> diff;\n};\nstruct Node {\n    using\
    \ Ptr=std::shared_ptr<const Node>;\n    char op;\n    Poly p;\n    Ptr a,b;\n\
    \    std::shared_ptr<const Oracle> oracle;\n    explicit Node(Poly v):op('p'),p(std::move(v)){}\n\
    \    explicit Node(Oracle f):op('p'),oracle(std::make_shared<Oracle>(std::move(f))){}\n\
    \    Node(char o,Ptr l,Ptr r):op(o),a(std::move(l)),b(std::move(r)){}\n};\n} //\
    \ detail\n\nstruct Region {\n    using Ptr=detail::Node::Ptr;\n    Ptr root;\n\
    \    explicit Region(Ptr n):root(std::move(n)){}\n    explicit Region(bool x):Region(std::make_shared<detail::Node>(detail::Poly(Z(!x)))){}\n\
    \    friend Region operator!(Region a) { return Region(std::make_shared<detail::Node>('!',a.root,nullptr));\
    \ }\n    friend Region operator&&(Region a,Region b) { return Region(std::make_shared<detail::Node>('&',a.root,b.root));\
    \ }\n    friend Region operator||(Region a,Region b) { return Region(std::make_shared<detail::Node>('|',a.root,b.root));\
    \ }\n    friend Region operator^(Region a,Region b) { return Region(std::make_shared<detail::Node>('^',a.root,b.root));\
    \ }\n    Region& operator&=(Region b) { return *this=*this&&b; }\n    Region&\
    \ operator|=(Region b) { return *this=*this||b; }\n};\ntemplate<class Floor,class\
    \ Diff>\nRegion below(Shape shape,Floor floor_k,Diff diff) {\n    return Region(std::make_shared<detail::Node>(\n\
    \        detail::Oracle{shape,std::move(floor_k),std::move(diff)}));\n}\nstruct\
    \ Expr {\n    using P=detail::Poly;\n    P p,q;\n    std::vector<P> holes;\n \
    \   template<class T> requires std::is_integral_v<T>\n    Expr(T v):p(Z(v)),q(Z(1)){}\n\
    \    Expr(Z v):p(v),q(Z(1)){}\n    Expr(P n,P d,std::vector<P> h={}):p(std::move(n)),q(std::move(d)),holes(std::move(h)){}\n\
    \    Expr merge(const Expr& b,P n,P d) const {\n        Expr r(std::move(n),std::move(d),holes);\n\
    \        r.holes.insert(r.holes.end(),b.holes.begin(),b.holes.end());\n      \
    \  return r;\n    }\n    friend Expr operator-(Expr a) { a.p=-a.p; return a; }\n\
    \    friend Expr operator+(const Expr& a,const Expr& b) {return a.merge(b,a.p*b.q+b.p*a.q,a.q*b.q);}\n\
    \    friend Expr operator-(const Expr& a,const Expr& b) {return a+(-b);}\n   \
    \ friend Expr operator*(const Expr& a,const Expr& b) {return a.merge(b,a.p*b.p,a.q*b.q);}\n\
    \    friend Expr operator/(const Expr& a,const Expr& b) {\n        auto r=a.merge(b,a.p*b.q,a.q*b.p);\n\
    \        if(!b.q.constant() || b.q.c.empty()) r.holes.push_back(b.q);\n      \
    \  return r;\n    }\n    static Region le(const P& p) {return Region(std::make_shared<detail::Node>(p));}\n\
    \    static Region nz(const P& p) {return !le(p)||!le(-p);}\n    Region compare(char\
    \ op) const {\n        auto test=[&](const P& n)->Region{\n            if(op=='<')\
    \ return !le(-n);\n            if(op=='=') return le(n)&&le(-n);\n           \
    \ if(op=='!') return nz(n);\n            return le(n);\n        };\n        Region\
    \ r(false);\n        if(q.constant()) {\n            int s=detail::sg(q.at(0,0));\n\
    \            if(!s) return r;\n            r=test(s>0?p:-p);\n        } else {\n\
    \            // q>0 and q<0 are separate, so q=0 never satisfies an atom.\n  \
    \          r=(!le(q)&&test(p))||(!le(-q)&&test(-p));\n        }\n        for(auto&\
    \ h:holes) r=r&&nz(h);\n        return r;\n    }\n    friend Region operator<=(const\
    \ Expr& a,const Expr& b) {return (a-b).compare('L');}\n    friend Region operator>=(const\
    \ Expr& a,const Expr& b) {return b<=a;}\n    friend Region operator<(const Expr&\
    \ a,const Expr& b) {return (a-b).compare('<');}\n    friend Region operator>(const\
    \ Expr& a,const Expr& b) {return b<a;}\n    friend Region operator==(const Expr&\
    \ a,const Expr& b) {return (a-b).compare('=');}\n    friend Region operator!=(const\
    \ Expr& a,const Expr& b) {return (a-b).compare('!');}\n};\ninline Expr X() {return\
    \ Expr(detail::Poly(1,1,0),detail::Poly(1));}\ninline Expr Y() {return Expr(detail::Poly(1,0,1),detail::Poly(1));}\n\
    inline Expr rat(Z a,Z b) {return Expr(a)/Expr(b);}\ninline Expr sq(const Expr&\
    \ a) {return a*a;}\ninline Expr pow(Expr a,unsigned n) {\n    Expr b(1);\n   \
    \ if(n==0) { b.holes=a.holes; b.holes.push_back(a.q); }\n    for(;n;n>>=1) { if(n&1)\
    \ b=b*a; if(n>1) a=a*a; }\n    return b;\n}\nnamespace detail {\nstruct Program\
    \ {\n    struct Op {char op; int a,b;};\n    std::vector<Poly> p;\n    std::vector<std::shared_ptr<const\
    \ Oracle>> oracle;\n    bool custom=false;\n    std::vector<Op> code;\n    std::vector<unsigned\
    \ char> val;\n    explicit Program(const Region& region) {\n        std::unordered_map<const\
    \ Node*,int> id;\n        std::vector<const Node*> stack{region.root.get()};\n\
    \        while(!stack.empty()) {\n            auto u=stack.back();\n         \
    \   if(id.contains(u)) { stack.pop_back(); continue; }\n            if(u->a &&\
    \ !id.contains(u->a.get())) { stack.push_back(u->a.get()); continue; }\n     \
    \       if(u->b && !id.contains(u->b.get())) { stack.push_back(u->b.get()); continue;\
    \ }\n            int a=u->a?id.at(u->a.get()):int(p.size()), b=u->b?id.at(u->b.get()):0;\n\
    \            if(u->op=='p') {\n                p.push_back(u->p); oracle.push_back(u->oracle);\n\
    \                if(u->oracle) custom=true;\n            }\n            id[u]=int(code.size());\
    \ code.push_back({u->op,a,b}); stack.pop_back();\n        }\n        val.resize(code.size());\n\
    \    }\n    bool eval(const std::vector<unsigned char>& x) {\n        int i=0;\n\
    \        for(auto [op,a,b]:code) {\n            bool z=op=='p'?x[a]:op=='!'?!val[a]:op=='&'?(val[a]&val[b]):\n\
    \                   op=='|'?(val[a]|val[b]):(val[a]^val[b]);\n            val[i++]=z;\n\
    \        }\n        return val.back();\n    }\n};\n} // detail\ninline bool contains(const\
    \ Region& f,ll x,ll y) {\n    detail::Program g(f);\n    std::vector<unsigned\
    \ char> v;\n    for(size_t i=0;i<g.p.size();++i)\n        v.push_back(g.oracle[i]?g.oracle[i]->floor_k(x,1)>=y:g.p[i].column(x).eval(y)<=0);\n\
    \    return g.eval(v);\n}\n} // lattice\n\nnamespace lattice::detail {\nstruct\
    \ Line {\n    Z a,b,d;\n    Z num(ll x) const { return a*x+b; }\n    int cmp(const\
    \ Line& h,ll x) const { return sg(num(x)*h.d-h.num(x)*d); }\n    int slope(const\
    \ Line& h) const { return sg(a*h.d-h.a*d); }\n    template<bool M> Sums sum(ll\
    \ l,ll r) const { return line<M>(l,r,a,num(l),d); }\n};\nstruct Lit { int id;\
    \ bool neg; };\nstruct Linear {\n    std::vector<Line> f;\n    std::vector<std::pair<Lit,Lit>>\
    \ clauses;\n    Box b;\n    bool units=true,complement=false;\n    explicit Linear(Box\
    \ box):b(box){}\n    bool compile(const Program& g) {\n        if(g.custom) return\
    \ false;\n        std::vector<char> flip;\n        for(auto& p:g.p) {\n      \
    \      if(!p.linear()) return false;\n            Z a=p.at(1,0),c=p.at(0,0),h=p.at(0,1);\n\
    \            flip.push_back(h<0);\n            if(h==0) {\n                //\
    \ On the box replace a vertical predicate by a steep graph.\n                Z\
    \ w=Z(b.yr)-b.yl+1;\n                f.push_back({-w*a,Z(b.yr)-w*c,1});\n    \
    \        } else f.push_back({-2*a*sg(h),(1-2*c)*sg(h),2*absz(h)});\n        }\n\
    \        int root=int(g.code.size())-1;\n        auto lit=[&](int i,bool neg)\
    \ {\n            while(g.code[i].op=='!') { neg=!neg; i=g.code[i].a; }\n     \
    \       auto [op,a,t]=g.code[i];\n            return op=='p'?Lit{a,bool(neg^flip[a])}:Lit{-1,false};\n\
    \        };\n        // First try CNF; also support pure unions via De Morgan.\n\
    \        for(int pass=0;pass<2;++pass) {\n            complement=pass==1; units=true;\
    \ clauses.clear();\n            std::vector<int> todo{root};\n            bool\
    \ ok=true;\n            while(!todo.empty()) {\n                int i=todo.back();\
    \ todo.pop_back();\n                auto [op,a,t]=g.code[i];\n               \
    \ if(op==(pass?'|':'&')) {todo.push_back(a);todo.push_back(t);continue;}\n   \
    \             Lit u=lit(i,complement),v=u;\n                if(!pass && op=='|')\
    \ { u=lit(a,false);v=lit(t,false); }\n                if(u.id<0 || v.id<0) { ok=false;break;\
    \ }\n                if(u.id==v.id && u.neg!=v.neg) continue;\n              \
    \  if(u.id!=v.id) units=false;\n                clauses.emplace_back(u,v);\n \
    \           }\n            if(ok) break;\n            if(pass) return false;\n\
    \        }\n        for(bool neg:{false,true}) {\n            Lit t{int(f.size()),neg};\n\
    \            f.push_back({0,neg?Z(b.yl)-1:Z(b.yr),1}); clauses.emplace_back(t,t);\n\
    \        }\n        return true;\n    }\n    using Piece=std::pair<ll,int>;\n\
    \    // Upper or lower envelope of affine functions on the integer domain.\n \
    \   std::vector<Piece> envelope(bool lower) const {\n        std::vector<int>\
    \ ids;\n        for(auto& [u,v]:clauses) if(u.neg==lower) ids.push_back(u.id);\n\
    \        int dir=lower?1:-1;\n        std::sort(ids.begin(),ids.end(),[&](int\
    \ i,int j) {\n            int s=f[i].slope(f[j]);\n            return s?dir*s<0:dir*f[i].cmp(f[j],b.xl)>0;\n\
    \        });\n        std::vector<Piece> hull;\n        for(int i:ids) {\n   \
    \         ll x=b.xl;\n            while(!hull.empty()) {\n                auto\
    \ [l,j]=hull.back();\n                if(f[i].slope(f[j])==0) {x=b.xr+1;break;}\n\
    \                x=first(l,b.xr+1,[&](ll t){return dir*f[i].cmp(f[j],t)>=0;});\n\
    \                if(x>l) break;\n                hull.pop_back();\n          \
    \  }\n            if(x<=b.xr) hull.emplace_back(x,i);\n        }\n        hull.emplace_back(b.xr+1,-1);\n\
    \        return hull;\n    }\n    template<bool M> Sums intersection() const {\n\
    \        auto lo=envelope(true), hi=envelope(false);\n        Sums ans;\n    \
    \    size_t i=0,j=0;\n        while(i+1<lo.size() && j+1<hi.size()) {\n      \
    \      ll l=std::max(lo[i].first,hi[j].first);\n            ll r=std::min(lo[i+1].first,hi[j+1].first);\n\
    \            auto& u=f[hi[j].second]; auto& v=f[lo[i].second];\n            if(lo[i+1].first==r)\
    \ ++i;\n            if(hi[j+1].first==r) ++j;\n            if(u.slope(v)>0) l=first(l,r,[&](ll\
    \ x){return u.cmp(v,x)>0;});\n            else r=first(l,r,[&](ll x){return u.cmp(v,x)<=0;});\n\
    \            if(l<r) ans+=u.sum<M>(l,r)-v.sum<M>(l,r);\n        }\n        return\
    \ ans;\n    }\n    template<bool M> Sums cnf() const {\n        int n=int(f.size());\n\
    \        std::vector<int> ord(n),pos(n);\n        std::iota(ord.begin(),ord.end(),0);\n\
    \        auto less=[&](int i,int j,ll x) {\n            int s=f[i].cmp(f[j],x);\n\
    \            return s?s<0:i<j;\n        };\n        std::sort(ord.begin(),ord.end(),[&](int\
    \ i,int j){return less(i,j,b.xl);});\n        for(int i=0;i<n;++i) pos[ord[i]]=i;\n\
    \        std::vector<ll> bad(n+2);\n        std::map<std::pair<int,int>,ll> cross;\n\
    \        for(auto [u,v]:clauses) {\n            int l=0,r=n+1;\n            for(auto\
    \ t:{u,v}) {\n                if(t.neg) r=std::min(r,pos[t.id]+1);\n         \
    \       else l=std::max(l,pos[t.id]+1);\n            }\n            if(l<r) {++bad[l];--bad[r];}\n\
    \            if(u.id!=v.id) cross[std::minmax(u.id,v.id)]+=u.neg==v.neg?1:-1;\n\
    \        }\n        std::partial_sum(bad.begin(),bad.end(),bad.begin());\n   \
    \     struct Event {ll x;int id;};\n        std::vector<Event> ev;\n        for(int\
    \ i=0;i<n;++i) for(int j=i+1;j<n;++j) {\n            int u=ord[i],v=ord[j];\n\
    \            if(less(v,u,b.xr)) {\n                ll x=first(b.xl,b.xr,[&](ll\
    \ t){return less(v,u,t);});\n                ev.push_back({x,v});\n          \
    \  }\n        }\n        std::sort(ev.begin(),ev.end(),[](auto u,auto v){return\
    \ u.x<v.x;});\n        Sums ans;\n        std::vector<ll> start(n,b.xl);\n   \
    \     auto flush=[&](int k,ll x){\n            int id=ord[k],sgn=(bad[k]==0)-(bad[k+1]==0);\n\
    \            if(sgn && start[id]<x) {\n                auto z=f[id].sum<M>(start[id],x);\n\
    \                ans+=sgn>0?z:-z;\n            }\n            start[id]=x;\n \
    \       };\n        for(size_t i=0,j;i<ev.size();i=j) {\n            ll x=ev[i].x;\n\
    \            for(j=i+1;j<ev.size() && ev[j].x==x;++j) {}\n            // Stable\
    \ insertion by old rank resolves all swaps in the same column.\n            std::sort(ev.begin()+i,ev.begin()+j,[&](auto\
    \ u,auto v){return pos[u.id]<pos[v.id];});\n            for(size_t t=i;t<j;++t)\
    \ {\n                int v=ev[t].id,k=pos[v];\n                while(k && less(v,ord[k-1],x))\
    \ {\n                    int u=ord[k-1];\n                    flush(k-1,x);flush(k,x);\n\
    \                    auto it=cross.find(std::minmax(u,v));\n                 \
    \   ll coef=it==cross.end()?0:it->second;\n                    bad[k]=bad[k-1]+bad[k+1]-bad[k]-coef;\n\
    \                    std::swap(ord[k],ord[k-1]); pos[u]=k;pos[v]=--k;\n      \
    \          }\n            }\n        }\n        for(int k=0;k<n;++k) flush(k,b.xr+1);\n\
    \        return ans;\n    }\n    template<bool M> Sums solve() const {\n     \
    \   auto z=units?intersection<M>():cnf<M>();\n        if(!complement) return z;\n\
    \        return line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1)-z;\n\
    \    }\n};\n} // lattice::detail\n// eezCPLibrary add-on: exact lattice counting\
    \ for Boolean regions.\n\nnamespace lattice {\nnamespace detail {\n// Sum integer\
    \ polynomial values by the Newton forward formula.\ninline Z poly_sum(U p,ll l,ll\
    \ r) {\n    Z n=Z(r)-l,choose=1,ans=0;\n    for(int i=1;p.deg()>=0 && i<=n;++i)\
    \ {\n        Z a=n-i+1,g=gcdz(a,i);\n        choose=choose/(Z(i)/g)*(a/g);\n \
    \       ans+=choose*p.eval(l);\n        p=p.delta();\n    }\n    return ans;\n\
    }\n// sign(a+b*sqrt(d)+c*sqrt(e)). Square only after checking signs.\ninline int\
    \ one(Z a,Z b,Z d) {\n    if(d==0 || b==0) return sg(a);\n    if(a==0 || sg(a)==sg(b))\
    \ return sg(b);\n    return sg(a)*sg(a*a-b*b*d);\n}\ninline int two(Z a,Z b,Z\
    \ d,Z c,Z e) {\n    if(c==0 || e==0) return one(a,b,d);\n    if(b==0 || d==0)\
    \ return one(a,c,e);\n    if(d==e) return one(a,b+c,d);\n    if(a==0) return sg(b)==sg(c)?sg(b):sg(b)*sg(b*b*d-c*c*e);\n\
    \    int s=one(a,b,d);\n    if(!s || s==sg(c)) return sg(c);\n    return s*one(a*a+b*b*d-c*c*e,2*a*b,d);\n\
    }\nstruct Arc {\n    // (p + s*sqrt(d))/q.  q>0 for radical arcs.\n    U p,q,d,bend;\n\
    \    int s,id;\n    Arc(U a,U b,int index,U rad=U(),int sign=0)\n        :p(std::move(a)),q(std::move(b)),d(std::move(rad)),s(sign),id(index)\
    \ {\n        if(s) bend=(d*d.deriv().deriv()*2-d.deriv()*d.deriv())*s;\n     \
    \   else {\n            // Numerator of f(x+2)-2f(x+1)+f(x), valid even when\n\
    \            // a rational function has two poles between adjacent columns.\n\
    \            U p1=p+p.delta(),q1=q+q.delta();\n            U p2=p1+p1.delta(),q2=q1+q1.delta();\n\
    \            bend=p2*q1*q-p1*q*q2*2+p*q1*q2;\n        }\n    }\n    Z scaled(ll\
    \ x,Z k) const {\n        Z a=p.eval(x), b=q.eval(x);\n        if(!s) return fd(k*a,b);\n\
    \        Z g=gcdz(k,b);\n        k=k/g; b=b/g;\n        Z t=d.eval(x)*k*k, z=detail::isqrt(t);\n\
    \        if(s<0) z=-z-(z*z!=t);\n        return fd(k*a+z,b);\n    }\n    int cmp(ll\
    \ x,const Arc& v,ll y,Z shift=0) const {\n        Z u=q.eval(x),w=v.q.eval(y);\n\
    \        Z a=p.eval(x)*w-v.p.eval(y)*u-shift*u*w;\n        return sg(u)*sg(w)*two(a,s*w,d.eval(x),-v.s*u,v.d.eval(y));\n\
    \    }\n    template<bool M> Sums sum(ll l,ll r) const {\n        if(!s && p.deg()<=1\
    \ && q.deg()==0)\n            return line<M>(l,r,p[1],p.eval(l),q[0]);\n     \
    \   if(!s && q.deg()==0) {\n            U a=p;\n            bool integral=true;\n\
    \            for(int i=2;i<=p.deg();++i) {\n                integral&=p[i]%q[0]==0;\n\
    \                a.c[i]=p[i]/q[0];\n            }\n            if(integral) {\n\
    \                if constexpr(!M) {\n                    a.c[0]=a.c[1]=0;\n  \
    \                  auto t=line<false>(l,r,p[1],p[0]+p[1]*l,q[0]);\n          \
    \          t.count+=poly_sum(a,l,r); return t;\n                } else if(p[1]%q[0]==0)\
    \ {\n                    a.c[0]=fd(p[0],q[0]); a.c[1]=p[1]/q[0];\n           \
    \         U x; x.c={0,1};\n                    return {poly_sum(a,l,r),poly_sum(a*x,l,r),poly_sum(a*(a+U(1)),l,r)/2};\n\
    \                }\n            }\n        }\n        int cur=sg(bend.eval(l))*sg(q.eval(l));\n\
    \        return curve<M>(l,r,cur>=0?Shape::convex:Shape::concave,\n          \
    \  [&](ll x,Z k){return scaled(x,k);},\n            [&](ll x,ll y,Z dy){return\
    \ cmp(y,*this,x,dy);});\n    }\n};\n// Cut wherever a sign used by the radical\
    \ comparison can change.\n// Extra cuts are harmless; this works also for coincident\
    \ components.\ninline void crossing(const Arc& u,const Arc& v,ll l,ll r,std::vector<ll>&\
    \ ev) {\n    U a=u.p*v.q-v.p*u.q;\n    cuts(a,l,r,ev);\n    if(!u.s && !v.s) return;\n\
    \    U b=v.q*u.s,c=u.q*(-v.s);\n    U h=b*b*u.d, k=c*c*v.d;\n    if(!v.s) { cuts(a*a-h,l,r,ev);\
    \ return; }\n    if(!u.s) { cuts(a*a-k,l,r,ev); return; }\n    if(a.deg()<0) {\
    \ cuts(h-k,l,r,ev); return; }\n    if((u.d-v.d).deg()<0) {\n        cuts(b+c,l,r,ev);\
    \ cuts(a*a-(b+c)*(b+c)*u.d,l,r,ev); return;\n    }\n    U aa=a*a, z=aa+h-k;\n\
    \    cuts(aa-h,l,r,ev); cuts(z,l,r,ev);\n    cuts(z*z-aa*h*4,l,r,ev);\n}\ntemplate<bool\
    \ M> Sums columns(Program& g,Box b) {\n    Sums ans;\n    std::vector<unsigned\
    \ char> v(g.p.size());\n    for(ll x=b.xl;x<=b.xr;++x) {\n        std::vector<U>\
    \ p;\n        std::vector<ll> e{b.yl,b.yr+1};\n        for(size_t i=0;i<g.p.size();++i)\
    \ {\n            if(g.oracle[i]) {\n                U u(-g.oracle[i]->floor_k(x,1));\
    \ u.c.resize(2); u.c[1]=1;\n                p.push_back(std::move(u));\n     \
    \       } else p.push_back(g.p[i].column(x));\n            cuts(p.back(),b.yl,b.yr+1,e);\n\
    \        }\n        uniq(e);\n        for(size_t i=1;i<e.size();++i) {\n     \
    \       for(size_t j=0;j<p.size();++j) v[j]=p[j].eval(e[i-1])<=0;\n          \
    \  if(g.eval(v)) ans+=col<M>(x,e[i]-1)-col<M>(x,e[i-1]-1);\n        }\n    }\n\
    \    return ans;\n}\ntemplate<bool M> Sums sweep(Program& g,Box b) {\n    ll l=b.xl,r=b.xr+1;\n\
    \    std::vector<ll> ev{l,r};\n    std::vector<Arc> arcs;\n    struct Init {Z\
    \ a; U b,c;};\n    std::vector<Init> base;\n    // For integers, P<=0 iff 2P-1<0.\
    \ No lattice point lies on a root.\n    for(int i=0;i<int(g.p.size());++i) {\n\
    \        auto& f=g.p[i];\n        Z a=2*f.at(0,2);\n        U h=f.coeff(1)*2,k=f.coeff(0)*2-U(1);\n\
    \        base.push_back({a,h,k});\n        if(a==0) {\n            cuts(h,l,r,ev);\
    \ cuts(k,l,r,ev);\n            if(h.deg()>=0) arcs.emplace_back(-k,h,i);\n   \
    \     } else {\n            U d=h*h-k*(4*a); cuts(d,l,r,ev); cuts(d.deriv(),l,r,ev);\n\
    \            for(int s:{-1,1}) arcs.emplace_back(h*(-sg(a)),U(2*absz(a)),i,d,s);\n\
    \        }\n    }\n    int bot=int(arcs.size()),top=bot+1;\n    arcs.emplace_back(U(2*Z(b.yl)-1),U(2),-1);\n\
    \    arcs.emplace_back(U(2*Z(b.yr)+1),U(2),-1);\n    int n=int(arcs.size());\n\
    \    for(int i=0;i<n;++i) {\n        cuts(arcs[i].bend,l,r,ev);\n        for(int\
    \ j=0;j<i;++j) crossing(arcs[i],arcs[j],l,r,ev);\n    }\n    uniq(ev);\n    Sums\
    \ ans;\n    std::vector<ll> start(n,l);\n    std::vector<int> old(n),now(n),ord,shape(n);\n\
    \    std::vector<unsigned char> v(base.size());\n    auto flush=[&](int i,ll x)\
    \ {\n        if(old[i] && start[i]<x) {\n            Sums z=arcs[i].template sum<M>(start[i],x);\n\
    \            ans+=old[i]>0?z:-z;\n        }\n        start[i]=x;\n    };\n   \
    \ for(size_t j=1;j<ev.size();++j) {\n        ll x=ev[j-1];\n        for(size_t\
    \ i=0;i<base.size();++i) {\n            auto& t=base[i]; int bsg=sg(t.b.eval(x));\n\
    \            v[i]=t.a!=0?t.a<0:bsg!=0?bsg>0:t.c.eval(x)<0;\n        }\n      \
    \  ord.clear();\n        for(int i=0;i<n;++i)\n            if(arcs[i].q.eval(x)!=0\
    \ && (!arcs[i].s || arcs[i].d.eval(x)>=0)) ord.push_back(i);\n        std::sort(ord.begin(),ord.end(),[&](int\
    \ i,int k){return arcs[i].cmp(x,arcs[k],x)<0;});\n        std::fill(now.begin(),now.end(),0);\n\
    \        int prev=-1;\n        for(int i:ord) {\n            if(prev!=-1 && g.eval(v))\
    \ { ++now[i]; --now[prev]; }\n            if(i==top) break;\n            if(i!=bot)\
    \ v[arcs[i].id]^=1;\n            if(i==bot || prev!=-1) prev=i;\n        }\n \
    \       for(int i=0;i<n;++i) {\n            const auto& a=arcs[i];\n         \
    \   // Do not merge across a pole, curvature change, or missing branch.\n    \
    \        int t=sg(a.q.eval(x))*(2+sg(a.bend.eval(x)));\n            if(a.s) t+=10*sg(a.d.deriv().eval(x));\n\
    \            if(old[i]!=now[i] || shape[i]!=t) flush(i,x);\n            old[i]=now[i];\
    \ shape[i]=t;\n        }\n    }\n    for(int i=0;i<n;++i) flush(i,r);\n    return\
    \ ans;\n}\n} // detail\n\nenum class Engine { automatic, curves, columns };\n\
    namespace detail {\n// One arbitrary convex/concave threshold (possibly negated).\
    \ Split at its\n// extremum, then at both box boundaries on each monotone part.\n\
    template<bool M> Sums single_oracle(Program& g,Box b) {\n    const auto& f=*g.oracle[0];\n\
    \    bool cv=f.shape==Shape::convex;\n    ll pivot=first(b.xl,b.xr,[&](ll x){\n\
    \        int s=f.diff(x,x+1,0);\n        return cv?s>=0:s<=0;\n    });\n    auto\
    \ whole=line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1);\n  \
    \  bool left=g.eval({0}), right=g.eval({1});\n    if(left==right) return left?whole:Sums{};\n\
    \    Sums ans;\n    auto part=[&](ll l,ll r,bool up) {\n        if(l==r) return;\n\
    \        std::vector<ll> ev{l,r};\n        for(ll h:{b.yl,b.yr}) ev.push_back(first(l,r,[&](ll\
    \ x){\n            return (f.floor_k(x,1)>=h)==up;\n        }));\n        uniq(ev);\n\
    \        for(size_t i=1;i<ev.size();++i) {\n            ll a=ev[i-1],z=ev[i];\n\
    \            Z h=f.floor_k(a,1);\n            if(h<b.yl) continue;\n         \
    \   auto s=h>=b.yr?line<M>(a,z,0,b.yr,1):curve<M>(a,z,f.shape,f.floor_k,f.diff);\n\
    \            ans+=s-line<M>(a,z,0,Z(b.yl)-1,1);\n        }\n    };\n    part(b.xl,pivot,!cv);\
    \ part(pivot,b.xr+1,cv);\n    return right?ans:whole-ans;\n}\ntemplate<bool M>\
    \ Sums solve(const Region& f,Box b,Engine mode) {\n    if(b.empty()) return {};\n\
    \    b.check();\n    Program g(f);\n    if(g.custom && g.p.size()==1 && mode!=Engine::columns)\
    \ return single_oracle<M>(g,b);\n    if(mode==Engine::automatic) {\n        Linear\
    \ lin(b);\n        if(lin.compile(g)) return lin.solve<M>();\n    }\n    bool\
    \ ok=!g.custom;\n    for(auto& t:g.p) ok&=t.supported();\n    if(!g.custom &&\
    \ !ok && mode!=Engine::columns) {\n        auto rev=g.p;\n        bool supported=true;\n\
    \        for(auto& t:rev) {\n            Poly s;\n            for(auto& [ij,v]:t.c)\
    \ s.add(ij.second,ij.first,v);\n            t=std::move(s);\n            supported&=t.supported();\n\
    \        }\n        if(supported || (mode==Engine::automatic && b.yr-b.yl<b.xr-b.xl))\
    \ {\n            Box bt(b.yl,b.yr,b.xl,b.xr);\n            if(bt.yl!=LLONG_MIN)\
    \ {\n                g.p=std::move(rev);\n                auto z=supported?sweep<M>(g,bt):columns<M>(g,bt);\n\
    \                std::swap(z.sum_x,z.sum_y);\n                return z;\n    \
    \        }\n        }\n    }\n    if(mode==Engine::curves && !ok) throw std::invalid_argument(\"\
    lattice: unsupported implicit degree\");\n    if(!ok || mode==Engine::columns)\
    \ return columns<M>(g,b);\n    return sweep<M>(g,b);\n}\n} // detail\ninline Sums\
    \ sum_points(const Region& f,Box b,Engine mode=Engine::automatic) {\n    return\
    \ detail::solve<true>(f,b,mode);\n}\ninline Z count_points(const Region& f,Box\
    \ b,Engine mode=Engine::automatic) {\n    return detail::solve<false>(f,b,mode).count;\n\
    }\nnamespace fast {\ninline Z count_2cnf(const Region& f,Box b) {\n    if(b.empty())\
    \ return 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f)))\
    \ throw std::invalid_argument(\"expected linear 2-CNF\");\n    return lin.solve<false>().count;\n\
    }\ninline Z count_halfplanes(const Region& f,Box b) {\n    if(b.empty()) return\
    \ 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f))\
    \ || !lin.units || lin.complement)\n        throw std::invalid_argument(\"expected\
    \ intersection of half-planes\");\n    return lin.solve<false>().count;\n}\n}\n\
    } // lattice\n"
  dependsOn: []
  isVerificationFile: false
  path: geometry/lattice.hpp
  requiredBy:
  - tests/lattice.cpp
  timestamp: '2026-12-14 18:40:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: geometry/lattice.hpp
layout: document
title: "\u683C\u5B50\u70B9\u306E\u6570\u3048\u4E0A\u3052"
---

有限の長方形内で、論理式を満たす整数点の個数と座標和を求める。判定は整数演算のみで、浮動小数点による境界の丸め誤差はない。

## 使い方

```cpp
#include <iostream>
#include "geometry/lattice.hpp"

int main() {
    using namespace lattice;
    const auto x = X(), y = Y();
    const auto disk = sq(x) + sq(y) <= 25;
    const auto hole = sq(x - 1) + 4 * sq(y) <= 4;
    const auto region = disk && !hole;

    const Box box{-5, 5, -5, 5}; // x_min, x_max, y_min, y_max（両端を含む）
    const Z n = count_points(region, box);
    const auto s = sum_points(region, box);
    std::cout << str(n) << ' ' << str(s.sum_x) << ' ' << str(s.sum_y) << '\n';
}
```

- `count_points(region, box)` は個数だけ、`sum_points(region, box)` は `{count, sum_x, sum_y}` を返す。
- `contains(region, x, y)` は一点の所属判定。
- `X()`、`Y()` から、整数定数との四則演算、`sq(t)`、`pow(t, n)` で式を作る。`rat(p, q)` は正確な有理定数。`1/2` と書くと C++ が先に整数除算するため、`rat(1, 2)` を使う。
- 比較演算は `< <= > >= == !=`。比較結果を `&&`（積）、`||`（和）、`!`（補集合）、`^`（対称差）で合成できる。C++ の短絡評価ではなく、両側から条件式を構築する。
- 分母が 0 の点ではその**比較条件が偽**になる。否定するとその点も真になる。`!(y <= 1/x)` と `y > 1/x` は `x=0` で異なる。

### 領域の宣言例

```cpp
const auto ellipse   = 4 * sq(x) + 9 * sq(y) <= 36;
const auto parabola  = y >= sq(x) - 3;
const auto hyperbola = sq(y) - sq(x) >= 1;
const auto rational  = (x != 1) && (y <= (x + 2) / (x - 1));
const auto linear2   = (y <= 2*x + 1 || x < 0) && (y >= x || !(y <= 0));
const auto region    = (ellipse && !parabola) || (hyperbola && rational);
```

## 計算方法と使い分け

| 入力 | 自動選択する処理 | 計算量の目安 |
| --- | --- | --- |
| 半平面の共通部分 | 上下の直線包絡線と Euclid 型 floor sum | 条件数 $N$ に対しソート $O(N\log N)$、包絡線の切替ごとに整数二分探索と floor sum |
| 線形述語の 2-CNF | 直線の上下関係が変わる位置をイベントとして処理 | 直線の組を列挙するので最大 $O(N^2)$ イベント。交点探索・ソート・区間の floor sum が別途かかる。純粋な和集合も扱える |
| 円・楕円・放物線・双曲線など | 比較を整数多項式に直し、根の上下関係が不変な区間をまとめて走査 | 境界曲線の本数・次数・交点数と、各区間内での曲線の分割数に依存する |
| その他の多項式・有理式や複数のコールバック条件 | 座標を一列ずつ走査し、列内の符号が変わる位置を探索 | 式のサイズ・次数が一定でも、走査方向の列数に比例する。各列で全格子点を列挙するわけではない |

`Engine::automatic` が既定。`Engine::curves` は曲線処理を指定し、対応しない形は例外にする。`Engine::columns` は列ごとの処理を指定でき、比較検証にも便利。曲線処理が扱えるのは、各比較を展開した後で、全次数 2 以下または掃引軸に直交する変数について一次の形。必要に応じて x/y を交換する。有理式は分母の符号も条件にするため、曲線処理を使えるかは展開後の形で決まる。

`fast::count_halfplanes` は半平面の共通部分専用。`fast::count_2cnf` は線形述語の積（各節はリテラル1〜2個）や純粋な和集合専用。任意の論理式を自動で 2-CNF に変形する API ではない。

## 一般の凸・凹関数

`below(shape, floor_k, diff)` は `y <= f(x)` を表す。区間全体で凸または凹と分かっている関数について、以下の**正確な**コールバックを渡す。

- `floor_k(x, k)` は正整数 `k` に対する $\lfloor k f(x)\rfloor$。
- `diff(x, y, dy)` は $f(y)-f(x)-dy$ の符号（−1・0・1）。ここでの `x, y` はともに関数の引数。

```cpp
// f(x) = (x^2 + 1)/3
const auto f = [](ll x) { return Z(x) * x + 1; };
const auto region = below(Shape::convex,
    [f](ll x, Z k) { return floor_div(k * f(x), 3); },
    [f](ll x, ll y, Z dy) { return sign(f(y) - f(x) - 3 * dy); });
const auto n = count_points(region, {-100, 100, 0, 100});
```

単独のコールバック条件（またはその否定）は曲線としてまとめて処理できる。他の述語と混ぜると通常は列走査。高速化を試みるが、任意の凸関数で座標幅に対する劣線形時間を保証するわけではない。

ボックスを使わず floor sum を直接計算する場合は `fast::floor_sum(l,r,a,b,m)`、`fast::quadratic_floor_sum(l,r,a,b,c,m)`、`convex_floor_sum(l,r,shape,floor_k,diff)`。こちらの区間は **半開** `[l,r)`。一次の場合は Euclid 型で $O(\log |m|)$（多倍長の演算コストを除く）。

## 整数範囲・ビルド

- GCC/Clang の C++20、AVX2 不要。`daily/` や他のヘッダに依存しない。
- 座標は `long long`。空の `Box` は 0。非空の場合、x/y の上端に `LLONG_MAX`、y の下端に `LLONG_MIN` は指定できず、各軸の幅は `LLONG_MAX` 以下。
- 既定の `Z` は検査付き符号付き128ビット整数。最終結果が収まっても、途中の積や累乗があふれると `std::overflow_error` になる。
- より大きい中間値は、インクルード前に `EEZ_LATTICE_BIGINT` を定義して Boost.Multiprecision を使う。複数の翻訳単位で使う場合は定義をそろえる。出力の `str(z)` はどちらのモードでも同じ。
