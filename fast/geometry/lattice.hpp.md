---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: geometry/lattice.hpp
    title: geometry/lattice.hpp
  - icon: ':warning:'
    path: tests/lattice.cpp
    title: tests/lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/lattice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/lattice.hpp
  bundledCode: "#line 2 \"fast/geometry/lattice.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/lattice.hpp.html\n\
    // C++20, GCC/Clang. All entry points are in namespace lattice.\n// Totals on\
    \ [l,r): floor_sum(l,r,a,b,m), floor_sum(l,r,expr),\n// sqrt_floor_sum(l,r,D),\
    \ quadratic_floor_sum(l,r,a,b,c,m), convex_floor_sum.\n// Closed box: count_points(region,box),\
    \ sum_points(region,box), contains.\n// Example: auto x=X(), y=Y(); auto region=(y<=sqrt_expr(2)*x)&&(x>0);\n\
    // See docs/geometry/lattice.md for the API, exactness and numeric limits.\n#include\
    \ <algorithm>\n#include <array>\n#include <climits>\n#include <ostream>\n#include\
    \ <cstdint>\n#include <compare>\n#include <limits>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <string>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#ifdef EEZ_LATTICE_BIGINT\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #endif\n\nnamespace lattice {\nusing ll = long long;\n#ifdef EEZ_LATTICE_BIGINT\n\
    using Z = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                       boost::multiprecision::et_off>;\ninline\
    \ std::string str(const Z& a) { return a.str(); }\n#else\n// Two's complement.\
    \ Values that fit in signed 128 bits use native arithmetic;\n// only overflowing\
    \ operations or wide operands enter the checked limb code.\nstruct Z {\n    using\
    \ I = __int128_t;\n    using U = __uint128_t;\n    using W = std::uint64_t;\n\
    \    static constexpr U top=U(1)<<127;\n    U lo=0,hi=0;\n\n    constexpr Z()=default;\n\
    \    template<class T> requires (std::is_integral_v<T> || std::is_same_v<T,I>\
    \ || std::is_same_v<T,U>)\n    constexpr Z(T x):lo(U(x)),hi(0) {\n        if constexpr(std::is_signed_v<T>\
    \ || std::is_same_v<T,I>) hi=U(I(x)>>127);\n    }\n    constexpr bool fits128()\
    \ const {return hi==U(I(lo)>>127);}\n    constexpr bool negative() const {return\
    \ I(hi)<0;}\n    explicit operator ll() const {\n        if(!fits128() || I(lo)<LLONG_MIN\
    \ || I(lo)>LLONG_MAX)\n            throw std::overflow_error(\"lattice: long long\
    \ conversion\");\n        return ll(lo);\n    }\n    friend bool operator==(Z,Z)=default;\n\
    \    friend auto operator<=>(Z a,Z b) {\n        if(a.hi!=b.hi) return I(a.hi)<=>I(b.hi);\n\
    \        return a.lo<=>b.lo;\n    }\nprivate:\n    [[noreturn]] static void fail()\
    \ {throw std::overflow_error(\"lattice: signed 256-bit overflow, use EEZ_LATTICE_BIGINT\"\
    );}\n    constexpr Z(U l,U h):lo(l),hi(h){}\n    constexpr Z negbits() const {return\
    \ Z(-lo,~hi+(lo==0));}\n    constexpr Z mag() const {return negative()?negbits():*this;}\n\
    \    static Z signed_mag(Z t,bool neg) {\n        if(t.hi>=top && !(neg && t.hi==top\
    \ && t.lo==0)) fail();\n        return neg?t.negbits():t;\n    }\n    static U\
    \ upper(U x,U y) {\n        U a=W(x), b=x>>64, c=W(y), d=y>>64;\n        U t=b*c+(a*c>>64);\n\
    \        return b*d+(t>>64)+((a*d+W(t))>>64);\n    }\n    [[gnu::noinline]] static\
    \ Z mulwide(Z x,Z y) {\n        Z a=x.mag(), b=y.mag();\n        if(a.hi && b.hi)\
    \ fail();\n        U hi=upper(a.lo,b.lo), t;\n        if((a.hi || b.hi) &&\n \
    \          (__builtin_mul_overflow(a.hi?a.hi:b.hi,a.hi?b.lo:a.lo,&t) ||\n    \
    \        __builtin_add_overflow(hi,t,&hi))) fail();\n        return signed_mag(Z(a.lo*b.lo,hi),x.negative()!=y.negative());\n\
    \    }\n    static int bits128(U x) {\n        if(W(x>>64)) return 128-__builtin_clzll(W(x>>64));\n\
    \        return x?64-__builtin_clzll(W(x)):0;\n    }\n    // Unsigned long division.\
    \ Normalize once, then shift a limb pair.\n    [[gnu::noinline]] static Z divwide(Z\
    \ x,Z y,Z& rem) {\n        Z a=x.mag(), b=y.mag(), q;\n        if(b.hi==0 && b.lo<=UINT64_MAX)\
    \ {\n            U d=b.lo, t=(a.hi%d<<64)|(a.lo>>64);\n            U u=(t%d<<64)|W(a.lo);\n\
    \            q=Z((t/d<<64)|(u/d),a.hi/d);\n            a=Z(u%d);\n        } else\
    \ {\n            int s=a.bits()-b.bits();\n            if(s>=128) b=Z(0,b.lo<<(s-128));\n\
    \            else if(s>0) b=Z(b.lo<<s,(b.hi<<s)|(b.lo>>(128-s)));\n          \
    \  for(;s>=0;--s) {\n                bool ge=a.hi>b.hi || (a.hi==b.hi && a.lo>=b.lo);\n\
    \                if(ge) a=Z(a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo));\n              \
    \  q=Z((q.lo<<1)|ge,(q.hi<<1)|(q.lo>>127));\n                b=Z((b.lo>>1)|(b.hi<<127),b.hi>>1);\n\
    \            }\n        }\n        rem=x.negative()?a.negbits():a;\n        return\
    \ signed_mag(q,x.negative()!=y.negative());\n    }\npublic:\n    int bits() const\
    \ {return hi?128+bits128(hi):bits128(lo);}\n    friend Z operator+(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_add_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        U l=a.lo+b.lo,h=a.hi+b.hi+(l<a.lo);\n        if(((h^a.hi)&(h^b.hi))&top)\
    \ fail();\n        return Z(l,h);\n    }\n    friend Z operator-(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_sub_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        U l=a.lo-b.lo,h=a.hi-b.hi-(a.lo<b.lo);\n        if(((h^a.hi)&(a.hi^b.hi))&top)\
    \ fail();\n        return Z(l,h);\n    }\n    friend Z operator*(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_mul_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        return mulwide(a,b);\n    }\n    friend Z operator-(Z a)\
    \ {\n        if(a.hi==top && a.lo==0) fail();\n        return a.negbits();\n \
    \   }\n    static Z divmod(Z a,Z b,Z& rem) {\n        if(b==0) throw std::domain_error(\"\
    lattice: zero divisor\");\n        if(a.fits128() && b.fits128() && !(a.lo==top\
    \ && I(b.lo)==-1)) {\n            I x=I(a.lo), y=I(b.lo);\n            rem=x%y;\n\
    \            return x/y;\n        }\n        return divwide(a,b,rem);\n    }\n\
    \    friend Z operator/(Z a,Z b) {Z rem; return divmod(a,b,rem);}\n    friend\
    \ Z operator%(Z a,Z b) {Z rem; divmod(a,b,rem); return rem;}\n    Z& operator+=(Z\
    \ x) {return *this=*this+x;}\n    Z& operator-=(Z x) {return *this=*this-x;}\n\
    \    Z& operator*=(Z x) {return *this=*this*x;}\n};\ninline std::string str(Z\
    \ a) {\n    std::string s;\n    bool neg=a<0;\n    do {\n        Z rem;\n    \
    \    a=Z::divmod(a,10,rem);\n        ll d=static_cast<ll>(rem);\n        s+=char('0'+(d<0?-d:d));\n\
    \    } while(a!=0);\n    if(neg) s+='-';\n    std::reverse(s.begin(),s.end());\n\
    \    return s;\n}\n#endif\ninline std::ostream& print(std::ostream& o,const Z&\
    \ z) { return o<<str(z); }\n#ifndef EEZ_LATTICE_BIGINT\ninline std::ostream& operator<<(std::ostream&\
    \ o,Z z) { return print(o,z); }\n#endif\nstruct Sums {\n    Z count=0, sum_x=0,\
    \ sum_y=0;\n    Sums& operator+=(const Sums& b) {\n        count+=b.count; sum_x+=b.sum_x;\
    \ sum_y+=b.sum_y; return *this;\n    }\n    friend Sums operator+(Sums a,const\
    \ Sums& b) { return a+=b; }\n    friend Sums operator-(Sums a) { return {-a.count,-a.sum_x,-a.sum_y};\
    \ }\n    friend Sums operator-(Sums a,Sums b) { return a+(-b); }\n};\nenum class\
    \ Shape { convex, concave };\nnamespace detail {\ninline int sg(Z a) { return\
    \ (a>0)-(a<0); }\ninline Z absz(Z a) { return a<0?-a:a; }\ninline Z fd(Z a,Z b)\
    \ {\n#ifdef EEZ_LATTICE_BIGINT\n    Z q=a/b, r=a%b;\n#else\n    Z r, q=Z::divmod(a,b,r);\n\
    #endif\n    return q-((r!=0)&&((a<0)!=(b<0)));\n}\ninline Z tri(Z a) { return\
    \ a%2==0 ? a/2*(a+1) : a*((a+1)/2); }\ninline Z gcdz(Z a,Z b) {\n    a=absz(a);\
    \ b=absz(b);\n    while(b!=0) { Z c=a%b; a=b; b=c; }\n    return a;\n}\ninline\
    \ Z isqrt(Z a) {\n    if(a<0) throw std::domain_error(\"lattice: negative radicand\"\
    );\n    if(a<2) return a;\n#ifdef EEZ_LATTICE_BIGINT\n    return boost::multiprecision::sqrt(a);\n\
    #else\n    int shift=(a.bits()+1)/2;\n    if(a.hi==0) {\n        Z::U r=Z::U(1)<<shift;\n\
    \        for(;;) { Z::U t=(r+a.lo/r)/2; if(t>=r) return r; r=t; }\n    }\n   \
    \ Z r=shift==128 ? Z(Z::U(1)<<127)*2 : Z(Z::U(1)<<shift);\n    for(;;) { Z t=(r+a/r)/2;\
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
    \    }\n    u.count+=p*t+q*n;\n    return u;\n}\n// Count-only kernel. After normalization,\
    \ the total fits in n^2.\n// Each division supplies the quotient and remainder\
    \ for the next rotation.\n#ifndef EEZ_LATTICE_BIGINT\ntemplate<class U> inline\
    \ Z::U reduced_sum(U n,U a,U b,U m) {\n    Z::U ans=0;\n    while(a) {\n     \
    \   U y=a*n+b;\n        if(y<m) break;\n        n=y/m; b=y%m;\n        std::swap(a,m);\n\
    \        ans+=Z::U(n)*(n-1)/2*(a/m);\n        a%=m;\n        if(b>=m) {ans+=Z::U(n)*(b/m);\
    \ b%=m;}\n    }\n    return ans;\n}\ninline bool native_sum(ll n,const Z& a,const\
    \ Z& b,const Z& m,Z& ans) {\n    using I=Z::I; using U=Z::U;\n    if(!a.fits128()\
    \ || !b.fits128() || !m.fits128() || m<=0) return false;\n    I x=I(a.lo),y=I(b.lo),z=I(m.lo),p=x/z,q=y/z;\n\
    \    x%=z; y%=z;\n    if(x<0) {--p;x+=z;}\n    if(y<0) {--q;y+=z;}\n    U u=U(n);\n\
    \    if(m.lo>UINT64_MAX && m.lo>~U(0)/(u+1)) return false;\n    U h=m.lo<=UINT64_MAX/(u+1)\n\
    \        ? reduced_sum<std::uint64_t>(n,x,y,z)\n        : reduced_sum<U>(u,x,y,z);\n\
    \    I t,s;\n    if(__builtin_mul_overflow(p,I(u*(u-1)/2),&t) ||\n       __builtin_mul_overflow(q,I(n),&s)\
    \ || __builtin_add_overflow(t,s,&t) ||\n       __builtin_add_overflow(t,I(h),&t))\
    \ return false;\n    ans=t;\n    return true;\n}\n#endif\n\n// First i in [0,n)\
    \ with (a*i+b) mod m < width, or n if none.\n// Reflect a large step, then recurse\
    \ on the first value after each wrap.\n// The reflected step is at most m/2. Inputs\
    \ are normalized and n*m fits U.\ntemplate<class U> inline U first_hit(U n,U a,U\
    \ b,U m,U width) {\n    if(!n || b<width) return 0;\n    if(!a) return n;\n  \
    \  if(a>m-a) {a=m-a; b=m-b+width-1;}\n    U wraps=(a*(n-1)+b)/m;\n    if(!wraps)\
    \ return n;\n    U j=first_hit(wraps,(a-m%a)%a,(a-(m-b)%a)%a,a,width);\n    if(j==wraps)\
    \ return n;\n    return ((j+1)*m-b-1)/a+1;\n}\n// The intercept b is local to\
    \ x=l.\ntemplate<bool M> Sums line(ll l,ll r,Z a,Z b,Z d) {\n    if(d<0) { a=-a;\
    \ b=-b; d=-d; }\n#ifndef EEZ_LATTICE_BIGINT\n    if constexpr(!M) {\n        Z\
    \ z;\n        if(native_sum(r-l,a,b,d,z)) return {z,0,0};\n    }\n#endif\n   \
    \ auto s=euclid<M>(Z(r)-l,a,b,d);\n    if constexpr(M) s.sum_x+=Z(l)*s.count;\n\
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
    \    auto top=[&](ll x){return fd(hi+a*(x-l),d);};\n    ll x0=r,x1=r;\n#ifndef\
    \ EEZ_LATTICE_BIGINT\n    if(d.fits128() && d.lo<=(~Z::U(0))/Z::U(r-l)) {\n  \
    \      Z aa=a%d, bb=hi%d;\n        if(aa<0) aa+=d;\n        if(bb<0) bb+=d;\n\
    \        auto ends=[&]<class U>(U m) {\n            U step=U(aa.lo), b0=U(bb.lo),\
    \ len=U(r-l), width=U(24)*w;\n            U i=first_hit(len,step,b0,m,width);\n\
    \            x0=l+ll(i);\n            if(i==len) return;\n            U b1=(step*(len-1)+b0)%m;\n\
    \            x1=r-1-ll(first_hit(len,step?m-step:U(0),b1,m,width));\n        };\n\
    \        if(d.lo<=UINT64_MAX/Z::U(r-l)) ends(std::uint64_t(d.lo));\n        else\
    \ ends(d.lo);\n        if(x0==r) return ans;\n    } else\n#endif\n    {\n    \
    \    auto pref=[&](ll e) {\n            return line<false>(l,e,a,hi,d).count-line<false>(l,e,a,lo,d).count;\n\
    \        };\n        Z total=pref(r);\n        if(total==0) return ans;\n    \
    \    auto at=[&](Z id){return first(l,r,[&](ll x){return pref(x+1)>=id;});};\n\
    \        x0=at(1); x1=total==1?x0:at(total);\n    }\n    Z y0=top(x0);\n    if(x0==x1)\
    \ {\n        if(floor_k(x0,Z(1))>=y0) ans+={1,M?Z(x0):Z(0),M?y0:Z(0)};\n     \
    \   return ans;\n    }\n    Z dy=top(x1)-y0;\n    ll n=static_cast<ll>(gcdz(x1-x0,dy))+1;\n\
    \    ll dx=(x1-x0)/(n-1); dy=dy/(n-1);\n    auto X=[&](ll i){return x0+i*dx;};\n\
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
    \ i>deg()?Z(0):c[i]; }\n    Z eval(Z x) const {\n        if(c.empty()) return\
    \ 0;\n        Z r=c.back();\n        for(int i=deg()-1;i>=0;--i) r=r*x+c[i];\n\
    \        return r;\n    }\n    friend U operator+(U a,const U& b) {\n        a.c.resize(std::max(a.c.size(),b.c.size()));\n\
    \        for(int i=0;i<=b.deg();++i) a.c[i]+=b.c[i];\n        a.trim(); return\
    \ a;\n    }\n    friend U operator-(U a) { for(Z& t:a.c)t=-t; return a; }\n  \
    \  friend U operator-(U a,const U& b) { return a+(-b); }\n    friend U operator*(const\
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
    \ floor_k;\n    std::function<int(ll,ll,Z)> diff;\n};\n// Neighbouring continued-fraction\
    \ convergents have determinant +/-1.\n// Stop at a semiconvergent with H < q <=\
    \ 2H. No rational of denominator\n// <=H can lie between it and sqrt(D), even\
    \ at the chosen rational endpoint.\ntemplate<class T> std::pair<Z,Z> sqrt_ratio_impl(T\
    \ d,T root,T h) {\n    T u=0,v=1,a=root, p0=1,q0=0,p=root,q=1;\n    for(;;) {\n\
    \        u=a*v-u; v=(d-u*u)/v; a=(root+u)/v;\n        T cap=(h-q0)/q;\n      \
    \  if(a>cap) {\n            T k=cap+1;\n            return {p0+k*p,q0+k*q};\n\
    \        }\n        T pn=p0+a*p,qn=q0+a*q;\n        p0=p; q0=q; p=pn; q=qn;\n\
    \    }\n}\ninline std::pair<Z,Z> sqrt_ratio(Z d,Z h) {\n    Z root=detail::isqrt(d);\n\
    \    if(root*root==d || h==0) return {root,1};\n    if(d<=INT32_MAX && h<=1000000000000LL)\n\
    \        return sqrt_ratio_impl<ll>(static_cast<ll>(d),static_cast<ll>(root),static_cast<ll>(h));\n\
    \    return sqrt_ratio_impl<Z>(d,root,h);\n}\nstruct Surd {\n    Poly coeff;\n\
    \    Z d;\n    Poly reduce(const Poly& p,Box box) const {\n        Z x=coeff.at(1,0),y=coeff.at(0,1),c=coeff.at(0,0);\n\
    \        Z xmax=x*(x>=0?box.xr:box.xl), xmin=x*(x>=0?box.xl:box.xr);\n       \
    \ Z ymax=y*(y>=0?box.yr:box.yl), ymin=y*(y>=0?box.yl:box.yr);\n        Z h=std::max(absz(xmin+ymin+c),absz(xmax+ymax+c));\n\
    \        auto [a,b]=sqrt_ratio(d,h);\n        Poly r;\n        for(auto& [ij,t]:p.c)\
    \ r.add(ij.first,ij.second,t*b);\n        for(auto& [ij,t]:coeff.c) r.add(ij.first,ij.second,t*a);\n\
    \        return r;\n    }\n};\nstruct Node {\n    using Ptr=std::shared_ptr<const\
    \ Node>;\n    char op;\n    Poly p;\n    Ptr a,b;\n    std::shared_ptr<const Surd>\
    \ surd;\n    std::shared_ptr<const Oracle> oracle;\n    explicit Node(Poly v):op('p'),p(std::move(v)){}\n\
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
    \ Expr {\n    using P=detail::Poly;\n    // (p + radical*sqrt(d))/q. One quadratic\
    \ field per arithmetic expression.\n    P p,q;\n    std::vector<P> holes;\n  \
    \  P radical;\n    Z d=0;\n    template<class T> requires std::is_integral_v<T>\n\
    \    Expr(T v):p(Z(v)),q(Z(1)){}\n    Expr(Z v):p(v),q(Z(1)){}\n    Expr(P n,P\
    \ den,std::vector<P> h={}):p(std::move(n)),q(std::move(den)),holes(std::move(h)){}\n\
    \    Expr merge(const Expr& b,P n,P den,P k={},Z field=0) const {\n        Expr\
    \ r(std::move(n),std::move(den),holes);\n        r.holes.insert(r.holes.end(),b.holes.begin(),b.holes.end());\n\
    \        if(!k.c.empty()) {r.radical=std::move(k); r.d=field;}\n        return\
    \ r;\n    }\n    static Z align_field(Expr& a,Expr& b) {\n        if(a.d==0 ||\
    \ a.d==b.d) return b.d;\n        if(b.d==0) return a.d;\n        Z g=detail::gcdz(a.d,b.d),\
    \ u=detail::isqrt(a.d/g), v=detail::isqrt(b.d/g);\n        if(u*u!=a.d/g || v*v!=b.d/g)\n\
    \            throw std::invalid_argument(\"lattice: independent square roots in\
    \ one expression\");\n        a.radical=a.radical*P(u); b.radical=b.radical*P(v);\n\
    \        a.d=b.d=g;\n        return g;\n    }\n    friend Expr operator-(Expr\
    \ a) {a.p=-a.p; a.radical=-a.radical; return a;}\n    friend Expr operator+(const\
    \ Expr& a,const Expr& b) {\n        if(a.d!=0 && b.d!=0 && a.d!=b.d) {\n     \
    \       Expr l=a,r=b; align_field(l,r); return l+r;\n        }\n        P n=a.p*b.q+b.p*a.q,den=a.q*b.q;\n\
    \        if(a.d==0 && b.d==0) return a.merge(b,std::move(n),std::move(den));\n\
    \        return a.merge(b,std::move(n),std::move(den),a.radical*b.q+b.radical*a.q,a.d!=0?a.d:b.d);\n\
    \    }\n    friend Expr operator-(const Expr& a,const Expr& b) {return a+(-b);}\n\
    \    friend Expr operator*(const Expr& a,const Expr& b) {\n        if(a.d!=0 &&\
    \ b.d!=0 && a.d!=b.d) {\n            Expr l=a,r=b; align_field(l,r); return l*r;\n\
    \        }\n        if(a.d==0 && b.d==0) return a.merge(b,a.p*b.p,a.q*b.q);\n\
    \        Z field=a.d!=0?a.d:b.d;\n        return a.merge(b,a.p*b.p+a.radical*b.radical*P(field),a.q*b.q,\n\
    \                       a.p*b.radical+a.radical*b.p,field);\n    }\n    friend\
    \ Expr operator/(const Expr& a,const Expr& b) {\n        if(b.d!=0) {\n      \
    \      // In a nonsquare field, the norm is zero exactly when both\n         \
    \   // integer coordinates vanish. Preserve poles of the original b.\n       \
    \     Expr inv(b.q*b.p,b.p*b.p-b.radical*b.radical*P(b.d),b.holes);\n        \
    \    inv.radical=-(b.q*b.radical); inv.d=b.d;\n            if(!b.q.constant()\
    \ || b.q.c.empty()) inv.holes.push_back(b.q);\n            return a*inv;\n   \
    \     }\n        auto r=a.merge(b,a.p*b.q,a.q*b.p,a.radical*b.q,a.d);\n      \
    \  if(!b.q.constant() || b.q.c.empty()) r.holes.push_back(b.q);\n        return\
    \ r;\n    }\n    static Region le(const P& p) {return Region(std::make_shared<detail::Node>(p));}\n\
    \    static Region nz(const P& p) {return !le(p)||!le(-p);}\n    Region compare(char\
    \ op) const {\n        auto atom=[&](bool rev) {\n            if(d==0) return\
    \ le(rev?-p:p);\n            if(!p.linear() || !radical.linear())\n          \
    \      throw std::invalid_argument(\"lattice: expected affine surd numerator\"\
    );\n            auto node=std::make_shared<detail::Node>(rev?-p:p);\n        \
    \    node->surd=std::make_shared<detail::Surd>(detail::Surd{rev?-radical:radical,d});\n\
    \            return Region(node);\n        };\n        auto test=[&](bool rev)->Region{\n\
    \            if(op=='<') return !atom(!rev);\n            if(op=='=') return atom(rev)&&atom(!rev);\n\
    \            if(op=='!') return !atom(rev)||!atom(!rev);\n            return atom(rev);\n\
    \        };\n        Region r = q.constant() ? (q.c.empty()?Region(false):test(q.at(0,0)<0))\n\
    \                              : ((!le(q)&&test(false))||(!le(-q)&&test(true)));\n\
    \        for(auto& h:holes) r=r&&nz(h);\n        return r;\n    }\n    friend\
    \ Region operator<=(const Expr& a,const Expr& b) {return (a-b).compare('L');}\n\
    \    friend Region operator>=(const Expr& a,const Expr& b) {return b<=a;}\n  \
    \  friend Region operator<(const Expr& a,const Expr& b) {return (a-b).compare('<');}\n\
    \    friend Region operator>(const Expr& a,const Expr& b) {return b<a;}\n    friend\
    \ Region operator==(const Expr& a,const Expr& b) {return (a-b).compare('=');}\n\
    \    friend Region operator!=(const Expr& a,const Expr& b) {return (a-b).compare('!');}\n\
    };\ninline Expr X() {return Expr(detail::Poly(1,1,0),detail::Poly(1));}\ninline\
    \ Expr Y() {return Expr(detail::Poly(1,0,1),detail::Poly(1));}\ninline Expr rat(Z\
    \ a,Z b) {return Expr(a)/Expr(b);}\ninline Expr sqrt_expr(Z d) {\n    Z root=detail::isqrt(d);\n\
    \    if(root*root==d) return Expr(root);\n    Expr r(0);\n    r.radical=detail::Poly(1);\
    \ r.d=d;\n    return r;\n}\ninline Expr sq(const Expr& a) {return a*a;}\ninline\
    \ Expr pow(Expr a,unsigned n) {\n    Expr b(1);\n    if(n==0) { b.holes=a.holes;\
    \ b.holes.push_back(a.q); }\n    for(;n;n>>=1) { if(n&1) b=b*a; if(n>1) a=a*a;\
    \ }\n    return b;\n}\nnamespace detail {\nstruct Program {\n    struct Op {char\
    \ op; int a,b;};\n    std::vector<Poly> p;\n    std::vector<std::shared_ptr<const\
    \ Oracle>> oracle;\n    bool custom=false;\n    std::vector<Op> code;\n    std::vector<unsigned\
    \ char> val;\n    Program(const Region& region,Box box) {\n        std::unordered_map<const\
    \ Node*,int> id;\n        std::vector<const Node*> stack{region.root.get()};\n\
    \        while(!stack.empty()) {\n            auto u=stack.back();\n         \
    \   if(id.contains(u)) { stack.pop_back(); continue; }\n            if(u->a &&\
    \ !id.contains(u->a.get())) { stack.push_back(u->a.get()); continue; }\n     \
    \       if(u->b && !id.contains(u->b.get())) { stack.push_back(u->b.get()); continue;\
    \ }\n            int a=u->a?id.at(u->a.get()):int(p.size()), b=u->b?id.at(u->b.get()):0;\n\
    \            if(u->op=='p') {\n                p.push_back(u->surd?u->surd->reduce(u->p,box):u->p);\
    \ oracle.push_back(u->oracle);\n                if(u->oracle) custom=true;\n \
    \           }\n            id[u]=int(code.size()); code.push_back({u->op,a,b});\
    \ stack.pop_back();\n        }\n        val.resize(code.size());\n    }\n    bool\
    \ eval(const std::vector<unsigned char>& x) {\n        int i=0;\n        for(auto\
    \ [op,a,b]:code) {\n            bool z=op=='p'?x[a]:op=='!'?!val[a]:op=='&'?(val[a]&val[b]):\n\
    \                   op=='|'?(val[a]|val[b]):(val[a]^val[b]);\n            val[i++]=z;\n\
    \        }\n        return val.back();\n    }\n};\n} // detail\n// All sum intervals\
    \ use [l,r); the Box interface remains inclusive.\nusing fast::floor_sum;\nusing\
    \ fast::quadratic_floor_sum;\ninline Z sqrt_floor_sum(ll l,ll r,Z d) {\n    detail::span_ok(l,r);\n\
    \    if(d<0) throw std::domain_error(\"lattice: negative radicand\");\n    if(l==r)\
    \ return 0;\n    Z h=std::max(detail::absz(Z(l)),detail::absz(Z(r)-1));\n    auto\
    \ [p,q]=detail::sqrt_ratio(d,h);\n    return floor_sum(l,r,p,0,q);\n}\n// floor_sum(l,r,\
    \ expression in X()) accepts (a*x+b+(c*x+d)*sqrt(D))/m.\ninline Z floor_sum(ll\
    \ l,ll r,const Expr& f) {\n    detail::span_ok(l,r);\n    if(!f.q.constant() ||\
    \ f.q.c.empty() || !f.p.linear() || !f.radical.linear() ||\n       f.p.at(0,1)!=0\
    \ || f.radical.at(0,1)!=0)\n        throw std::invalid_argument(\"lattice: expected\
    \ affine function of X\");\n    for(auto& h:f.holes) if(!h.constant() || h.c.empty())\n\
    \        throw std::invalid_argument(\"lattice: expression may have poles\");\n\
    \    if(l==r) return 0;\n    Z m=f.q.at(0,0),a=f.p.at(1,0),b=f.p.at(0,0);\n  \
    \  if(f.d==0) return floor_sum(l,r,a,b,m);\n    Z c=f.radical.at(1,0),e=f.radical.at(0,0);\n\
    \    Z h=std::max(detail::absz(c*l+e),detail::absz(c*(r-1)+e));\n    auto [p,q]=detail::sqrt_ratio(f.d,h);\n\
    \    return floor_sum(l,r,a*q+c*p,b*q+e*p,m*q);\n}\ninline bool contains(const\
    \ Region& f,ll x,ll y) {\n    detail::Program g(f,{x,x,y,y});\n    std::vector<unsigned\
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
    \        if(b!=1) {\n            Z g=k%b==0?b:gcdz(k,b);\n            k=k/g; b=b/g;\n\
    \        }\n        Z t=d.eval(x)*k*k, z=detail::isqrt(t);\n        if(s<0) z=-z-(z*z!=t);\n\
    \        if(a!=0) z+=k*a;\n        return b==1?z:fd(z,b);\n    }\n    int cmp(ll\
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
    \ part(pivot,b.xr+1,cv);\n    return right?ans:whole-ans;\n}\n// Clip one line\
    \ directly. This avoids AST compilation, hull construction\n// and repeated intersection\
    \ searches for a single half-plane.\ntemplate<bool M> Sums plane(Z a,Z h,Z c,Box\
    \ b) {\n    ll l=b.xl,r=b.xr+1;\n    auto rect=[&](ll i,ll j)->Sums {\n      \
    \  if(i>=j) return {};\n        if constexpr(!M) return {(Z(j)-i)*(Z(b.yr)-b.yl+1),0,0};\n\
    \        return line<M>(i,j,0,b.yr,1)-line<M>(i,j,0,Z(b.yl)-1,1);\n    };\n  \
    \  auto clamp_x=[&](Z x){return x<=l?l:x>=r?r:static_cast<ll>(x);};\n    if(h==0)\
    \ {\n        if(a==0) return c<=0?rect(l,r):Sums{};\n        if(a>0) return rect(l,clamp_x(fd(-c,a)+1));\n\
    \        return rect(clamp_x(-fd(c,a)),r);\n    }\n    bool invert=h<0;\n    if(invert)\
    \ {a=-a;h=-h;c=1-c;}\n    // floor((-a*x-c)/h) splits into empty, partial and\
    \ full columns.\n    auto cut=[&](ll y) {\n        Z t=h*y+c;\n        if(a==0)\
    \ return t<=0?l:r;\n        // a<0: first non-empty. a>0: first empty.\n     \
    \   if(a<0) return clamp_x(-fd(t,a));\n        return clamp_x(fd(-t,a)+1);\n \
    \   };\n    ll i=cut(b.yl),j=cut(b.yr);\n    Sums z=a<=0?rect(j,r):rect(l,j);\n\
    \    if(a>0) std::swap(i,j);\n    if(i<j) {\n        z+=line<M>(i,j,-a,-a*i-c,h);\n\
    \        if constexpr(M) z+=-line<M>(i,j,0,Z(b.yl)-1,1);\n        else z.count-=(Z(j)-i)*(Z(b.yl)-1);\n\
    \    }\n    return invert?rect(l,r)-z:z;\n}\ntemplate<bool M> Sums plane(const\
    \ Poly& t,Box b) {\n    return plane<M>(t.at(1,0),t.at(0,1),t.at(0,0),b);\n}\n\
    // If the query box and an axis-aligned ellipse share an integral centre,\n//\
    \ compute the positive quadrant once. Axis points need separate weights.\ninline\
    \ Sums symmetric_ellipse(Z a,Z b,Z c,ll xlim,ll ylim,ll cx,ll cy) {\n    if(c<0)\
    \ return {};\n    auto bound=[](Z r,ll cap) {\n        if(r>=Z(cap)*cap) return\
    \ cap;\n        return static_cast<ll>(detail::isqrt(r));\n    };\n    ll w=bound(c/a,xlim),h=bound(c/b,ylim);\n\
    \    ll full=bound((c-b*h*h)/a,w);\n    Z quadrant=Z(full)*h;\n    auto rad=[&](ll\
    \ x) {return c-a*x*x;};\n    auto scaled=[&](ll x,Z k) {\n        Z t=rad(x)*k*k;\n\
    \        return detail::isqrt(b==1?t:t/b);\n    };\n    auto diff=[&](ll x,ll\
    \ y,Z dy) {\n        // Compare sqrt(rad(y)) - dy*sqrt(b) with sqrt(rad(x)).\n\
    \        if(dy>=0) return -1;\n        Z t=rad(y);\n        return one(t+dy*dy*b-rad(x),-2*dy,t*b);\n\
    \    };\n    if(full<w) quadrant+=curve<false>(full+1,w+1,Shape::concave,scaled,diff).count;\n\
    \    Z n=4*quadrant+2*Z(w)+2*Z(h)+1;\n    return {n,n*cx,n*cy};\n}\ntemplate<bool\
    \ M> Sums solve(const Region& f,Box b,Engine mode) {\n    if(b.empty()) return\
    \ {};\n    b.check();\n    if(mode==Engine::automatic && f.root->op=='p' && !f.root->oracle)\
    \ {\n        auto& t=f.root->p;\n        if(f.root->surd) return plane<M>(f.root->surd->reduce(t,b),b);\n\
    \        if(t.linear()) return plane<M>(t,b);\n        if(t.c.size()<=5 && (b.xr-b.xl)%2==0\
    \ && (b.yr-b.yl)%2==0 &&\n           t.at(2,0)>0 && t.at(0,2)>0 && t.at(1,1)==0\
    \ && t.supported()) {\n            ll cx=std::midpoint(b.xl,b.xr),cy=std::midpoint(b.yl,b.yr);\n\
    \            Z a=t.at(2,0),h=t.at(0,2);\n            if(t.at(1,0)==-2*a*cx &&\
    \ t.at(0,1)==-2*h*cy) {\n                Z c=a*cx*cx+h*cy*cy-t.at(0,0);\n    \
    \            return symmetric_ellipse(a,h,c,b.xr-cx,b.yr-cy,M?cx:0,M?cy:0);\n\
    \            }\n        }\n        // A homogeneous conic in a single quadrant\
    \ reduces to a line.\n        if(t.c.size()==2 && t.at(2,0)<0 && t.at(0,2)>0 &&\n\
    \           (b.xl>=0 || b.xr<=0) && (b.yl>=0 || b.yr<=0)) {\n            Z u=-t.at(2,0),v=t.at(0,2),g=gcdz(u,v);\n\
    \            u=u/g; v=v/g;\n            auto [p,q]=sqrt_ratio(u*v,std::max(absz(Z(b.xl)),absz(Z(b.xr))));\n\
    \            return plane<M>(b.xl>=0?-p:p,b.yl>=0?q*v:-q*v,0,b);\n        }\n\
    \    }\n    Program g(f,b);\n    if(g.custom && g.p.size()==1 && mode!=Engine::columns)\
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
    \ return 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f,b)))\
    \ throw std::invalid_argument(\"expected linear 2-CNF\");\n    return lin.solve<false>().count;\n\
    }\ninline Z count_halfplanes(const Region& f,Box b) {\n    if(b.empty()) return\
    \ 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f,b))\
    \ || !lin.units || lin.complement)\n        throw std::invalid_argument(\"expected\
    \ intersection of half-planes\");\n    return lin.solve<false>().count;\n}\n}\n\
    using fast::count_halfplanes;\nusing fast::count_2cnf;\n} // lattice\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/lattice.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/lattice.hpp.html\n// C++20,\
    \ GCC/Clang. All entry points are in namespace lattice.\n// Totals on [l,r): floor_sum(l,r,a,b,m),\
    \ floor_sum(l,r,expr),\n// sqrt_floor_sum(l,r,D), quadratic_floor_sum(l,r,a,b,c,m),\
    \ convex_floor_sum.\n// Closed box: count_points(region,box), sum_points(region,box),\
    \ contains.\n// Example: auto x=X(), y=Y(); auto region=(y<=sqrt_expr(2)*x)&&(x>0);\n\
    // See docs/geometry/lattice.md for the API, exactness and numeric limits.\n#include\
    \ <algorithm>\n#include <array>\n#include <climits>\n#include <ostream>\n#include\
    \ <cstdint>\n#include <compare>\n#include <limits>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <string>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#ifdef EEZ_LATTICE_BIGINT\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #endif\n\nnamespace lattice {\nusing ll = long long;\n#ifdef EEZ_LATTICE_BIGINT\n\
    using Z = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                       boost::multiprecision::et_off>;\ninline\
    \ std::string str(const Z& a) { return a.str(); }\n#else\n// Two's complement.\
    \ Values that fit in signed 128 bits use native arithmetic;\n// only overflowing\
    \ operations or wide operands enter the checked limb code.\nstruct Z {\n    using\
    \ I = __int128_t;\n    using U = __uint128_t;\n    using W = std::uint64_t;\n\
    \    static constexpr U top=U(1)<<127;\n    U lo=0,hi=0;\n\n    constexpr Z()=default;\n\
    \    template<class T> requires (std::is_integral_v<T> || std::is_same_v<T,I>\
    \ || std::is_same_v<T,U>)\n    constexpr Z(T x):lo(U(x)),hi(0) {\n        if constexpr(std::is_signed_v<T>\
    \ || std::is_same_v<T,I>) hi=U(I(x)>>127);\n    }\n    constexpr bool fits128()\
    \ const {return hi==U(I(lo)>>127);}\n    constexpr bool negative() const {return\
    \ I(hi)<0;}\n    explicit operator ll() const {\n        if(!fits128() || I(lo)<LLONG_MIN\
    \ || I(lo)>LLONG_MAX)\n            throw std::overflow_error(\"lattice: long long\
    \ conversion\");\n        return ll(lo);\n    }\n    friend bool operator==(Z,Z)=default;\n\
    \    friend auto operator<=>(Z a,Z b) {\n        if(a.hi!=b.hi) return I(a.hi)<=>I(b.hi);\n\
    \        return a.lo<=>b.lo;\n    }\nprivate:\n    [[noreturn]] static void fail()\
    \ {throw std::overflow_error(\"lattice: signed 256-bit overflow, use EEZ_LATTICE_BIGINT\"\
    );}\n    constexpr Z(U l,U h):lo(l),hi(h){}\n    constexpr Z negbits() const {return\
    \ Z(-lo,~hi+(lo==0));}\n    constexpr Z mag() const {return negative()?negbits():*this;}\n\
    \    static Z signed_mag(Z t,bool neg) {\n        if(t.hi>=top && !(neg && t.hi==top\
    \ && t.lo==0)) fail();\n        return neg?t.negbits():t;\n    }\n    static U\
    \ upper(U x,U y) {\n        U a=W(x), b=x>>64, c=W(y), d=y>>64;\n        U t=b*c+(a*c>>64);\n\
    \        return b*d+(t>>64)+((a*d+W(t))>>64);\n    }\n    [[gnu::noinline]] static\
    \ Z mulwide(Z x,Z y) {\n        Z a=x.mag(), b=y.mag();\n        if(a.hi && b.hi)\
    \ fail();\n        U hi=upper(a.lo,b.lo), t;\n        if((a.hi || b.hi) &&\n \
    \          (__builtin_mul_overflow(a.hi?a.hi:b.hi,a.hi?b.lo:a.lo,&t) ||\n    \
    \        __builtin_add_overflow(hi,t,&hi))) fail();\n        return signed_mag(Z(a.lo*b.lo,hi),x.negative()!=y.negative());\n\
    \    }\n    static int bits128(U x) {\n        if(W(x>>64)) return 128-__builtin_clzll(W(x>>64));\n\
    \        return x?64-__builtin_clzll(W(x)):0;\n    }\n    // Unsigned long division.\
    \ Normalize once, then shift a limb pair.\n    [[gnu::noinline]] static Z divwide(Z\
    \ x,Z y,Z& rem) {\n        Z a=x.mag(), b=y.mag(), q;\n        if(b.hi==0 && b.lo<=UINT64_MAX)\
    \ {\n            U d=b.lo, t=(a.hi%d<<64)|(a.lo>>64);\n            U u=(t%d<<64)|W(a.lo);\n\
    \            q=Z((t/d<<64)|(u/d),a.hi/d);\n            a=Z(u%d);\n        } else\
    \ {\n            int s=a.bits()-b.bits();\n            if(s>=128) b=Z(0,b.lo<<(s-128));\n\
    \            else if(s>0) b=Z(b.lo<<s,(b.hi<<s)|(b.lo>>(128-s)));\n          \
    \  for(;s>=0;--s) {\n                bool ge=a.hi>b.hi || (a.hi==b.hi && a.lo>=b.lo);\n\
    \                if(ge) a=Z(a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo));\n              \
    \  q=Z((q.lo<<1)|ge,(q.hi<<1)|(q.lo>>127));\n                b=Z((b.lo>>1)|(b.hi<<127),b.hi>>1);\n\
    \            }\n        }\n        rem=x.negative()?a.negbits():a;\n        return\
    \ signed_mag(q,x.negative()!=y.negative());\n    }\npublic:\n    int bits() const\
    \ {return hi?128+bits128(hi):bits128(lo);}\n    friend Z operator+(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_add_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        U l=a.lo+b.lo,h=a.hi+b.hi+(l<a.lo);\n        if(((h^a.hi)&(h^b.hi))&top)\
    \ fail();\n        return Z(l,h);\n    }\n    friend Z operator-(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_sub_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        U l=a.lo-b.lo,h=a.hi-b.hi-(a.lo<b.lo);\n        if(((h^a.hi)&(a.hi^b.hi))&top)\
    \ fail();\n        return Z(l,h);\n    }\n    friend Z operator*(Z a,Z b) {\n\
    \        I t;\n        if(a.fits128() && b.fits128() && !__builtin_mul_overflow(I(a.lo),I(b.lo),&t))\
    \ return t;\n        return mulwide(a,b);\n    }\n    friend Z operator-(Z a)\
    \ {\n        if(a.hi==top && a.lo==0) fail();\n        return a.negbits();\n \
    \   }\n    static Z divmod(Z a,Z b,Z& rem) {\n        if(b==0) throw std::domain_error(\"\
    lattice: zero divisor\");\n        if(a.fits128() && b.fits128() && !(a.lo==top\
    \ && I(b.lo)==-1)) {\n            I x=I(a.lo), y=I(b.lo);\n            rem=x%y;\n\
    \            return x/y;\n        }\n        return divwide(a,b,rem);\n    }\n\
    \    friend Z operator/(Z a,Z b) {Z rem; return divmod(a,b,rem);}\n    friend\
    \ Z operator%(Z a,Z b) {Z rem; divmod(a,b,rem); return rem;}\n    Z& operator+=(Z\
    \ x) {return *this=*this+x;}\n    Z& operator-=(Z x) {return *this=*this-x;}\n\
    \    Z& operator*=(Z x) {return *this=*this*x;}\n};\ninline std::string str(Z\
    \ a) {\n    std::string s;\n    bool neg=a<0;\n    do {\n        Z rem;\n    \
    \    a=Z::divmod(a,10,rem);\n        ll d=static_cast<ll>(rem);\n        s+=char('0'+(d<0?-d:d));\n\
    \    } while(a!=0);\n    if(neg) s+='-';\n    std::reverse(s.begin(),s.end());\n\
    \    return s;\n}\n#endif\ninline std::ostream& print(std::ostream& o,const Z&\
    \ z) { return o<<str(z); }\n#ifndef EEZ_LATTICE_BIGINT\ninline std::ostream& operator<<(std::ostream&\
    \ o,Z z) { return print(o,z); }\n#endif\nstruct Sums {\n    Z count=0, sum_x=0,\
    \ sum_y=0;\n    Sums& operator+=(const Sums& b) {\n        count+=b.count; sum_x+=b.sum_x;\
    \ sum_y+=b.sum_y; return *this;\n    }\n    friend Sums operator+(Sums a,const\
    \ Sums& b) { return a+=b; }\n    friend Sums operator-(Sums a) { return {-a.count,-a.sum_x,-a.sum_y};\
    \ }\n    friend Sums operator-(Sums a,Sums b) { return a+(-b); }\n};\nenum class\
    \ Shape { convex, concave };\nnamespace detail {\ninline int sg(Z a) { return\
    \ (a>0)-(a<0); }\ninline Z absz(Z a) { return a<0?-a:a; }\ninline Z fd(Z a,Z b)\
    \ {\n#ifdef EEZ_LATTICE_BIGINT\n    Z q=a/b, r=a%b;\n#else\n    Z r, q=Z::divmod(a,b,r);\n\
    #endif\n    return q-((r!=0)&&((a<0)!=(b<0)));\n}\ninline Z tri(Z a) { return\
    \ a%2==0 ? a/2*(a+1) : a*((a+1)/2); }\ninline Z gcdz(Z a,Z b) {\n    a=absz(a);\
    \ b=absz(b);\n    while(b!=0) { Z c=a%b; a=b; b=c; }\n    return a;\n}\ninline\
    \ Z isqrt(Z a) {\n    if(a<0) throw std::domain_error(\"lattice: negative radicand\"\
    );\n    if(a<2) return a;\n#ifdef EEZ_LATTICE_BIGINT\n    return boost::multiprecision::sqrt(a);\n\
    #else\n    int shift=(a.bits()+1)/2;\n    if(a.hi==0) {\n        Z::U r=Z::U(1)<<shift;\n\
    \        for(;;) { Z::U t=(r+a.lo/r)/2; if(t>=r) return r; r=t; }\n    }\n   \
    \ Z r=shift==128 ? Z(Z::U(1)<<127)*2 : Z(Z::U(1)<<shift);\n    for(;;) { Z t=(r+a/r)/2;\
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
    \    }\n    u.count+=p*t+q*n;\n    return u;\n}\n// Count-only kernel. After normalization,\
    \ the total fits in n^2.\n// Each division supplies the quotient and remainder\
    \ for the next rotation.\n#ifndef EEZ_LATTICE_BIGINT\ntemplate<class U> inline\
    \ Z::U reduced_sum(U n,U a,U b,U m) {\n    Z::U ans=0;\n    while(a) {\n     \
    \   U y=a*n+b;\n        if(y<m) break;\n        n=y/m; b=y%m;\n        std::swap(a,m);\n\
    \        ans+=Z::U(n)*(n-1)/2*(a/m);\n        a%=m;\n        if(b>=m) {ans+=Z::U(n)*(b/m);\
    \ b%=m;}\n    }\n    return ans;\n}\ninline bool native_sum(ll n,const Z& a,const\
    \ Z& b,const Z& m,Z& ans) {\n    using I=Z::I; using U=Z::U;\n    if(!a.fits128()\
    \ || !b.fits128() || !m.fits128() || m<=0) return false;\n    I x=I(a.lo),y=I(b.lo),z=I(m.lo),p=x/z,q=y/z;\n\
    \    x%=z; y%=z;\n    if(x<0) {--p;x+=z;}\n    if(y<0) {--q;y+=z;}\n    U u=U(n);\n\
    \    if(m.lo>UINT64_MAX && m.lo>~U(0)/(u+1)) return false;\n    U h=m.lo<=UINT64_MAX/(u+1)\n\
    \        ? reduced_sum<std::uint64_t>(n,x,y,z)\n        : reduced_sum<U>(u,x,y,z);\n\
    \    I t,s;\n    if(__builtin_mul_overflow(p,I(u*(u-1)/2),&t) ||\n       __builtin_mul_overflow(q,I(n),&s)\
    \ || __builtin_add_overflow(t,s,&t) ||\n       __builtin_add_overflow(t,I(h),&t))\
    \ return false;\n    ans=t;\n    return true;\n}\n#endif\n\n// First i in [0,n)\
    \ with (a*i+b) mod m < width, or n if none.\n// Reflect a large step, then recurse\
    \ on the first value after each wrap.\n// The reflected step is at most m/2. Inputs\
    \ are normalized and n*m fits U.\ntemplate<class U> inline U first_hit(U n,U a,U\
    \ b,U m,U width) {\n    if(!n || b<width) return 0;\n    if(!a) return n;\n  \
    \  if(a>m-a) {a=m-a; b=m-b+width-1;}\n    U wraps=(a*(n-1)+b)/m;\n    if(!wraps)\
    \ return n;\n    U j=first_hit(wraps,(a-m%a)%a,(a-(m-b)%a)%a,a,width);\n    if(j==wraps)\
    \ return n;\n    return ((j+1)*m-b-1)/a+1;\n}\n// The intercept b is local to\
    \ x=l.\ntemplate<bool M> Sums line(ll l,ll r,Z a,Z b,Z d) {\n    if(d<0) { a=-a;\
    \ b=-b; d=-d; }\n#ifndef EEZ_LATTICE_BIGINT\n    if constexpr(!M) {\n        Z\
    \ z;\n        if(native_sum(r-l,a,b,d,z)) return {z,0,0};\n    }\n#endif\n   \
    \ auto s=euclid<M>(Z(r)-l,a,b,d);\n    if constexpr(M) s.sum_x+=Z(l)*s.count;\n\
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
    \    auto top=[&](ll x){return fd(hi+a*(x-l),d);};\n    ll x0=r,x1=r;\n#ifndef\
    \ EEZ_LATTICE_BIGINT\n    if(d.fits128() && d.lo<=(~Z::U(0))/Z::U(r-l)) {\n  \
    \      Z aa=a%d, bb=hi%d;\n        if(aa<0) aa+=d;\n        if(bb<0) bb+=d;\n\
    \        auto ends=[&]<class U>(U m) {\n            U step=U(aa.lo), b0=U(bb.lo),\
    \ len=U(r-l), width=U(24)*w;\n            U i=first_hit(len,step,b0,m,width);\n\
    \            x0=l+ll(i);\n            if(i==len) return;\n            U b1=(step*(len-1)+b0)%m;\n\
    \            x1=r-1-ll(first_hit(len,step?m-step:U(0),b1,m,width));\n        };\n\
    \        if(d.lo<=UINT64_MAX/Z::U(r-l)) ends(std::uint64_t(d.lo));\n        else\
    \ ends(d.lo);\n        if(x0==r) return ans;\n    } else\n#endif\n    {\n    \
    \    auto pref=[&](ll e) {\n            return line<false>(l,e,a,hi,d).count-line<false>(l,e,a,lo,d).count;\n\
    \        };\n        Z total=pref(r);\n        if(total==0) return ans;\n    \
    \    auto at=[&](Z id){return first(l,r,[&](ll x){return pref(x+1)>=id;});};\n\
    \        x0=at(1); x1=total==1?x0:at(total);\n    }\n    Z y0=top(x0);\n    if(x0==x1)\
    \ {\n        if(floor_k(x0,Z(1))>=y0) ans+={1,M?Z(x0):Z(0),M?y0:Z(0)};\n     \
    \   return ans;\n    }\n    Z dy=top(x1)-y0;\n    ll n=static_cast<ll>(gcdz(x1-x0,dy))+1;\n\
    \    ll dx=(x1-x0)/(n-1); dy=dy/(n-1);\n    auto X=[&](ll i){return x0+i*dx;};\n\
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
    \ i>deg()?Z(0):c[i]; }\n    Z eval(Z x) const {\n        if(c.empty()) return\
    \ 0;\n        Z r=c.back();\n        for(int i=deg()-1;i>=0;--i) r=r*x+c[i];\n\
    \        return r;\n    }\n    friend U operator+(U a,const U& b) {\n        a.c.resize(std::max(a.c.size(),b.c.size()));\n\
    \        for(int i=0;i<=b.deg();++i) a.c[i]+=b.c[i];\n        a.trim(); return\
    \ a;\n    }\n    friend U operator-(U a) { for(Z& t:a.c)t=-t; return a; }\n  \
    \  friend U operator-(U a,const U& b) { return a+(-b); }\n    friend U operator*(const\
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
    \ floor_k;\n    std::function<int(ll,ll,Z)> diff;\n};\n// Neighbouring continued-fraction\
    \ convergents have determinant +/-1.\n// Stop at a semiconvergent with H < q <=\
    \ 2H. No rational of denominator\n// <=H can lie between it and sqrt(D), even\
    \ at the chosen rational endpoint.\ntemplate<class T> std::pair<Z,Z> sqrt_ratio_impl(T\
    \ d,T root,T h) {\n    T u=0,v=1,a=root, p0=1,q0=0,p=root,q=1;\n    for(;;) {\n\
    \        u=a*v-u; v=(d-u*u)/v; a=(root+u)/v;\n        T cap=(h-q0)/q;\n      \
    \  if(a>cap) {\n            T k=cap+1;\n            return {p0+k*p,q0+k*q};\n\
    \        }\n        T pn=p0+a*p,qn=q0+a*q;\n        p0=p; q0=q; p=pn; q=qn;\n\
    \    }\n}\ninline std::pair<Z,Z> sqrt_ratio(Z d,Z h) {\n    Z root=detail::isqrt(d);\n\
    \    if(root*root==d || h==0) return {root,1};\n    if(d<=INT32_MAX && h<=1000000000000LL)\n\
    \        return sqrt_ratio_impl<ll>(static_cast<ll>(d),static_cast<ll>(root),static_cast<ll>(h));\n\
    \    return sqrt_ratio_impl<Z>(d,root,h);\n}\nstruct Surd {\n    Poly coeff;\n\
    \    Z d;\n    Poly reduce(const Poly& p,Box box) const {\n        Z x=coeff.at(1,0),y=coeff.at(0,1),c=coeff.at(0,0);\n\
    \        Z xmax=x*(x>=0?box.xr:box.xl), xmin=x*(x>=0?box.xl:box.xr);\n       \
    \ Z ymax=y*(y>=0?box.yr:box.yl), ymin=y*(y>=0?box.yl:box.yr);\n        Z h=std::max(absz(xmin+ymin+c),absz(xmax+ymax+c));\n\
    \        auto [a,b]=sqrt_ratio(d,h);\n        Poly r;\n        for(auto& [ij,t]:p.c)\
    \ r.add(ij.first,ij.second,t*b);\n        for(auto& [ij,t]:coeff.c) r.add(ij.first,ij.second,t*a);\n\
    \        return r;\n    }\n};\nstruct Node {\n    using Ptr=std::shared_ptr<const\
    \ Node>;\n    char op;\n    Poly p;\n    Ptr a,b;\n    std::shared_ptr<const Surd>\
    \ surd;\n    std::shared_ptr<const Oracle> oracle;\n    explicit Node(Poly v):op('p'),p(std::move(v)){}\n\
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
    \ Expr {\n    using P=detail::Poly;\n    // (p + radical*sqrt(d))/q. One quadratic\
    \ field per arithmetic expression.\n    P p,q;\n    std::vector<P> holes;\n  \
    \  P radical;\n    Z d=0;\n    template<class T> requires std::is_integral_v<T>\n\
    \    Expr(T v):p(Z(v)),q(Z(1)){}\n    Expr(Z v):p(v),q(Z(1)){}\n    Expr(P n,P\
    \ den,std::vector<P> h={}):p(std::move(n)),q(std::move(den)),holes(std::move(h)){}\n\
    \    Expr merge(const Expr& b,P n,P den,P k={},Z field=0) const {\n        Expr\
    \ r(std::move(n),std::move(den),holes);\n        r.holes.insert(r.holes.end(),b.holes.begin(),b.holes.end());\n\
    \        if(!k.c.empty()) {r.radical=std::move(k); r.d=field;}\n        return\
    \ r;\n    }\n    static Z align_field(Expr& a,Expr& b) {\n        if(a.d==0 ||\
    \ a.d==b.d) return b.d;\n        if(b.d==0) return a.d;\n        Z g=detail::gcdz(a.d,b.d),\
    \ u=detail::isqrt(a.d/g), v=detail::isqrt(b.d/g);\n        if(u*u!=a.d/g || v*v!=b.d/g)\n\
    \            throw std::invalid_argument(\"lattice: independent square roots in\
    \ one expression\");\n        a.radical=a.radical*P(u); b.radical=b.radical*P(v);\n\
    \        a.d=b.d=g;\n        return g;\n    }\n    friend Expr operator-(Expr\
    \ a) {a.p=-a.p; a.radical=-a.radical; return a;}\n    friend Expr operator+(const\
    \ Expr& a,const Expr& b) {\n        if(a.d!=0 && b.d!=0 && a.d!=b.d) {\n     \
    \       Expr l=a,r=b; align_field(l,r); return l+r;\n        }\n        P n=a.p*b.q+b.p*a.q,den=a.q*b.q;\n\
    \        if(a.d==0 && b.d==0) return a.merge(b,std::move(n),std::move(den));\n\
    \        return a.merge(b,std::move(n),std::move(den),a.radical*b.q+b.radical*a.q,a.d!=0?a.d:b.d);\n\
    \    }\n    friend Expr operator-(const Expr& a,const Expr& b) {return a+(-b);}\n\
    \    friend Expr operator*(const Expr& a,const Expr& b) {\n        if(a.d!=0 &&\
    \ b.d!=0 && a.d!=b.d) {\n            Expr l=a,r=b; align_field(l,r); return l*r;\n\
    \        }\n        if(a.d==0 && b.d==0) return a.merge(b,a.p*b.p,a.q*b.q);\n\
    \        Z field=a.d!=0?a.d:b.d;\n        return a.merge(b,a.p*b.p+a.radical*b.radical*P(field),a.q*b.q,\n\
    \                       a.p*b.radical+a.radical*b.p,field);\n    }\n    friend\
    \ Expr operator/(const Expr& a,const Expr& b) {\n        if(b.d!=0) {\n      \
    \      // In a nonsquare field, the norm is zero exactly when both\n         \
    \   // integer coordinates vanish. Preserve poles of the original b.\n       \
    \     Expr inv(b.q*b.p,b.p*b.p-b.radical*b.radical*P(b.d),b.holes);\n        \
    \    inv.radical=-(b.q*b.radical); inv.d=b.d;\n            if(!b.q.constant()\
    \ || b.q.c.empty()) inv.holes.push_back(b.q);\n            return a*inv;\n   \
    \     }\n        auto r=a.merge(b,a.p*b.q,a.q*b.p,a.radical*b.q,a.d);\n      \
    \  if(!b.q.constant() || b.q.c.empty()) r.holes.push_back(b.q);\n        return\
    \ r;\n    }\n    static Region le(const P& p) {return Region(std::make_shared<detail::Node>(p));}\n\
    \    static Region nz(const P& p) {return !le(p)||!le(-p);}\n    Region compare(char\
    \ op) const {\n        auto atom=[&](bool rev) {\n            if(d==0) return\
    \ le(rev?-p:p);\n            if(!p.linear() || !radical.linear())\n          \
    \      throw std::invalid_argument(\"lattice: expected affine surd numerator\"\
    );\n            auto node=std::make_shared<detail::Node>(rev?-p:p);\n        \
    \    node->surd=std::make_shared<detail::Surd>(detail::Surd{rev?-radical:radical,d});\n\
    \            return Region(node);\n        };\n        auto test=[&](bool rev)->Region{\n\
    \            if(op=='<') return !atom(!rev);\n            if(op=='=') return atom(rev)&&atom(!rev);\n\
    \            if(op=='!') return !atom(rev)||!atom(!rev);\n            return atom(rev);\n\
    \        };\n        Region r = q.constant() ? (q.c.empty()?Region(false):test(q.at(0,0)<0))\n\
    \                              : ((!le(q)&&test(false))||(!le(-q)&&test(true)));\n\
    \        for(auto& h:holes) r=r&&nz(h);\n        return r;\n    }\n    friend\
    \ Region operator<=(const Expr& a,const Expr& b) {return (a-b).compare('L');}\n\
    \    friend Region operator>=(const Expr& a,const Expr& b) {return b<=a;}\n  \
    \  friend Region operator<(const Expr& a,const Expr& b) {return (a-b).compare('<');}\n\
    \    friend Region operator>(const Expr& a,const Expr& b) {return b<a;}\n    friend\
    \ Region operator==(const Expr& a,const Expr& b) {return (a-b).compare('=');}\n\
    \    friend Region operator!=(const Expr& a,const Expr& b) {return (a-b).compare('!');}\n\
    };\ninline Expr X() {return Expr(detail::Poly(1,1,0),detail::Poly(1));}\ninline\
    \ Expr Y() {return Expr(detail::Poly(1,0,1),detail::Poly(1));}\ninline Expr rat(Z\
    \ a,Z b) {return Expr(a)/Expr(b);}\ninline Expr sqrt_expr(Z d) {\n    Z root=detail::isqrt(d);\n\
    \    if(root*root==d) return Expr(root);\n    Expr r(0);\n    r.radical=detail::Poly(1);\
    \ r.d=d;\n    return r;\n}\ninline Expr sq(const Expr& a) {return a*a;}\ninline\
    \ Expr pow(Expr a,unsigned n) {\n    Expr b(1);\n    if(n==0) { b.holes=a.holes;\
    \ b.holes.push_back(a.q); }\n    for(;n;n>>=1) { if(n&1) b=b*a; if(n>1) a=a*a;\
    \ }\n    return b;\n}\nnamespace detail {\nstruct Program {\n    struct Op {char\
    \ op; int a,b;};\n    std::vector<Poly> p;\n    std::vector<std::shared_ptr<const\
    \ Oracle>> oracle;\n    bool custom=false;\n    std::vector<Op> code;\n    std::vector<unsigned\
    \ char> val;\n    Program(const Region& region,Box box) {\n        std::unordered_map<const\
    \ Node*,int> id;\n        std::vector<const Node*> stack{region.root.get()};\n\
    \        while(!stack.empty()) {\n            auto u=stack.back();\n         \
    \   if(id.contains(u)) { stack.pop_back(); continue; }\n            if(u->a &&\
    \ !id.contains(u->a.get())) { stack.push_back(u->a.get()); continue; }\n     \
    \       if(u->b && !id.contains(u->b.get())) { stack.push_back(u->b.get()); continue;\
    \ }\n            int a=u->a?id.at(u->a.get()):int(p.size()), b=u->b?id.at(u->b.get()):0;\n\
    \            if(u->op=='p') {\n                p.push_back(u->surd?u->surd->reduce(u->p,box):u->p);\
    \ oracle.push_back(u->oracle);\n                if(u->oracle) custom=true;\n \
    \           }\n            id[u]=int(code.size()); code.push_back({u->op,a,b});\
    \ stack.pop_back();\n        }\n        val.resize(code.size());\n    }\n    bool\
    \ eval(const std::vector<unsigned char>& x) {\n        int i=0;\n        for(auto\
    \ [op,a,b]:code) {\n            bool z=op=='p'?x[a]:op=='!'?!val[a]:op=='&'?(val[a]&val[b]):\n\
    \                   op=='|'?(val[a]|val[b]):(val[a]^val[b]);\n            val[i++]=z;\n\
    \        }\n        return val.back();\n    }\n};\n} // detail\n// All sum intervals\
    \ use [l,r); the Box interface remains inclusive.\nusing fast::floor_sum;\nusing\
    \ fast::quadratic_floor_sum;\ninline Z sqrt_floor_sum(ll l,ll r,Z d) {\n    detail::span_ok(l,r);\n\
    \    if(d<0) throw std::domain_error(\"lattice: negative radicand\");\n    if(l==r)\
    \ return 0;\n    Z h=std::max(detail::absz(Z(l)),detail::absz(Z(r)-1));\n    auto\
    \ [p,q]=detail::sqrt_ratio(d,h);\n    return floor_sum(l,r,p,0,q);\n}\n// floor_sum(l,r,\
    \ expression in X()) accepts (a*x+b+(c*x+d)*sqrt(D))/m.\ninline Z floor_sum(ll\
    \ l,ll r,const Expr& f) {\n    detail::span_ok(l,r);\n    if(!f.q.constant() ||\
    \ f.q.c.empty() || !f.p.linear() || !f.radical.linear() ||\n       f.p.at(0,1)!=0\
    \ || f.radical.at(0,1)!=0)\n        throw std::invalid_argument(\"lattice: expected\
    \ affine function of X\");\n    for(auto& h:f.holes) if(!h.constant() || h.c.empty())\n\
    \        throw std::invalid_argument(\"lattice: expression may have poles\");\n\
    \    if(l==r) return 0;\n    Z m=f.q.at(0,0),a=f.p.at(1,0),b=f.p.at(0,0);\n  \
    \  if(f.d==0) return floor_sum(l,r,a,b,m);\n    Z c=f.radical.at(1,0),e=f.radical.at(0,0);\n\
    \    Z h=std::max(detail::absz(c*l+e),detail::absz(c*(r-1)+e));\n    auto [p,q]=detail::sqrt_ratio(f.d,h);\n\
    \    return floor_sum(l,r,a*q+c*p,b*q+e*p,m*q);\n}\ninline bool contains(const\
    \ Region& f,ll x,ll y) {\n    detail::Program g(f,{x,x,y,y});\n    std::vector<unsigned\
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
    \        if(b!=1) {\n            Z g=k%b==0?b:gcdz(k,b);\n            k=k/g; b=b/g;\n\
    \        }\n        Z t=d.eval(x)*k*k, z=detail::isqrt(t);\n        if(s<0) z=-z-(z*z!=t);\n\
    \        if(a!=0) z+=k*a;\n        return b==1?z:fd(z,b);\n    }\n    int cmp(ll\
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
    \ part(pivot,b.xr+1,cv);\n    return right?ans:whole-ans;\n}\n// Clip one line\
    \ directly. This avoids AST compilation, hull construction\n// and repeated intersection\
    \ searches for a single half-plane.\ntemplate<bool M> Sums plane(Z a,Z h,Z c,Box\
    \ b) {\n    ll l=b.xl,r=b.xr+1;\n    auto rect=[&](ll i,ll j)->Sums {\n      \
    \  if(i>=j) return {};\n        if constexpr(!M) return {(Z(j)-i)*(Z(b.yr)-b.yl+1),0,0};\n\
    \        return line<M>(i,j,0,b.yr,1)-line<M>(i,j,0,Z(b.yl)-1,1);\n    };\n  \
    \  auto clamp_x=[&](Z x){return x<=l?l:x>=r?r:static_cast<ll>(x);};\n    if(h==0)\
    \ {\n        if(a==0) return c<=0?rect(l,r):Sums{};\n        if(a>0) return rect(l,clamp_x(fd(-c,a)+1));\n\
    \        return rect(clamp_x(-fd(c,a)),r);\n    }\n    bool invert=h<0;\n    if(invert)\
    \ {a=-a;h=-h;c=1-c;}\n    // floor((-a*x-c)/h) splits into empty, partial and\
    \ full columns.\n    auto cut=[&](ll y) {\n        Z t=h*y+c;\n        if(a==0)\
    \ return t<=0?l:r;\n        // a<0: first non-empty. a>0: first empty.\n     \
    \   if(a<0) return clamp_x(-fd(t,a));\n        return clamp_x(fd(-t,a)+1);\n \
    \   };\n    ll i=cut(b.yl),j=cut(b.yr);\n    Sums z=a<=0?rect(j,r):rect(l,j);\n\
    \    if(a>0) std::swap(i,j);\n    if(i<j) {\n        z+=line<M>(i,j,-a,-a*i-c,h);\n\
    \        if constexpr(M) z+=-line<M>(i,j,0,Z(b.yl)-1,1);\n        else z.count-=(Z(j)-i)*(Z(b.yl)-1);\n\
    \    }\n    return invert?rect(l,r)-z:z;\n}\ntemplate<bool M> Sums plane(const\
    \ Poly& t,Box b) {\n    return plane<M>(t.at(1,0),t.at(0,1),t.at(0,0),b);\n}\n\
    // If the query box and an axis-aligned ellipse share an integral centre,\n//\
    \ compute the positive quadrant once. Axis points need separate weights.\ninline\
    \ Sums symmetric_ellipse(Z a,Z b,Z c,ll xlim,ll ylim,ll cx,ll cy) {\n    if(c<0)\
    \ return {};\n    auto bound=[](Z r,ll cap) {\n        if(r>=Z(cap)*cap) return\
    \ cap;\n        return static_cast<ll>(detail::isqrt(r));\n    };\n    ll w=bound(c/a,xlim),h=bound(c/b,ylim);\n\
    \    ll full=bound((c-b*h*h)/a,w);\n    Z quadrant=Z(full)*h;\n    auto rad=[&](ll\
    \ x) {return c-a*x*x;};\n    auto scaled=[&](ll x,Z k) {\n        Z t=rad(x)*k*k;\n\
    \        return detail::isqrt(b==1?t:t/b);\n    };\n    auto diff=[&](ll x,ll\
    \ y,Z dy) {\n        // Compare sqrt(rad(y)) - dy*sqrt(b) with sqrt(rad(x)).\n\
    \        if(dy>=0) return -1;\n        Z t=rad(y);\n        return one(t+dy*dy*b-rad(x),-2*dy,t*b);\n\
    \    };\n    if(full<w) quadrant+=curve<false>(full+1,w+1,Shape::concave,scaled,diff).count;\n\
    \    Z n=4*quadrant+2*Z(w)+2*Z(h)+1;\n    return {n,n*cx,n*cy};\n}\ntemplate<bool\
    \ M> Sums solve(const Region& f,Box b,Engine mode) {\n    if(b.empty()) return\
    \ {};\n    b.check();\n    if(mode==Engine::automatic && f.root->op=='p' && !f.root->oracle)\
    \ {\n        auto& t=f.root->p;\n        if(f.root->surd) return plane<M>(f.root->surd->reduce(t,b),b);\n\
    \        if(t.linear()) return plane<M>(t,b);\n        if(t.c.size()<=5 && (b.xr-b.xl)%2==0\
    \ && (b.yr-b.yl)%2==0 &&\n           t.at(2,0)>0 && t.at(0,2)>0 && t.at(1,1)==0\
    \ && t.supported()) {\n            ll cx=std::midpoint(b.xl,b.xr),cy=std::midpoint(b.yl,b.yr);\n\
    \            Z a=t.at(2,0),h=t.at(0,2);\n            if(t.at(1,0)==-2*a*cx &&\
    \ t.at(0,1)==-2*h*cy) {\n                Z c=a*cx*cx+h*cy*cy-t.at(0,0);\n    \
    \            return symmetric_ellipse(a,h,c,b.xr-cx,b.yr-cy,M?cx:0,M?cy:0);\n\
    \            }\n        }\n        // A homogeneous conic in a single quadrant\
    \ reduces to a line.\n        if(t.c.size()==2 && t.at(2,0)<0 && t.at(0,2)>0 &&\n\
    \           (b.xl>=0 || b.xr<=0) && (b.yl>=0 || b.yr<=0)) {\n            Z u=-t.at(2,0),v=t.at(0,2),g=gcdz(u,v);\n\
    \            u=u/g; v=v/g;\n            auto [p,q]=sqrt_ratio(u*v,std::max(absz(Z(b.xl)),absz(Z(b.xr))));\n\
    \            return plane<M>(b.xl>=0?-p:p,b.yl>=0?q*v:-q*v,0,b);\n        }\n\
    \    }\n    Program g(f,b);\n    if(g.custom && g.p.size()==1 && mode!=Engine::columns)\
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
    \ return 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f,b)))\
    \ throw std::invalid_argument(\"expected linear 2-CNF\");\n    return lin.solve<false>().count;\n\
    }\ninline Z count_halfplanes(const Region& f,Box b) {\n    if(b.empty()) return\
    \ 0;\n    b.check();\n    detail::Linear lin(b);\n    if(!lin.compile(detail::Program(f,b))\
    \ || !lin.units || lin.complement)\n        throw std::invalid_argument(\"expected\
    \ intersection of half-planes\");\n    return lin.solve<false>().count;\n}\n}\n\
    using fast::count_halfplanes;\nusing fast::count_2cnf;\n} // lattice\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/lattice.hpp
  requiredBy:
  - tests/lattice.cpp
  - geometry/lattice.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/lattice.hpp
layout: document
title: "\u4E0D\u7B49\u5F0F\u3092\u6E80\u305F\u3059\u683C\u5B50\u70B9\u306E\u500B\u6570\
  \u30FB\u5EA7\u6A19\u548C"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 格子点を探す閉じた長方形と、座標 x,y に対する条件の論理式が与えられます。

### 求めるもの

- 条件を満たす整数の組 (x,y) の個数を求めます。必要なら x 座標の総和と y 座標の総和も返します。

## 制約（適用条件）

- 長方形の四辺は含みます。境界の等号は、指定した比較演算に従います。
- 扱える式・計算量は一次式、曲線、汎用凸・凹関数で異なります。任意の曲線を一律に高速化するものではありません。

## API

```cpp
#include "fast/geometry/lattice.hpp"
using namespace lattice;
```

### 床関数和

区間は **半開区間 `[l, r)`**。戻り値は `Z`。<br>
分子や分母が負でも、負の無限大に向かって切り下げる。

| 関数 | 床を取る式 |
| --- | --- |
| `floor_sum(l,r,a,b,m)` | $(ai+b)/m$ |
| `sqrt_floor_sum(l,r,D)` | $i\sqrt D$ |
| `floor_sum(l,r,expr)` | 一次式 `expr` |
| `quadratic_floor_sum(l,r,a,b,c,m)` | $(ai^2+bi+c)/m$ |
| `convex_floor_sum(l,r,shape,floor_k,diff)` | 凸・凹関数 |

一次の床関数和には Euclid 型のアルゴリズムを使う。<br>
整数演算の回数は $O(\log(2+|m|))$。

### 格子点

`Box(x_min, x_max, y_min, y_max)` は **両端を含む**。

| 関数 | 用途 |
| --- | --- |
| `count_points(region,box)` | 点数 |
| `sum_points(region,box)` | 点数と座標和 |
| `contains(region,x,y)` | 一点の所属判定 |
| `count_halfplanes(region,box)` | 半平面の共通部分 |
| `count_2cnf(region,box)` | 一次の 2-CNF など |

`sum_points` は `{count, sum_x, sum_y}` を返す。<br>
`contains` の戻り値は `bool`。

次の4関数は、従来どおり `fast::` を付けても呼び出せる。<br>
どちらの書き方でも実行速度は変わらない。

- `fast::floor_sum`
- `fast::quadratic_floor_sum`
- `fast::count_halfplanes`
- `fast::count_2cnf`

## 二次無理数を含む一次式

`sqrt_expr(D)` で平方根を含む係数を指定できる。

```cpp
using namespace lattice;
auto x = X(), y = Y();
auto a = sqrt_expr(2);
auto p = (a + 1)*x + (2 - a)*y <= 3*a + 4;
auto q = y > sqrt_expr(3)*x;
auto n = count_points(
    p && q, {-1000, 1000, -1000, 1000}
);

auto f = ((2*x + 3)*sqrt_expr(5) + 3*x - 2) / 7;
auto z = floor_sum(-100, 101, f);
```

### 使える式

- `sqrt_expr(D)` は非負整数 $D$ の正確な平方根を表す。<br>
  完全平方数は整数に簡約する。
- `isqrt(D)` は平方根の床を整数で返す。
- 同じ二次体に属する √8 と √2 は、1つの式に書ける。<br>
  √2 と √3 は別々の比較に分け、論理演算で組み合わせる。
- `floor_sum(l,r,expr)` の変数には `X()` を使う。<br>
  分母は定数に限り、定義域に穴がある式には使えない。

独立な根号を1つの算術式に混ぜると `std::invalid_argument`。<br>
無理数を含む分子が展開後に一次を超える場合も同じ。<br>
負の数の平方根を指定すると `std::domain_error`。

### 有理数への変換

比較式を $P(x,y)+Q(x,y)\sqrt D\leq 0$ とする。<br>
$P,Q$ は整数係数の一次式で、$H=\max |Q|$ は箱の四隅で求まる。

1. 連分数の隣接する近似分数の行列式は ±1 になる。
2. 分母が初めて $H$ を超える中間近似分数を選ぶ。
3. この分数と $\sqrt D$ の間に、分母が $H$ 以下の有理数はない。<br>
   選んだ分数自体も、分母が $H$ 以下の有理数とは一致しない。

したがって全格子点で $-P/Q$ との大小関係が保たれる。<br>
$Q=0$ の点では $P$ だけで判定できる。

変換は箱ごとに行うため、異なる `Box` に同じ `Region` を使える。<br>
整数平方根を計算した後の処理は $O(\log H)$ ステップ。

例えば `sqrt_floor_sum(1, N+1, A)` では H = N となる。
N が正で A が非平方なら、最後の分母は N を初めて超える中間近似分数のもので、高々 2N。
A が完全平方なら分母は 1 で済む。
そのため、変換後の一次床関数和まで含めて、整数平方根 1 回と
$O(\log N)$ 回の整数演算で計算できる。

単独の `v*y*y <= u*x*x`（$u,v>0$）も、<br>
各軸の符号が決まる箱なら一次式に変換する。

## 使い方

```cpp
#include <iostream>
#include "fast/geometry/lattice.hpp"

int main() {
    using namespace lattice;
    const auto x = X(), y = Y();
    const auto disk = sq(x) + sq(y) <= 25;
    const auto hole = sq(x - 1) + 4*sq(y) <= 4;
    const auto region = disk && !hole;

    const Box box{-5, 5, -5, 5};
    const Z n = count_points(region, box);
    const auto s = sum_points(region, box);
    std::cout << str(n) << ' '
              << str(s.sum_x) << ' '
              << str(s.sum_y) << '\n';
}
```

### 式と論理演算

- `X()`、`Y()` に整数定数との四則演算、`sq(t)`、`pow(t,n)` を使える。
- 有理定数は `rat(p,q)` で表す。<br>
  `1/2` は C++ の整数除算で 0 になるので、`rat(1,2)` と書く。
- 比較演算は `< <= > >= == !=`。<br>
  `&&`（積）、`||`（和）、`!`（補集合）、`^`（対称差）で合成できる。<br>
  式の構築時には短絡評価を行わず、両辺を使う。

分母が 0 の点では、**その比較条件が偽**になる。<br>
否定すると真になるため、次の2つは `x = 0` で異なる。

```cpp
auto p = !(y <= 1/x);  // x = 0 で真
auto q = y > 1/x;      // x = 0 で偽
```

### 領域の宣言例

```cpp
const auto ellipse = 4*sq(x) + 9*sq(y) <= 36;
const auto parabola = y >= sq(x - 2) - 3;
const auto hyperbola = sq(y) - sq(x) >= 1;
const auto rational =
    (x != 1) && (y <= (x + 2) / (x - 1));
const auto linear2 =
    (y <= 2*x + 1 || x < 0) &&
    (y >= x || !(y <= 0));
const auto region =
    (ellipse && !parabola) ||
    (hyperbola && rational);
```

## 計算方法と使い分け

### 半平面と 2-CNF

単一の半平面は箱との交差を直接計算する。<br>
点数だけの一次床関数和では、中間値の上限から演算幅を選ぶ。<br>
64・128 ビットの反復法で収まらない場合は、より広い整数を使う。

- **半平面の共通部分**<br>
  $N$ 個の条件を $O(N\log N)$ でソートし、上下の直線包絡線を作る。<br>
  包絡線の切り替わりごとに整数二分探索と床関数和を使う。
- **一次式の 2-CNF**<br>
  直線の上下関係が変わる位置をイベントとして処理する。<br>
  直線の組を列挙するため、イベント数は最大 $O(N^2)$。<br>
  別途、交点探索・ソート・各区間の床関数和が必要になる。

`count_halfplanes` は半平面の共通部分に使う。<br>
`count_2cnf` は各節が1〜2リテラルの 2-CNF や、単純な和集合に使う。<br>
任意の論理式を 2-CNF に変換する機能はない。対象外の構文は例外になる。

### 曲線と列走査

円・楕円・放物線・双曲線では、比較を整数多項式に直す。<br>
根の上下関係が変わらない区間をまとめて走査する。<br>
処理時間は境界の本数・次数・交点数と、各区間の分割数に依存する。

- 円や軸に平行な楕円の中心が整数座標で、箱の中心と一致する場合、<br>
  第一象限に当たる部分と軸上を数え、残りの3象限には対称性を使う。
- 曲線の近似帯の両端は、線形合同式の余りが帯の幅未満になる<br>
  最初の位置を、Euclid 型の再帰で両方向から求める。

曲線処理の対象外の式では、列ごとに符号の変化を探す。<br>
式のサイズと次数が一定でも、走査方向の列数に比例する。<br>
列内の全格子点を列挙する必要はない。

### 計算方法の指定

| 第3引数 | 動作 |
| --- | --- |
| `Engine::automatic` | 自動選択（既定） |
| `Engine::curves` | 曲線処理。対象外の形は例外 |
| `Engine::columns` | 列ごとに処理。比較検証にも使える |

曲線処理では、各比較を展開した後に次のいずれかを満たす必要がある。

- 全次数が 2 以下。
- 掃引軸に直交する変数について一次以下。

必要に応じて x 軸と y 軸を交換する。<br>
有理式では分母の符号も条件に含め、展開後の形で判定する。

## 一般の凸・凹関数

`below(shape, floor_k, diff)` は `y <= f(x)` を表す。<br>
区間全体で凸または凹と分かっている関数について、<br>
次の2つの値を正確に計算するコールバックを渡す。

- `floor_k(x,k)` は正整数 $k$ に対する $\lfloor k f(x)\rfloor$。
- `diff(x,y,dy)` は $f(y)-f(x)-dy$ の符号（−1・0・1）。<br>
  ここでの `x` と `y` はともに関数の引数。

```cpp
// f(x) = (x^2 + 1)/3
const auto f = [](ll x) { return Z(x)*x + 1; };
const auto region = below(
    Shape::convex,
    [f](ll x, Z k) {
        return floor_div(k*f(x), 3);
    },
    [f](ll x, ll y, Z dy) {
        return sign(f(y) - f(x) - 3*dy);
    }
);
const auto n = count_points(
    region, {-100, 100, 0, 100}
);
```

単独のコールバック条件やその否定は曲線としてまとめて処理できる。<br>
他の条件と混ぜると通常は列走査になる。<br>
任意の凸関数で、座標幅に対する劣線形時間を保証するわけではない。

## 整数範囲・ビルド

GCC / Clang の C++20 で使える。AVX2 は不要。<br>
`daily/` や他のライブラリヘッダーには依存しない。

### 座標

座標は `long long`。空の `Box` の点数は 0。<br>
空でない場合は次の制約がある。

- x と y の上端には `LLONG_MAX` を指定できない。
- y の下端には `LLONG_MIN` を指定できない。
- 各軸の格子点数は `LLONG_MAX` 以下。

### 計算用の整数型

既定の `Z` は通常、符号付き 128 ビットで演算する。<br>
収まらない演算や大きな値だけを符号付き 256 ビットで処理する。<br>
値が小さくなれば、再び 128 ビットの演算に戻る。

式の構築時から自動で切り替わり、結果も 256 ビットのまま出力できる。

- 値の範囲は $[-2^{255},2^{255}-1]$。
- 中間値が範囲を超えると `std::overflow_error`。
- `Z` 自体のゼロ除算は `std::domain_error`。
- 長い積は `Z(a)*b*c` と書き、組み込み型での先行オーバーフローを避ける。

さらに大きい中間値を扱う場合は、次の順で Boost.Multiprecision を有効にする。

```cpp
#define EEZ_LATTICE_BIGINT
#include "fast/geometry/lattice.hpp"
```

複数の翻訳単位で使う場合は定義をそろえる。<br>
出力の `str(z)` はどちらのモードでも同じ。
