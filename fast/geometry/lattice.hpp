#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/lattice.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/lattice.hpp.html
// C++20, GCC/Clang. All entry points are in namespace lattice.
// Totals on [l,r): floor_sum(l,r,a,b,m), floor_sum(l,r,expr),
// sqrt_floor_sum(l,r,D), quadratic_floor_sum(l,r,a,b,c,m), convex_floor_sum.
// Closed box: count_points(region,box), sum_points(region,box), contains.
// Example: auto x=X(), y=Y(); auto region=(y<=sqrt_expr(2)*x)&&(x>0);
// See docs/geometry/lattice.md for the API, exactness and numeric limits.
#include <algorithm>
#include <array>
#include <climits>
#include <ostream>
#include <cstdint>
#include <compare>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#ifdef EEZ_LATTICE_BIGINT
#include <boost/multiprecision/cpp_int.hpp>
#endif

namespace lattice {
using ll = long long;
#ifdef EEZ_LATTICE_BIGINT
using Z = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,
                                       boost::multiprecision::et_off>;
inline std::string str(const Z& a) { return a.str(); }
#else
// Two's complement. Values that fit in signed 128 bits use native arithmetic;
// only overflowing operations or wide operands enter the checked limb code.
struct Z {
    using I = __int128_t;
    using U = __uint128_t;
    using W = std::uint64_t;
    static constexpr U top=U(1)<<127;
    U lo=0,hi=0;

    constexpr Z()=default;
    template<class T> requires (std::is_integral_v<T> || std::is_same_v<T,I> || std::is_same_v<T,U>)
    constexpr Z(T x):lo(U(x)),hi(0) {
        if constexpr(std::is_signed_v<T> || std::is_same_v<T,I>) hi=U(I(x)>>127);
    }
    constexpr bool fits128() const {return hi==U(I(lo)>>127);}
    constexpr bool negative() const {return I(hi)<0;}
    explicit operator ll() const {
        if(!fits128() || I(lo)<LLONG_MIN || I(lo)>LLONG_MAX)
            throw std::overflow_error("lattice: long long conversion");
        return ll(lo);
    }
    friend bool operator==(Z,Z)=default;
    friend auto operator<=>(Z a,Z b) {
        if(a.hi!=b.hi) return I(a.hi)<=>I(b.hi);
        return a.lo<=>b.lo;
    }
private:
    [[noreturn]] static void fail() {throw std::overflow_error("lattice: signed 256-bit overflow, use EEZ_LATTICE_BIGINT");}
    constexpr Z(U l,U h):lo(l),hi(h){}
    constexpr Z negbits() const {return Z(-lo,~hi+(lo==0));}
    constexpr Z mag() const {return negative()?negbits():*this;}
    static Z signed_mag(Z t,bool neg) {
        if(t.hi>=top && !(neg && t.hi==top && t.lo==0)) fail();
        return neg?t.negbits():t;
    }
    static U upper(U x,U y) {
        U a=W(x), b=x>>64, c=W(y), d=y>>64;
        U t=b*c+(a*c>>64);
        return b*d+(t>>64)+((a*d+W(t))>>64);
    }
    [[gnu::noinline]] static Z mulwide(Z x,Z y) {
        Z a=x.mag(), b=y.mag();
        if(a.hi && b.hi) fail();
        U hi=upper(a.lo,b.lo), t;
        if((a.hi || b.hi) &&
           (__builtin_mul_overflow(a.hi?a.hi:b.hi,a.hi?b.lo:a.lo,&t) ||
            __builtin_add_overflow(hi,t,&hi))) fail();
        return signed_mag(Z(a.lo*b.lo,hi),x.negative()!=y.negative());
    }
    static int bits128(U x) {
        if(W(x>>64)) return 128-__builtin_clzll(W(x>>64));
        return x?64-__builtin_clzll(W(x)):0;
    }
    // Unsigned long division. Normalize once, then shift a limb pair.
    [[gnu::noinline]] static Z divwide(Z x,Z y,Z& rem) {
        Z a=x.mag(), b=y.mag(), q;
        if(b.hi==0 && b.lo<=UINT64_MAX) {
            U d=b.lo, t=(a.hi%d<<64)|(a.lo>>64);
            U u=(t%d<<64)|W(a.lo);
            q=Z((t/d<<64)|(u/d),a.hi/d);
            a=Z(u%d);
        } else {
            int s=a.bits()-b.bits();
            if(s>=128) b=Z(0,b.lo<<(s-128));
            else if(s>0) b=Z(b.lo<<s,(b.hi<<s)|(b.lo>>(128-s)));
            for(;s>=0;--s) {
                bool ge=a.hi>b.hi || (a.hi==b.hi && a.lo>=b.lo);
                if(ge) a=Z(a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo));
                q=Z((q.lo<<1)|ge,(q.hi<<1)|(q.lo>>127));
                b=Z((b.lo>>1)|(b.hi<<127),b.hi>>1);
            }
        }
        rem=x.negative()?a.negbits():a;
        return signed_mag(q,x.negative()!=y.negative());
    }
public:
    int bits() const {return hi?128+bits128(hi):bits128(lo);}
    friend Z operator+(Z a,Z b) {
        I t;
        if(a.fits128() && b.fits128() && !__builtin_add_overflow(I(a.lo),I(b.lo),&t)) return t;
        U l=a.lo+b.lo,h=a.hi+b.hi+(l<a.lo);
        if(((h^a.hi)&(h^b.hi))&top) fail();
        return Z(l,h);
    }
    friend Z operator-(Z a,Z b) {
        I t;
        if(a.fits128() && b.fits128() && !__builtin_sub_overflow(I(a.lo),I(b.lo),&t)) return t;
        U l=a.lo-b.lo,h=a.hi-b.hi-(a.lo<b.lo);
        if(((h^a.hi)&(a.hi^b.hi))&top) fail();
        return Z(l,h);
    }
    friend Z operator*(Z a,Z b) {
        I t;
        if(a.fits128() && b.fits128() && !__builtin_mul_overflow(I(a.lo),I(b.lo),&t)) return t;
        return mulwide(a,b);
    }
    friend Z operator-(Z a) {
        if(a.hi==top && a.lo==0) fail();
        return a.negbits();
    }
    static Z divmod(Z a,Z b,Z& rem) {
        if(b==0) throw std::domain_error("lattice: zero divisor");
        if(a.fits128() && b.fits128() && !(a.lo==top && I(b.lo)==-1)) {
            I x=I(a.lo), y=I(b.lo);
            rem=x%y;
            return x/y;
        }
        return divwide(a,b,rem);
    }
    friend Z operator/(Z a,Z b) {Z rem; return divmod(a,b,rem);}
    friend Z operator%(Z a,Z b) {Z rem; divmod(a,b,rem); return rem;}
    Z& operator+=(Z x) {return *this=*this+x;}
    Z& operator-=(Z x) {return *this=*this-x;}
    Z& operator*=(Z x) {return *this=*this*x;}
};
inline std::string str(Z a) {
    std::string s;
    bool neg=a<0;
    do {
        Z rem;
        a=Z::divmod(a,10,rem);
        ll d=static_cast<ll>(rem);
        s+=char('0'+(d<0?-d:d));
    } while(a!=0);
    if(neg) s+='-';
    std::reverse(s.begin(),s.end());
    return s;
}
#endif
inline std::ostream& print(std::ostream& o,const Z& z) { return o<<str(z); }
#ifndef EEZ_LATTICE_BIGINT
inline std::ostream& operator<<(std::ostream& o,Z z) { return print(o,z); }
#endif
struct Sums {
    Z count=0, sum_x=0, sum_y=0;
    Sums& operator+=(const Sums& b) {
        count+=b.count; sum_x+=b.sum_x; sum_y+=b.sum_y; return *this;
    }
    friend Sums operator+(Sums a,const Sums& b) { return a+=b; }
    friend Sums operator-(Sums a) { return {-a.count,-a.sum_x,-a.sum_y}; }
    friend Sums operator-(Sums a,Sums b) { return a+(-b); }
};
enum class Shape { convex, concave };
namespace detail {
inline int sg(Z a) { return (a>0)-(a<0); }
inline Z absz(Z a) { return a<0?-a:a; }
inline Z fd(Z a,Z b) {
#ifdef EEZ_LATTICE_BIGINT
    Z q=a/b, r=a%b;
#else
    Z r, q=Z::divmod(a,b,r);
#endif
    return q-((r!=0)&&((a<0)!=(b<0)));
}
inline Z tri(Z a) { return a%2==0 ? a/2*(a+1) : a*((a+1)/2); }
inline Z gcdz(Z a,Z b) {
    a=absz(a); b=absz(b);
    while(b!=0) { Z c=a%b; a=b; b=c; }
    return a;
}
inline Z isqrt(Z a) {
    if(a<0) throw std::domain_error("lattice: negative radicand");
    if(a<2) return a;
#ifdef EEZ_LATTICE_BIGINT
    return boost::multiprecision::sqrt(a);
#else
    int shift=(a.bits()+1)/2;
    if(a.hi==0) {
        Z::U r=Z::U(1)<<shift;
        for(;;) { Z::U t=(r+a.lo/r)/2; if(t>=r) return r; r=t; }
    }
    Z r=shift==128 ? Z(Z::U(1)<<127)*2 : Z(Z::U(1)<<shift);
    for(;;) { Z t=(r+a/r)/2; if(t>=r) return r; r=t; }
#endif
}
template<class Pred> ll first(ll a,ll b,Pred pred) {
    while(a<b) { ll m=std::midpoint(a,b); if(pred(m)) b=m; else a=m+1; }
    return a;
}
inline void span_ok(ll l,ll r) {
    if(l>r || Z(r)-l>LLONG_MAX) throw std::invalid_argument("lattice: invalid interval");
}
// Moments of t_i=floor((a*i+b)/m), i in [0,n): sum t, sum i*t, sum T(t).
template<bool Moments> Sums euclid(Z n,Z a,Z b,Z m) {
    if(n<=0) return {};
    Z p=fd(a,m), q=fd(b,m);
    a-=p*m; b-=q*m;
    Z h=(a*(n-1)+b)/m;
    Sums u;
    if(h>0) {
        auto g=euclid<Moments>(h,m,m+a-1-b,a);
        u.count=n*h-g.count;
        if constexpr(Moments) {
            u.sum_x=tri(n-1)*h-g.sum_y+g.count;
            u.sum_y=n*tri(h)-g.sum_x-g.count;
        }
    }
    Z t=tri(n-1);
    if constexpr(Moments) {
        Z t2=t*(2*n-1)/3;
        u.sum_y+=p*u.sum_x+q*u.count+tri(q)*n+p*q*t;
        if(p!=0) u.sum_y+=p*p*(t2-t)/2+tri(p)*t;
        u.sum_x+=p*t2+q*t;
    }
    u.count+=p*t+q*n;
    return u;
}
// Count-only kernel. After normalization, the total fits in n^2.
// Each division supplies the quotient and remainder for the next rotation.
#ifndef EEZ_LATTICE_BIGINT
template<class U> inline Z::U reduced_sum(U n,U a,U b,U m) {
    Z::U ans=0;
    while(a) {
        U y=a*n+b;
        if(y<m) break;
        n=y/m; b=y%m;
        std::swap(a,m);
        ans+=Z::U(n)*(n-1)/2*(a/m);
        a%=m;
        if(b>=m) {ans+=Z::U(n)*(b/m); b%=m;}
    }
    return ans;
}
inline bool native_sum(ll n,const Z& a,const Z& b,const Z& m,Z& ans) {
    using I=Z::I; using U=Z::U;
    if(!a.fits128() || !b.fits128() || !m.fits128() || m<=0) return false;
    I x=I(a.lo),y=I(b.lo),z=I(m.lo),p=x/z,q=y/z;
    x%=z; y%=z;
    if(x<0) {--p;x+=z;}
    if(y<0) {--q;y+=z;}
    U u=U(n);
    if(m.lo>UINT64_MAX && m.lo>~U(0)/(u+1)) return false;
    U h=m.lo<=UINT64_MAX/(u+1)
        ? reduced_sum<std::uint64_t>(n,x,y,z)
        : reduced_sum<U>(u,x,y,z);
    I t,s;
    if(__builtin_mul_overflow(p,I(u*(u-1)/2),&t) ||
       __builtin_mul_overflow(q,I(n),&s) || __builtin_add_overflow(t,s,&t) ||
       __builtin_add_overflow(t,I(h),&t)) return false;
    ans=t;
    return true;
}
#endif

// First i in [0,n) with (a*i+b) mod m < width, or n if none.
// Reflect a large step, then recurse on the first value after each wrap.
// The reflected step is at most m/2. Inputs are normalized and n*m fits U.
template<class U> inline U first_hit(U n,U a,U b,U m,U width) {
    if(!n || b<width) return 0;
    if(!a) return n;
    if(a>m-a) {a=m-a; b=m-b+width-1;}
    U wraps=(a*(n-1)+b)/m;
    if(!wraps) return n;
    U j=first_hit(wraps,(a-m%a)%a,(a-(m-b)%a)%a,a,width);
    if(j==wraps) return n;
    return ((j+1)*m-b-1)/a+1;
}
// The intercept b is local to x=l.
template<bool M> Sums line(ll l,ll r,Z a,Z b,Z d) {
    if(d<0) { a=-a; b=-b; d=-d; }
#ifndef EEZ_LATTICE_BIGINT
    if constexpr(!M) {
        Z z;
        if(native_sum(r-l,a,b,d,z)) return {z,0,0};
    }
#endif
    auto s=euclid<M>(Z(r)-l,a,b,d);
    if constexpr(M) s.sum_x+=Z(l)*s.count;
    return s;
}
template<bool M> Sums col(ll x,Z y) {
    if constexpr(M) return {y,Z(x)*y,tri(y)};
    return {y,0,0};
}
// An affine strip (lower,upper] of area < 1/2 contains only collinear
// lattice points. Locate the two extreme points by prefix counts.
// The caller supplies exact floor(k*f(x)) and sign(f(b)-f(a)-dy).
template<bool M,class Floor,class Diff>
Sums curve(ll l,ll r,Shape shape,const Floor& floor_k,const Diff& diff) {
    if(l>=r) return {};
    if(r-l<9) {
        Sums s;
        for(ll x=l;x<r;++x) s+=col<M>(x,floor_k(x,Z(1)));
        return s;
    }
    ll w=r-1-l, mid=l+w/2;
    // Cheap rejection before asking a sqrt oracle for a wide fixed-point value.
    if(w>65536) {
        Z a=floor_k(l,Z(1)), b=floor_k(r-1,Z(1)), c=floor_k(mid,Z(1));
        if(absz((c-a)*w-(b-a)*(mid-l))>2*Z(w)) {
            ll split=std::midpoint(l,r);
            return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);
        }
    }
    Z k=Z(64)*w;
    Z u=floor_k(l,k), v=floor_k(r-1,k), z=floor_k(mid,k);
    Z a=v-u, b=u*w, d=k*w;
    Z error=absz((z-u)*w-a*(mid-l));
    // Midpoint chord gap bounds the maximum gap by w/floor(w/2).
    // The scaled samples each have <1 error; padding by 12 is sufficient.
    if(error>2*Z(w)) {
        ll split=std::midpoint(l,r);
        return curve<M>(l,split,shape,floor_k,diff)+curve<M>(split,r,shape,floor_k,diff);
    }
    Z lo=b-12*Z(w), hi=b+12*Z(w);
    Sums ans=line<M>(l,r,a,lo,d);
    auto top=[&](ll x){return fd(hi+a*(x-l),d);};
    ll x0=r,x1=r;
#ifndef EEZ_LATTICE_BIGINT
    if(d.fits128() && d.lo<=(~Z::U(0))/Z::U(r-l)) {
        Z aa=a%d, bb=hi%d;
        if(aa<0) aa+=d;
        if(bb<0) bb+=d;
        auto ends=[&]<class U>(U m) {
            U step=U(aa.lo), b0=U(bb.lo), len=U(r-l), width=U(24)*w;
            U i=first_hit(len,step,b0,m,width);
            x0=l+ll(i);
            if(i==len) return;
            U b1=(step*(len-1)+b0)%m;
            x1=r-1-ll(first_hit(len,step?m-step:U(0),b1,m,width));
        };
        if(d.lo<=UINT64_MAX/Z::U(r-l)) ends(std::uint64_t(d.lo));
        else ends(d.lo);
        if(x0==r) return ans;
    } else
#endif
    {
        auto pref=[&](ll e) {
            return line<false>(l,e,a,hi,d).count-line<false>(l,e,a,lo,d).count;
        };
        Z total=pref(r);
        if(total==0) return ans;
        auto at=[&](Z id){return first(l,r,[&](ll x){return pref(x+1)>=id;});};
        x0=at(1); x1=total==1?x0:at(total);
    }
    Z y0=top(x0);
    if(x0==x1) {
        if(floor_k(x0,Z(1))>=y0) ans+={1,M?Z(x0):Z(0),M?y0:Z(0)};
        return ans;
    }
    Z dy=top(x1)-y0;
    ll n=static_cast<ll>(gcdz(x1-x0,dy))+1;
    ll dx=(x1-x0)/(n-1); dy=dy/(n-1);
    auto X=[&](ll i){return x0+i*dx;};
    auto ok=[&](ll i){return floor_k(X(i),Z(1))>=y0+dy*i;};
    auto add=[&](ll i,ll j) {
        Z len=j-i;
        ans.count+=len;
        if constexpr(M) {
            Z t=tri(j-1)-tri(i-1);
            ans.sum_x+=len*x0+t*dx; ans.sum_y+=len*y0+t*dy;
        }
    };
    bool cv=shape==Shape::convex;
    if(ok(0)==!cv && ok(n-1)==!cv) {
        if(!cv) add(0,n);
        return ans;
    }
    ll p=first(0,n-1,[&](ll i){
        int c=diff(X(i),X(i+1),dy);
        return cv?c>=0:c<=0;
    });
    auto inner=[&](ll i){return ok(i)!=cv;};
    ll i=first(0,p,inner);
    ll j=first(p,n,[&](ll t){return !inner(t);});
    if(cv) { add(0,i); add(j,n); }
    else add(i,j);
    return ans;
}
} // detail
inline Z floor_div(Z a,Z b) {
    if(b==0) throw std::domain_error("lattice: zero divisor");
    return detail::fd(a,b);
}
inline int sign(Z a) {return detail::sg(a);}
inline Z isqrt(Z a) {return detail::isqrt(a);}
template<class Floor,class Diff>
Z convex_floor_sum(ll l,ll r,Shape shape,const Floor& floor_k,const Diff& diff) {
    detail::span_ok(l,r);
    return detail::curve<false>(l,r,shape,floor_k,diff).count;
}
namespace fast {
inline Z floor_sum(ll l,ll r,Z a,Z b,Z m) {
    detail::span_ok(l,r);
    if(m==0) throw std::domain_error("lattice: zero divisor");
    return detail::line<false>(l,r,a,a*l+b,m).count;
}
inline Z quadratic_floor_sum(ll l,ll r,Z a,Z b,Z c,Z m) {
    using namespace detail;
    if(m==0) throw std::domain_error("lattice: zero divisor");
    if(a==0) return floor_sum(l,r,b,c,m);
    auto f=[&](ll x){return (a*x+b)*x+c;};
    return convex_floor_sum(l,r,sg(a)==sg(m)?Shape::convex:Shape::concave,
        [&](ll x,Z k){return fd(k*f(x),m);},
        [&](ll x,ll y,Z dy){return sg(f(y)-f(x)-dy*m)*sg(m);});
}
}
} // lattice
#include <map>
#include <memory>
#include <functional>
#include <unordered_map>

namespace lattice {
struct Box {
    ll xl,xr,yl,yr; // inclusive
    Box(ll x0,ll x1,ll y0,ll y1):xl(x0),xr(x1),yl(y0),yr(y1){}
    bool empty() const { return xl>xr || yl>yr; }
    void check() const {
        if(empty()) return;
        if(xr==LLONG_MAX || yr==LLONG_MAX || yl==LLONG_MIN)
            throw std::invalid_argument("lattice: no room for sentinel");
        detail::span_ok(xl,xr+1); detail::span_ok(yl,yr+1);
    }
};
namespace detail {
// Dense univariate coefficients in increasing order.
struct U {
    std::vector<Z> c;
    U()=default;
    explicit U(Z t) { if(t!=0) c.push_back(t); }
    void trim() { while(!c.empty() && c.back()==0) c.pop_back(); }
    int deg() const { return int(c.size())-1; }
    Z operator[](int i) const { return i>deg()?Z(0):c[i]; }
    Z eval(Z x) const {
        if(c.empty()) return 0;
        Z r=c.back();
        for(int i=deg()-1;i>=0;--i) r=r*x+c[i];
        return r;
    }
    friend U operator+(U a,const U& b) {
        a.c.resize(std::max(a.c.size(),b.c.size()));
        for(int i=0;i<=b.deg();++i) a.c[i]+=b.c[i];
        a.trim(); return a;
    }
    friend U operator-(U a) { for(Z& t:a.c)t=-t; return a; }
    friend U operator-(U a,const U& b) { return a+(-b); }
    friend U operator*(const U& a,const U& b) {
        U r;
        if(a.deg()<0 || b.deg()<0) return r;
        r.c.resize(a.deg()+b.deg()+1);
        for(int i=0;i<=a.deg();++i) for(int j=0;j<=b.deg();++j) r.c[i+j]+=a.c[i]*b.c[j];
        return r;
    }
    friend U operator*(U a,Z k) { for(auto& t:a.c)t*=k; a.trim(); return a; }
    U deriv() const {
        U r;
        for(int i=1;i<=deg();++i) r.c.push_back(c[i]*i);
        return r;
    }
    U delta() const {
        U r;
        for(int i=deg();i>=0;--i) {
            r.c.insert(r.c.begin(),Z(0));
            for(int j=0;j<r.deg();++j) r.c[j]+=r.c[j+1];
            r.c[0]+=c[i];
        }
        return r-*this;
    }
};
inline void uniq(std::vector<ll>& v) {
    std::sort(v.begin(),v.end()); v.erase(std::unique(v.begin(),v.end()),v.end());
}
// Isolate changes of sign on INTEGERS via forward differences, including tangencies.
inline void cuts(const U& p,ll l,ll r,std::vector<ll>& out) {
    if(p.deg()<1 || r-l<2) return;
    std::vector<ll> v{l,r-1};
    if(p.deg()>1) cuts(p.delta(),l,r-1,v);
    uniq(v);
    for(size_t i=1;i<v.size();++i) {
        ll a=v[i-1], b=v[i];
        int s=sg(p.eval(a)), t=sg(p.eval(b));
        if(s==t) continue;
        int dir=t>s?1:-1;
        ll u=first(a,b,[&](ll x){return sg(p.eval(x))!=s;});
        out.push_back(u);
        if(s*t<0 && p.eval(u)==0)
            out.push_back(first(u,b,[&](ll x){return sg(p.eval(x))==dir;}));
    }
}
struct Poly {
    std::map<std::pair<int,int>,Z> c;
    Poly()=default;
    explicit Poly(Z v,int i=0,int j=0) { if(v!=0) c[{i,j}]=v; }
    void add(int i,int j,Z v) {
        auto k=std::pair{i,j};
        if((c[k]+=v)==0) c.erase(k);
    }
    bool constant() const { return c.empty() || c.rbegin()->first==std::pair{0,0}; }
    Z at(int i,int j) const { auto it=c.find({i,j}); return it==c.end()?Z(0):it->second; }
    bool linear() const {
        for(auto& [ij,v]:c) if(ij.first+ij.second>1) return false;
        return true;
    }
    bool supported() const {
        for(auto& [ij,v]:c) if(ij.second>1 && ij.first+ij.second>2) return false;
        int d=0;
        for(auto& [ij,v]:c) d=std::max(d,ij.first+ij.second);
        return d<=2 || at(0,2)==0;
    }
    friend Poly operator+(Poly a,const Poly& b) {
        for(auto& [ij,v]:b.c) a.add(ij.first,ij.second,v);
        return a;
    }
    friend Poly operator-(Poly a) { for(auto& [ij,v]:a.c) v=-v; return a; }
    friend Poly operator-(Poly a,const Poly& b) { return a+(-b); }
    friend Poly operator*(const Poly& a,const Poly& b) {
        Poly r;
        for(auto& [ij,u]:a.c) for(auto& [kl,v]:b.c)
            r.add(ij.first+kl.first,ij.second+kl.second,u*v);
        return r;
    }
    U coeff(int j) const {
        U p;
        for(auto& [ij,v]:c) if(ij.second==j) {
            p.c.resize(ij.first+1); p.c[ij.first]=v;
        }
        return p;
    }
    U column(ll x) const {
        U p;
        int d=-1;
        for(auto& [ij,v]:c) d=std::max(d,ij.second);
        for(int j=0;j<=d;++j) p.c.push_back(coeff(j).eval(x));
        p.trim(); return p;
    }
};
struct Oracle {
    Shape shape;
    std::function<Z(ll,Z)> floor_k;
    std::function<int(ll,ll,Z)> diff;
};
// Neighbouring continued-fraction convergents have determinant +/-1.
// Stop at a semiconvergent with H < q <= 2H. No rational of denominator
// <=H can lie between it and sqrt(D), even at the chosen rational endpoint.
template<class T> std::pair<Z,Z> sqrt_ratio_impl(T d,T root,T h) {
    T u=0,v=1,a=root, p0=1,q0=0,p=root,q=1;
    for(;;) {
        u=a*v-u; v=(d-u*u)/v; a=(root+u)/v;
        T cap=(h-q0)/q;
        if(a>cap) {
            T k=cap+1;
            return {p0+k*p,q0+k*q};
        }
        T pn=p0+a*p,qn=q0+a*q;
        p0=p; q0=q; p=pn; q=qn;
    }
}
inline std::pair<Z,Z> sqrt_ratio(Z d,Z h) {
    Z root=detail::isqrt(d);
    if(root*root==d || h==0) return {root,1};
    if(d<=INT32_MAX && h<=1000000000000LL)
        return sqrt_ratio_impl<ll>(static_cast<ll>(d),static_cast<ll>(root),static_cast<ll>(h));
    return sqrt_ratio_impl<Z>(d,root,h);
}
struct Surd {
    Poly coeff;
    Z d;
    Poly reduce(const Poly& p,Box box) const {
        Z x=coeff.at(1,0),y=coeff.at(0,1),c=coeff.at(0,0);
        Z xmax=x*(x>=0?box.xr:box.xl), xmin=x*(x>=0?box.xl:box.xr);
        Z ymax=y*(y>=0?box.yr:box.yl), ymin=y*(y>=0?box.yl:box.yr);
        Z h=std::max(absz(xmin+ymin+c),absz(xmax+ymax+c));
        auto [a,b]=sqrt_ratio(d,h);
        Poly r;
        for(auto& [ij,t]:p.c) r.add(ij.first,ij.second,t*b);
        for(auto& [ij,t]:coeff.c) r.add(ij.first,ij.second,t*a);
        return r;
    }
};
struct Node {
    using Ptr=std::shared_ptr<const Node>;
    char op;
    Poly p;
    Ptr a,b;
    std::shared_ptr<const Surd> surd;
    std::shared_ptr<const Oracle> oracle;
    explicit Node(Poly v):op('p'),p(std::move(v)){}
    explicit Node(Oracle f):op('p'),oracle(std::make_shared<Oracle>(std::move(f))){}
    Node(char o,Ptr l,Ptr r):op(o),a(std::move(l)),b(std::move(r)){}
};
} // detail

struct Region {
    using Ptr=detail::Node::Ptr;
    Ptr root;
    explicit Region(Ptr n):root(std::move(n)){}
    explicit Region(bool x):Region(std::make_shared<detail::Node>(detail::Poly(Z(!x)))){}
    friend Region operator!(Region a) { return Region(std::make_shared<detail::Node>('!',a.root,nullptr)); }
    friend Region operator&&(Region a,Region b) { return Region(std::make_shared<detail::Node>('&',a.root,b.root)); }
    friend Region operator||(Region a,Region b) { return Region(std::make_shared<detail::Node>('|',a.root,b.root)); }
    friend Region operator^(Region a,Region b) { return Region(std::make_shared<detail::Node>('^',a.root,b.root)); }
    Region& operator&=(Region b) { return *this=*this&&b; }
    Region& operator|=(Region b) { return *this=*this||b; }
};
template<class Floor,class Diff>
Region below(Shape shape,Floor floor_k,Diff diff) {
    return Region(std::make_shared<detail::Node>(
        detail::Oracle{shape,std::move(floor_k),std::move(diff)}));
}
struct Expr {
    using P=detail::Poly;
    // (p + radical*sqrt(d))/q. One quadratic field per arithmetic expression.
    P p,q;
    std::vector<P> holes;
    P radical;
    Z d=0;
    template<class T> requires std::is_integral_v<T>
    Expr(T v):p(Z(v)),q(Z(1)){}
    Expr(Z v):p(v),q(Z(1)){}
    Expr(P n,P den,std::vector<P> h={}):p(std::move(n)),q(std::move(den)),holes(std::move(h)){}
    Expr merge(const Expr& b,P n,P den,P k={},Z field=0) const {
        Expr r(std::move(n),std::move(den),holes);
        r.holes.insert(r.holes.end(),b.holes.begin(),b.holes.end());
        if(!k.c.empty()) {r.radical=std::move(k); r.d=field;}
        return r;
    }
    static Z align_field(Expr& a,Expr& b) {
        if(a.d==0 || a.d==b.d) return b.d;
        if(b.d==0) return a.d;
        Z g=detail::gcdz(a.d,b.d), u=detail::isqrt(a.d/g), v=detail::isqrt(b.d/g);
        if(u*u!=a.d/g || v*v!=b.d/g)
            throw std::invalid_argument("lattice: independent square roots in one expression");
        a.radical=a.radical*P(u); b.radical=b.radical*P(v);
        a.d=b.d=g;
        return g;
    }
    friend Expr operator-(Expr a) {a.p=-a.p; a.radical=-a.radical; return a;}
    friend Expr operator+(const Expr& a,const Expr& b) {
        if(a.d!=0 && b.d!=0 && a.d!=b.d) {
            Expr l=a,r=b; align_field(l,r); return l+r;
        }
        P n=a.p*b.q+b.p*a.q,den=a.q*b.q;
        if(a.d==0 && b.d==0) return a.merge(b,std::move(n),std::move(den));
        return a.merge(b,std::move(n),std::move(den),a.radical*b.q+b.radical*a.q,a.d!=0?a.d:b.d);
    }
    friend Expr operator-(const Expr& a,const Expr& b) {return a+(-b);}
    friend Expr operator*(const Expr& a,const Expr& b) {
        if(a.d!=0 && b.d!=0 && a.d!=b.d) {
            Expr l=a,r=b; align_field(l,r); return l*r;
        }
        if(a.d==0 && b.d==0) return a.merge(b,a.p*b.p,a.q*b.q);
        Z field=a.d!=0?a.d:b.d;
        return a.merge(b,a.p*b.p+a.radical*b.radical*P(field),a.q*b.q,
                       a.p*b.radical+a.radical*b.p,field);
    }
    friend Expr operator/(const Expr& a,const Expr& b) {
        if(b.d!=0) {
            // In a nonsquare field, the norm is zero exactly when both
            // integer coordinates vanish. Preserve poles of the original b.
            Expr inv(b.q*b.p,b.p*b.p-b.radical*b.radical*P(b.d),b.holes);
            inv.radical=-(b.q*b.radical); inv.d=b.d;
            if(!b.q.constant() || b.q.c.empty()) inv.holes.push_back(b.q);
            return a*inv;
        }
        auto r=a.merge(b,a.p*b.q,a.q*b.p,a.radical*b.q,a.d);
        if(!b.q.constant() || b.q.c.empty()) r.holes.push_back(b.q);
        return r;
    }
    static Region le(const P& p) {return Region(std::make_shared<detail::Node>(p));}
    static Region nz(const P& p) {return !le(p)||!le(-p);}
    Region compare(char op) const {
        auto atom=[&](bool rev) {
            if(d==0) return le(rev?-p:p);
            if(!p.linear() || !radical.linear())
                throw std::invalid_argument("lattice: expected affine surd numerator");
            auto node=std::make_shared<detail::Node>(rev?-p:p);
            node->surd=std::make_shared<detail::Surd>(detail::Surd{rev?-radical:radical,d});
            return Region(node);
        };
        auto test=[&](bool rev)->Region{
            if(op=='<') return !atom(!rev);
            if(op=='=') return atom(rev)&&atom(!rev);
            if(op=='!') return !atom(rev)||!atom(!rev);
            return atom(rev);
        };
        Region r = q.constant() ? (q.c.empty()?Region(false):test(q.at(0,0)<0))
                              : ((!le(q)&&test(false))||(!le(-q)&&test(true)));
        for(auto& h:holes) r=r&&nz(h);
        return r;
    }
    friend Region operator<=(const Expr& a,const Expr& b) {return (a-b).compare('L');}
    friend Region operator>=(const Expr& a,const Expr& b) {return b<=a;}
    friend Region operator<(const Expr& a,const Expr& b) {return (a-b).compare('<');}
    friend Region operator>(const Expr& a,const Expr& b) {return b<a;}
    friend Region operator==(const Expr& a,const Expr& b) {return (a-b).compare('=');}
    friend Region operator!=(const Expr& a,const Expr& b) {return (a-b).compare('!');}
};
inline Expr X() {return Expr(detail::Poly(1,1,0),detail::Poly(1));}
inline Expr Y() {return Expr(detail::Poly(1,0,1),detail::Poly(1));}
inline Expr rat(Z a,Z b) {return Expr(a)/Expr(b);}
inline Expr sqrt_expr(Z d) {
    Z root=detail::isqrt(d);
    if(root*root==d) return Expr(root);
    Expr r(0);
    r.radical=detail::Poly(1); r.d=d;
    return r;
}
inline Expr sq(const Expr& a) {return a*a;}
inline Expr pow(Expr a,unsigned n) {
    Expr b(1);
    if(n==0) { b.holes=a.holes; b.holes.push_back(a.q); }
    for(;n;n>>=1) { if(n&1) b=b*a; if(n>1) a=a*a; }
    return b;
}
namespace detail {
struct Program {
    struct Op {char op; int a,b;};
    std::vector<Poly> p;
    std::vector<std::shared_ptr<const Oracle>> oracle;
    bool custom=false;
    std::vector<Op> code;
    std::vector<unsigned char> val;
    Program(const Region& region,Box box) {
        std::unordered_map<const Node*,int> id;
        std::vector<const Node*> stack{region.root.get()};
        while(!stack.empty()) {
            auto u=stack.back();
            if(id.contains(u)) { stack.pop_back(); continue; }
            if(u->a && !id.contains(u->a.get())) { stack.push_back(u->a.get()); continue; }
            if(u->b && !id.contains(u->b.get())) { stack.push_back(u->b.get()); continue; }
            int a=u->a?id.at(u->a.get()):int(p.size()), b=u->b?id.at(u->b.get()):0;
            if(u->op=='p') {
                p.push_back(u->surd?u->surd->reduce(u->p,box):u->p); oracle.push_back(u->oracle);
                if(u->oracle) custom=true;
            }
            id[u]=int(code.size()); code.push_back({u->op,a,b}); stack.pop_back();
        }
        val.resize(code.size());
    }
    bool eval(const std::vector<unsigned char>& x) {
        int i=0;
        for(auto [op,a,b]:code) {
            bool z=op=='p'?x[a]:op=='!'?!val[a]:op=='&'?(val[a]&val[b]):
                   op=='|'?(val[a]|val[b]):(val[a]^val[b]);
            val[i++]=z;
        }
        return val.back();
    }
};
} // detail
// All sum intervals use [l,r); the Box interface remains inclusive.
using fast::floor_sum;
using fast::quadratic_floor_sum;
inline Z sqrt_floor_sum(ll l,ll r,Z d) {
    detail::span_ok(l,r);
    if(d<0) throw std::domain_error("lattice: negative radicand");
    if(l==r) return 0;
    Z h=std::max(detail::absz(Z(l)),detail::absz(Z(r)-1));
    auto [p,q]=detail::sqrt_ratio(d,h);
    return floor_sum(l,r,p,0,q);
}
// floor_sum(l,r, expression in X()) accepts (a*x+b+(c*x+d)*sqrt(D))/m.
inline Z floor_sum(ll l,ll r,const Expr& f) {
    detail::span_ok(l,r);
    if(!f.q.constant() || f.q.c.empty() || !f.p.linear() || !f.radical.linear() ||
       f.p.at(0,1)!=0 || f.radical.at(0,1)!=0)
        throw std::invalid_argument("lattice: expected affine function of X");
    for(auto& h:f.holes) if(!h.constant() || h.c.empty())
        throw std::invalid_argument("lattice: expression may have poles");
    if(l==r) return 0;
    Z m=f.q.at(0,0),a=f.p.at(1,0),b=f.p.at(0,0);
    if(f.d==0) return floor_sum(l,r,a,b,m);
    Z c=f.radical.at(1,0),e=f.radical.at(0,0);
    Z h=std::max(detail::absz(c*l+e),detail::absz(c*(r-1)+e));
    auto [p,q]=detail::sqrt_ratio(f.d,h);
    return floor_sum(l,r,a*q+c*p,b*q+e*p,m*q);
}
inline bool contains(const Region& f,ll x,ll y) {
    detail::Program g(f,{x,x,y,y});
    std::vector<unsigned char> v;
    for(size_t i=0;i<g.p.size();++i)
        v.push_back(g.oracle[i]?g.oracle[i]->floor_k(x,1)>=y:g.p[i].column(x).eval(y)<=0);
    return g.eval(v);
}
} // lattice

namespace lattice::detail {
struct Line {
    Z a,b,d;
    Z num(ll x) const { return a*x+b; }
    int cmp(const Line& h,ll x) const { return sg(num(x)*h.d-h.num(x)*d); }
    int slope(const Line& h) const { return sg(a*h.d-h.a*d); }
    template<bool M> Sums sum(ll l,ll r) const { return line<M>(l,r,a,num(l),d); }
};
struct Lit { int id; bool neg; };
struct Linear {
    std::vector<Line> f;
    std::vector<std::pair<Lit,Lit>> clauses;
    Box b;
    bool units=true,complement=false;
    explicit Linear(Box box):b(box){}
    bool compile(const Program& g) {
        if(g.custom) return false;
        std::vector<char> flip;
        for(auto& p:g.p) {
            if(!p.linear()) return false;
            Z a=p.at(1,0),c=p.at(0,0),h=p.at(0,1);
            flip.push_back(h<0);
            if(h==0) {
                // On the box replace a vertical predicate by a steep graph.
                Z w=Z(b.yr)-b.yl+1;
                f.push_back({-w*a,Z(b.yr)-w*c,1});
            } else f.push_back({-2*a*sg(h),(1-2*c)*sg(h),2*absz(h)});
        }
        int root=int(g.code.size())-1;
        auto lit=[&](int i,bool neg) {
            while(g.code[i].op=='!') { neg=!neg; i=g.code[i].a; }
            auto [op,a,t]=g.code[i];
            return op=='p'?Lit{a,bool(neg^flip[a])}:Lit{-1,false};
        };
        // First try CNF; also support pure unions via De Morgan.
        for(int pass=0;pass<2;++pass) {
            complement=pass==1; units=true; clauses.clear();
            std::vector<int> todo{root};
            bool ok=true;
            while(!todo.empty()) {
                int i=todo.back(); todo.pop_back();
                auto [op,a,t]=g.code[i];
                if(op==(pass?'|':'&')) {todo.push_back(a);todo.push_back(t);continue;}
                Lit u=lit(i,complement),v=u;
                if(!pass && op=='|') { u=lit(a,false);v=lit(t,false); }
                if(u.id<0 || v.id<0) { ok=false;break; }
                if(u.id==v.id && u.neg!=v.neg) continue;
                if(u.id!=v.id) units=false;
                clauses.emplace_back(u,v);
            }
            if(ok) break;
            if(pass) return false;
        }
        for(bool neg:{false,true}) {
            Lit t{int(f.size()),neg};
            f.push_back({0,neg?Z(b.yl)-1:Z(b.yr),1}); clauses.emplace_back(t,t);
        }
        return true;
    }
    using Piece=std::pair<ll,int>;
    // Upper or lower envelope of affine functions on the integer domain.
    std::vector<Piece> envelope(bool lower) const {
        std::vector<int> ids;
        for(auto& [u,v]:clauses) if(u.neg==lower) ids.push_back(u.id);
        int dir=lower?1:-1;
        std::sort(ids.begin(),ids.end(),[&](int i,int j) {
            int s=f[i].slope(f[j]);
            return s?dir*s<0:dir*f[i].cmp(f[j],b.xl)>0;
        });
        std::vector<Piece> hull;
        for(int i:ids) {
            ll x=b.xl;
            while(!hull.empty()) {
                auto [l,j]=hull.back();
                if(f[i].slope(f[j])==0) {x=b.xr+1;break;}
                x=first(l,b.xr+1,[&](ll t){return dir*f[i].cmp(f[j],t)>=0;});
                if(x>l) break;
                hull.pop_back();
            }
            if(x<=b.xr) hull.emplace_back(x,i);
        }
        hull.emplace_back(b.xr+1,-1);
        return hull;
    }
    template<bool M> Sums intersection() const {
        auto lo=envelope(true), hi=envelope(false);
        Sums ans;
        size_t i=0,j=0;
        while(i+1<lo.size() && j+1<hi.size()) {
            ll l=std::max(lo[i].first,hi[j].first);
            ll r=std::min(lo[i+1].first,hi[j+1].first);
            auto& u=f[hi[j].second]; auto& v=f[lo[i].second];
            if(lo[i+1].first==r) ++i;
            if(hi[j+1].first==r) ++j;
            if(u.slope(v)>0) l=first(l,r,[&](ll x){return u.cmp(v,x)>0;});
            else r=first(l,r,[&](ll x){return u.cmp(v,x)<=0;});
            if(l<r) ans+=u.sum<M>(l,r)-v.sum<M>(l,r);
        }
        return ans;
    }
    template<bool M> Sums cnf() const {
        int n=int(f.size());
        std::vector<int> ord(n),pos(n);
        std::iota(ord.begin(),ord.end(),0);
        auto less=[&](int i,int j,ll x) {
            int s=f[i].cmp(f[j],x);
            return s?s<0:i<j;
        };
        std::sort(ord.begin(),ord.end(),[&](int i,int j){return less(i,j,b.xl);});
        for(int i=0;i<n;++i) pos[ord[i]]=i;
        std::vector<ll> bad(n+2);
        std::map<std::pair<int,int>,ll> cross;
        for(auto [u,v]:clauses) {
            int l=0,r=n+1;
            for(auto t:{u,v}) {
                if(t.neg) r=std::min(r,pos[t.id]+1);
                else l=std::max(l,pos[t.id]+1);
            }
            if(l<r) {++bad[l];--bad[r];}
            if(u.id!=v.id) cross[std::minmax(u.id,v.id)]+=u.neg==v.neg?1:-1;
        }
        std::partial_sum(bad.begin(),bad.end(),bad.begin());
        struct Event {ll x;int id;};
        std::vector<Event> ev;
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) {
            int u=ord[i],v=ord[j];
            if(less(v,u,b.xr)) {
                ll x=first(b.xl,b.xr,[&](ll t){return less(v,u,t);});
                ev.push_back({x,v});
            }
        }
        std::sort(ev.begin(),ev.end(),[](auto u,auto v){return u.x<v.x;});
        Sums ans;
        std::vector<ll> start(n,b.xl);
        auto flush=[&](int k,ll x){
            int id=ord[k],sgn=(bad[k]==0)-(bad[k+1]==0);
            if(sgn && start[id]<x) {
                auto z=f[id].sum<M>(start[id],x);
                ans+=sgn>0?z:-z;
            }
            start[id]=x;
        };
        for(size_t i=0,j;i<ev.size();i=j) {
            ll x=ev[i].x;
            for(j=i+1;j<ev.size() && ev[j].x==x;++j) {}
            // Stable insertion by old rank resolves all swaps in the same column.
            std::sort(ev.begin()+i,ev.begin()+j,[&](auto u,auto v){return pos[u.id]<pos[v.id];});
            for(size_t t=i;t<j;++t) {
                int v=ev[t].id,k=pos[v];
                while(k && less(v,ord[k-1],x)) {
                    int u=ord[k-1];
                    flush(k-1,x);flush(k,x);
                    auto it=cross.find(std::minmax(u,v));
                    ll coef=it==cross.end()?0:it->second;
                    bad[k]=bad[k-1]+bad[k+1]-bad[k]-coef;
                    std::swap(ord[k],ord[k-1]); pos[u]=k;pos[v]=--k;
                }
            }
        }
        for(int k=0;k<n;++k) flush(k,b.xr+1);
        return ans;
    }
    template<bool M> Sums solve() const {
        auto z=units?intersection<M>():cnf<M>();
        if(!complement) return z;
        return line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1)-z;
    }
};
} // lattice::detail
// eezCPLibrary add-on: exact lattice counting for Boolean regions.

namespace lattice {
namespace detail {
// Sum integer polynomial values by the Newton forward formula.
inline Z poly_sum(U p,ll l,ll r) {
    Z n=Z(r)-l,choose=1,ans=0;
    for(int i=1;p.deg()>=0 && i<=n;++i) {
        Z a=n-i+1,g=gcdz(a,i);
        choose=choose/(Z(i)/g)*(a/g);
        ans+=choose*p.eval(l);
        p=p.delta();
    }
    return ans;
}
// sign(a+b*sqrt(d)+c*sqrt(e)). Square only after checking signs.
inline int one(Z a,Z b,Z d) {
    if(d==0 || b==0) return sg(a);
    if(a==0 || sg(a)==sg(b)) return sg(b);
    return sg(a)*sg(a*a-b*b*d);
}
inline int two(Z a,Z b,Z d,Z c,Z e) {
    if(c==0 || e==0) return one(a,b,d);
    if(b==0 || d==0) return one(a,c,e);
    if(d==e) return one(a,b+c,d);
    if(a==0) return sg(b)==sg(c)?sg(b):sg(b)*sg(b*b*d-c*c*e);
    int s=one(a,b,d);
    if(!s || s==sg(c)) return sg(c);
    return s*one(a*a+b*b*d-c*c*e,2*a*b,d);
}
struct Arc {
    // (p + s*sqrt(d))/q.  q>0 for radical arcs.
    U p,q,d,bend;
    int s,id;
    Arc(U a,U b,int index,U rad=U(),int sign=0)
        :p(std::move(a)),q(std::move(b)),d(std::move(rad)),s(sign),id(index) {
        if(s) bend=(d*d.deriv().deriv()*2-d.deriv()*d.deriv())*s;
        else {
            // Numerator of f(x+2)-2f(x+1)+f(x), valid even when
            // a rational function has two poles between adjacent columns.
            U p1=p+p.delta(),q1=q+q.delta();
            U p2=p1+p1.delta(),q2=q1+q1.delta();
            bend=p2*q1*q-p1*q*q2*2+p*q1*q2;
        }
    }
    Z scaled(ll x,Z k) const {
        Z a=p.eval(x), b=q.eval(x);
        if(!s) return fd(k*a,b);
        if(b!=1) {
            Z g=k%b==0?b:gcdz(k,b);
            k=k/g; b=b/g;
        }
        Z t=d.eval(x)*k*k, z=detail::isqrt(t);
        if(s<0) z=-z-(z*z!=t);
        if(a!=0) z+=k*a;
        return b==1?z:fd(z,b);
    }
    int cmp(ll x,const Arc& v,ll y,Z shift=0) const {
        Z u=q.eval(x),w=v.q.eval(y);
        Z a=p.eval(x)*w-v.p.eval(y)*u-shift*u*w;
        return sg(u)*sg(w)*two(a,s*w,d.eval(x),-v.s*u,v.d.eval(y));
    }
    template<bool M> Sums sum(ll l,ll r) const {
        if(!s && p.deg()<=1 && q.deg()==0)
            return line<M>(l,r,p[1],p.eval(l),q[0]);
        if(!s && q.deg()==0) {
            U a=p;
            bool integral=true;
            for(int i=2;i<=p.deg();++i) {
                integral&=p[i]%q[0]==0;
                a.c[i]=p[i]/q[0];
            }
            if(integral) {
                if constexpr(!M) {
                    a.c[0]=a.c[1]=0;
                    auto t=line<false>(l,r,p[1],p[0]+p[1]*l,q[0]);
                    t.count+=poly_sum(a,l,r); return t;
                } else if(p[1]%q[0]==0) {
                    a.c[0]=fd(p[0],q[0]); a.c[1]=p[1]/q[0];
                    U x; x.c={0,1};
                    return {poly_sum(a,l,r),poly_sum(a*x,l,r),poly_sum(a*(a+U(1)),l,r)/2};
                }
            }
        }
        int cur=sg(bend.eval(l))*sg(q.eval(l));
        return curve<M>(l,r,cur>=0?Shape::convex:Shape::concave,
            [&](ll x,Z k){return scaled(x,k);},
            [&](ll x,ll y,Z dy){return cmp(y,*this,x,dy);});
    }
};
// Cut wherever a sign used by the radical comparison can change.
// Extra cuts are harmless; this works also for coincident components.
inline void crossing(const Arc& u,const Arc& v,ll l,ll r,std::vector<ll>& ev) {
    U a=u.p*v.q-v.p*u.q;
    cuts(a,l,r,ev);
    if(!u.s && !v.s) return;
    U b=v.q*u.s,c=u.q*(-v.s);
    U h=b*b*u.d, k=c*c*v.d;
    if(!v.s) { cuts(a*a-h,l,r,ev); return; }
    if(!u.s) { cuts(a*a-k,l,r,ev); return; }
    if(a.deg()<0) { cuts(h-k,l,r,ev); return; }
    if((u.d-v.d).deg()<0) {
        cuts(b+c,l,r,ev); cuts(a*a-(b+c)*(b+c)*u.d,l,r,ev); return;
    }
    U aa=a*a, z=aa+h-k;
    cuts(aa-h,l,r,ev); cuts(z,l,r,ev);
    cuts(z*z-aa*h*4,l,r,ev);
}
template<bool M> Sums columns(Program& g,Box b) {
    Sums ans;
    std::vector<unsigned char> v(g.p.size());
    for(ll x=b.xl;x<=b.xr;++x) {
        std::vector<U> p;
        std::vector<ll> e{b.yl,b.yr+1};
        for(size_t i=0;i<g.p.size();++i) {
            if(g.oracle[i]) {
                U u(-g.oracle[i]->floor_k(x,1)); u.c.resize(2); u.c[1]=1;
                p.push_back(std::move(u));
            } else p.push_back(g.p[i].column(x));
            cuts(p.back(),b.yl,b.yr+1,e);
        }
        uniq(e);
        for(size_t i=1;i<e.size();++i) {
            for(size_t j=0;j<p.size();++j) v[j]=p[j].eval(e[i-1])<=0;
            if(g.eval(v)) ans+=col<M>(x,e[i]-1)-col<M>(x,e[i-1]-1);
        }
    }
    return ans;
}
template<bool M> Sums sweep(Program& g,Box b) {
    ll l=b.xl,r=b.xr+1;
    std::vector<ll> ev{l,r};
    std::vector<Arc> arcs;
    struct Init {Z a; U b,c;};
    std::vector<Init> base;
    // For integers, P<=0 iff 2P-1<0. No lattice point lies on a root.
    for(int i=0;i<int(g.p.size());++i) {
        auto& f=g.p[i];
        Z a=2*f.at(0,2);
        U h=f.coeff(1)*2,k=f.coeff(0)*2-U(1);
        base.push_back({a,h,k});
        if(a==0) {
            cuts(h,l,r,ev); cuts(k,l,r,ev);
            if(h.deg()>=0) arcs.emplace_back(-k,h,i);
        } else {
            U d=h*h-k*(4*a); cuts(d,l,r,ev); cuts(d.deriv(),l,r,ev);
            for(int s:{-1,1}) arcs.emplace_back(h*(-sg(a)),U(2*absz(a)),i,d,s);
        }
    }
    int bot=int(arcs.size()),top=bot+1;
    arcs.emplace_back(U(2*Z(b.yl)-1),U(2),-1);
    arcs.emplace_back(U(2*Z(b.yr)+1),U(2),-1);
    int n=int(arcs.size());
    for(int i=0;i<n;++i) {
        cuts(arcs[i].bend,l,r,ev);
        for(int j=0;j<i;++j) crossing(arcs[i],arcs[j],l,r,ev);
    }
    uniq(ev);
    Sums ans;
    std::vector<ll> start(n,l);
    std::vector<int> old(n),now(n),ord,shape(n);
    std::vector<unsigned char> v(base.size());
    auto flush=[&](int i,ll x) {
        if(old[i] && start[i]<x) {
            Sums z=arcs[i].template sum<M>(start[i],x);
            ans+=old[i]>0?z:-z;
        }
        start[i]=x;
    };
    for(size_t j=1;j<ev.size();++j) {
        ll x=ev[j-1];
        for(size_t i=0;i<base.size();++i) {
            auto& t=base[i]; int bsg=sg(t.b.eval(x));
            v[i]=t.a!=0?t.a<0:bsg!=0?bsg>0:t.c.eval(x)<0;
        }
        ord.clear();
        for(int i=0;i<n;++i)
            if(arcs[i].q.eval(x)!=0 && (!arcs[i].s || arcs[i].d.eval(x)>=0)) ord.push_back(i);
        std::sort(ord.begin(),ord.end(),[&](int i,int k){return arcs[i].cmp(x,arcs[k],x)<0;});
        std::fill(now.begin(),now.end(),0);
        int prev=-1;
        for(int i:ord) {
            if(prev!=-1 && g.eval(v)) { ++now[i]; --now[prev]; }
            if(i==top) break;
            if(i!=bot) v[arcs[i].id]^=1;
            if(i==bot || prev!=-1) prev=i;
        }
        for(int i=0;i<n;++i) {
            const auto& a=arcs[i];
            // Do not merge across a pole, curvature change, or missing branch.
            int t=sg(a.q.eval(x))*(2+sg(a.bend.eval(x)));
            if(a.s) t+=10*sg(a.d.deriv().eval(x));
            if(old[i]!=now[i] || shape[i]!=t) flush(i,x);
            old[i]=now[i]; shape[i]=t;
        }
    }
    for(int i=0;i<n;++i) flush(i,r);
    return ans;
}
} // detail

enum class Engine { automatic, curves, columns };
namespace detail {
// One arbitrary convex/concave threshold (possibly negated). Split at its
// extremum, then at both box boundaries on each monotone part.
template<bool M> Sums single_oracle(Program& g,Box b) {
    const auto& f=*g.oracle[0];
    bool cv=f.shape==Shape::convex;
    ll pivot=first(b.xl,b.xr,[&](ll x){
        int s=f.diff(x,x+1,0);
        return cv?s>=0:s<=0;
    });
    auto whole=line<M>(b.xl,b.xr+1,0,b.yr,1)-line<M>(b.xl,b.xr+1,0,Z(b.yl)-1,1);
    bool left=g.eval({0}), right=g.eval({1});
    if(left==right) return left?whole:Sums{};
    Sums ans;
    auto part=[&](ll l,ll r,bool up) {
        if(l==r) return;
        std::vector<ll> ev{l,r};
        for(ll h:{b.yl,b.yr}) ev.push_back(first(l,r,[&](ll x){
            return (f.floor_k(x,1)>=h)==up;
        }));
        uniq(ev);
        for(size_t i=1;i<ev.size();++i) {
            ll a=ev[i-1],z=ev[i];
            Z h=f.floor_k(a,1);
            if(h<b.yl) continue;
            auto s=h>=b.yr?line<M>(a,z,0,b.yr,1):curve<M>(a,z,f.shape,f.floor_k,f.diff);
            ans+=s-line<M>(a,z,0,Z(b.yl)-1,1);
        }
    };
    part(b.xl,pivot,!cv); part(pivot,b.xr+1,cv);
    return right?ans:whole-ans;
}
// Clip one line directly. This avoids AST compilation, hull construction
// and repeated intersection searches for a single half-plane.
template<bool M> Sums plane(Z a,Z h,Z c,Box b) {
    ll l=b.xl,r=b.xr+1;
    auto rect=[&](ll i,ll j)->Sums {
        if(i>=j) return {};
        if constexpr(!M) return {(Z(j)-i)*(Z(b.yr)-b.yl+1),0,0};
        return line<M>(i,j,0,b.yr,1)-line<M>(i,j,0,Z(b.yl)-1,1);
    };
    auto clamp_x=[&](Z x){return x<=l?l:x>=r?r:static_cast<ll>(x);};
    if(h==0) {
        if(a==0) return c<=0?rect(l,r):Sums{};
        if(a>0) return rect(l,clamp_x(fd(-c,a)+1));
        return rect(clamp_x(-fd(c,a)),r);
    }
    bool invert=h<0;
    if(invert) {a=-a;h=-h;c=1-c;}
    // floor((-a*x-c)/h) splits into empty, partial and full columns.
    auto cut=[&](ll y) {
        Z t=h*y+c;
        if(a==0) return t<=0?l:r;
        // a<0: first non-empty. a>0: first empty.
        if(a<0) return clamp_x(-fd(t,a));
        return clamp_x(fd(-t,a)+1);
    };
    ll i=cut(b.yl),j=cut(b.yr);
    Sums z=a<=0?rect(j,r):rect(l,j);
    if(a>0) std::swap(i,j);
    if(i<j) {
        z+=line<M>(i,j,-a,-a*i-c,h);
        if constexpr(M) z+=-line<M>(i,j,0,Z(b.yl)-1,1);
        else z.count-=(Z(j)-i)*(Z(b.yl)-1);
    }
    return invert?rect(l,r)-z:z;
}
template<bool M> Sums plane(const Poly& t,Box b) {
    return plane<M>(t.at(1,0),t.at(0,1),t.at(0,0),b);
}
// If the query box and an axis-aligned ellipse share an integral centre,
// compute the positive quadrant once. Axis points need separate weights.
inline Sums symmetric_ellipse(Z a,Z b,Z c,ll xlim,ll ylim,ll cx,ll cy) {
    if(c<0) return {};
    auto bound=[](Z r,ll cap) {
        if(r>=Z(cap)*cap) return cap;
        return static_cast<ll>(detail::isqrt(r));
    };
    ll w=bound(c/a,xlim),h=bound(c/b,ylim);
    ll full=bound((c-b*h*h)/a,w);
    Z quadrant=Z(full)*h;
    auto rad=[&](ll x) {return c-a*x*x;};
    auto scaled=[&](ll x,Z k) {
        Z t=rad(x)*k*k;
        return detail::isqrt(b==1?t:t/b);
    };
    auto diff=[&](ll x,ll y,Z dy) {
        // Compare sqrt(rad(y)) - dy*sqrt(b) with sqrt(rad(x)).
        if(dy>=0) return -1;
        Z t=rad(y);
        return one(t+dy*dy*b-rad(x),-2*dy,t*b);
    };
    if(full<w) quadrant+=curve<false>(full+1,w+1,Shape::concave,scaled,diff).count;
    Z n=4*quadrant+2*Z(w)+2*Z(h)+1;
    return {n,n*cx,n*cy};
}
template<bool M> Sums solve(const Region& f,Box b,Engine mode) {
    if(b.empty()) return {};
    b.check();
    if(mode==Engine::automatic && f.root->op=='p' && !f.root->oracle) {
        auto& t=f.root->p;
        if(f.root->surd) return plane<M>(f.root->surd->reduce(t,b),b);
        if(t.linear()) return plane<M>(t,b);
        if(t.c.size()<=5 && (b.xr-b.xl)%2==0 && (b.yr-b.yl)%2==0 &&
           t.at(2,0)>0 && t.at(0,2)>0 && t.at(1,1)==0 && t.supported()) {
            ll cx=std::midpoint(b.xl,b.xr),cy=std::midpoint(b.yl,b.yr);
            Z a=t.at(2,0),h=t.at(0,2);
            if(t.at(1,0)==-2*a*cx && t.at(0,1)==-2*h*cy) {
                Z c=a*cx*cx+h*cy*cy-t.at(0,0);
                return symmetric_ellipse(a,h,c,b.xr-cx,b.yr-cy,M?cx:0,M?cy:0);
            }
        }
        // A homogeneous conic in a single quadrant reduces to a line.
        if(t.c.size()==2 && t.at(2,0)<0 && t.at(0,2)>0 &&
           (b.xl>=0 || b.xr<=0) && (b.yl>=0 || b.yr<=0)) {
            Z u=-t.at(2,0),v=t.at(0,2),g=gcdz(u,v);
            u=u/g; v=v/g;
            auto [p,q]=sqrt_ratio(u*v,std::max(absz(Z(b.xl)),absz(Z(b.xr))));
            return plane<M>(b.xl>=0?-p:p,b.yl>=0?q*v:-q*v,0,b);
        }
    }
    Program g(f,b);
    if(g.custom && g.p.size()==1 && mode!=Engine::columns) return single_oracle<M>(g,b);
    if(mode==Engine::automatic) {
        Linear lin(b);
        if(lin.compile(g)) return lin.solve<M>();
    }
    bool ok=!g.custom;
    for(auto& t:g.p) ok&=t.supported();
    if(!g.custom && !ok && mode!=Engine::columns) {
        auto rev=g.p;
        bool supported=true;
        for(auto& t:rev) {
            Poly s;
            for(auto& [ij,v]:t.c) s.add(ij.second,ij.first,v);
            t=std::move(s);
            supported&=t.supported();
        }
        if(supported || (mode==Engine::automatic && b.yr-b.yl<b.xr-b.xl)) {
            Box bt(b.yl,b.yr,b.xl,b.xr);
            if(bt.yl!=LLONG_MIN) {
                g.p=std::move(rev);
                auto z=supported?sweep<M>(g,bt):columns<M>(g,bt);
                std::swap(z.sum_x,z.sum_y);
                return z;
            }
        }
    }
    if(mode==Engine::curves && !ok) throw std::invalid_argument("lattice: unsupported implicit degree");
    if(!ok || mode==Engine::columns) return columns<M>(g,b);
    return sweep<M>(g,b);
}
} // detail
inline Sums sum_points(const Region& f,Box b,Engine mode=Engine::automatic) {
    return detail::solve<true>(f,b,mode);
}
inline Z count_points(const Region& f,Box b,Engine mode=Engine::automatic) {
    return detail::solve<false>(f,b,mode).count;
}
namespace fast {
inline Z count_2cnf(const Region& f,Box b) {
    if(b.empty()) return 0;
    b.check();
    detail::Linear lin(b);
    if(!lin.compile(detail::Program(f,b))) throw std::invalid_argument("expected linear 2-CNF");
    return lin.solve<false>().count;
}
inline Z count_halfplanes(const Region& f,Box b) {
    if(b.empty()) return 0;
    b.check();
    detail::Linear lin(b);
    if(!lin.compile(detail::Program(f,b)) || !lin.units || lin.complement)
        throw std::invalid_argument("expected intersection of half-planes");
    return lin.solve<false>().count;
}
}
using fast::count_halfplanes;
using fast::count_2cnf;
} // lattice
