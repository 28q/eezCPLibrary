#include "../daily/fps/RationalPointInterpolation.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <random>

using eez::daily::rational_point_interpolation;
template<class F> F eval(const std::vector<F>& a,F x) {
    F val{},power{1};
    for (F u:a) { val+=u*power; power*=x; }
    return val;
}
int pow_int(int a,int e) { int v=1; while (e--) v*=a; return v; }
template<int M> void exhaustive() {
    using F=eez::daily::ModInt<M>;
    for (int n=1;n<=std::min(M,5);++n) {
        std::vector<F> x(n);
        for (int i=0;i<n;++i) x[i]=i;
        for (int p=0;p<n;++p) for (int q=0;q<n-p;++q) {
            std::vector<bool> possible(pow_int(M,n),false);
            // Generate all rational functions with monic bounded denominator.
            for (int deg=0;deg<=q;++deg) for(int j=0;j<pow_int(M,deg);++j) {
                std::vector<F> d(deg+1,F{1}),inv(n);
                int code=j;
                for (int k=0;k<deg;++k) { d[k]=code%M; code/=M; }
                bool good=true;
                for(int k=0;k<n;++k) {
                    auto v=eval(d,x[k]);
                    if(v==F{}) { good=false; break; }
                    inv[k]=F{1}/v;
                }
                if(!good) continue;
                for(int k=0;k<pow_int(M,p+1);++k) {
                    std::vector<F> a(p+1);
                    int c=k;
                    for(auto& v:a) { v=c%M; c/=M; }
                    int key=0;
                    for(int l=n-1;l>=0;--l) key=key*M+(eval(a,x[l])*inv[l]).value();
                    possible[key]=true;
                }
            }
            for(int j=0;j<pow_int(M,n);++j) {
                std::vector<F> y(n);
                int c=j;
                for(auto& v:y) { v=c%M; c/=M; }
                const auto r=rational_point_interpolation<F>(x,y,p,q);
                assert(r.has_value()==possible[j]);
                if(!r) continue;
                assert(r->numerator.size()<=static_cast<unsigned>(p+1) &&
                       r->denominator.size()<=static_cast<unsigned>(q+1) &&
                       r->denominator.back()==F{1});
                for(int k=0;k<n;++k) assert(eval(r->denominator,x[k])!=F{} &&
                    eval(r->numerator,x[k])==y[k]*eval(r->denominator,x[k]));
            }
        }
    }
}
int main() {
    exhaustive<2>(); exhaustive<3>(); exhaustive<5>(); exhaustive<7>();
    using F=eez::daily::ModInt<998244353>;
    std::mt19937 rng(5916743);
    for(int t=0;t<1200;++t) {
        int p=rng()%15,q=rng()%15,n=p+q+1+rng()%8;
        std::vector<F> a(p+1),b(q+1),x(n),y(n);
        for(auto& u:a) u=rng()%41;
        for(auto& u:b) u=rng()%41;
        b.back()=1;
        int point=0;
        for(int i=0;i<n;++i) {
            do { ++point; } while(eval(b,F{point})==F{});
            x[i]=point;
            y[i]=eval(a,x[i])/eval(b,x[i]);
        }
        auto r=rational_point_interpolation<F>(x,y,p,q);
        assert(r&&r->denominator.back()==F{1});
        // Extra points verify equality of the recovered rational functions.
        for(int i=51;i<51+p+q+1;++i)
            assert(eval(a,F{i})*eval(r->denominator,F{i})==eval(b,F{i})*eval(r->numerator,F{i}));
    }
    std::vector<F> x{0,1,2}, y{1,2,2};
    assert(!rational_point_interpolation<F>(x,y,1,1)); // A forced removable pole at x=0.
    try { (void)rational_point_interpolation<F>(x,y,2,1); assert(false); }
    catch(const std::invalid_argument&) {}
    x[0]=x[2];
    try { (void)rational_point_interpolation<F>(x,y,0,1); assert(false); }
    catch(const std::invalid_argument&) {}
}
