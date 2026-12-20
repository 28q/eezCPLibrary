#include "../daily/fps/TridiagonalWalk.hpp"
#include "../daily/fps/CyclicSeries.hpp"
#include "../daily/fps/PolynomialMatrixProduct.hpp"
#include "../daily/fps/PolynomialSamples.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
static std::mt19937 rng(150);
static Series make(usize n) {
    Series a(n);
    for (auto& x:a) x=mint(rng()%7)-3;
    return a;
}
static Series prefix(const Fraction& f,usize n) { return f.first.div(f.second,n); }

static void walks(usize n) {
    Series stay=make(n),u=make(n-1),d=make(n-1);
    TridiagonalWalk w(stay,u,d);
    Series q{1},prev;
    for (usize i=0; i<n; ++i) {
        auto next=q*Series{-stay[i],1};
        if (i) next-=prev*(d[i-1]*u[i-1]);
        prev=q;
        q=next;
    }
    assert(w.characteristic()==q);
    auto advance=[&](const Series& a) {
        Series b(n);
        for (usize i=0; i<n; ++i) {
            b[i]+=a[i]*stay[i];
            if (i) b[i-1]+=a[i]*d[i-1];
            if (i+1<n) b[i+1]+=a[i]*u[i];
        }
        return b;
    };
    constexpr usize len=121;
    for (usize j=0; j<20; ++j) {
        usize s=rng()%n,t=j<4 ? s : rng()%n;
        Series a(n),b(n),all(len),first(len),ret(len);
        a[s]=b[s]=1;
        for (usize i=0; i<len; ++i) {
            all[i]=a[t];
            if (s==t) {
                first[i]=i==0;
                if (i) ret[i]=b[t];
            } else first[i]=b[t];
            if (s!=t || i) b[t]=0;
            a=advance(a);
            b=advance(b);
        }
        assert(prefix(w.walks(s,t),len)==all);
        assert(prefix(w.first_hit(s,t),len)==first);
        if (s==t) assert(prefix(w.first_return(t),len)==ret);
    }
}

static void cyclic(usize n) {
    CyclicSeries c(n);
    Series a(2*n+3),b(n+3),x(n),y(n),z(n);
    for (usize i=0; i<a.size(); ++i) x[i%n]+=(a[i]=rng());
    for (usize i=0; i<b.size(); ++i) y[i%n]+=(b[i]=rng());
    auto prod=[&](const Series& f,const Series& g) {
        Series r(n);
        for (usize i=0; i<n; ++i)
            for (usize j=0; j<n; ++j) r[(i+j)%n]+=f[i]*g[j];
        return r;
    };
    for (usize i=0; i<n; ++i)
        for (usize j=0; j<n; ++j) z[i]+=x[j]*y[(i+j)%n];
    assert(c.fold(a)==x && c.fold(b)==y);
    assert(c.correlate(a,b)==z);
    assert(c.mul(a,b)==prod(x,y) && c.mul(a,a)==prod(x,x));
    Series unit(n),s(n);
    unit[0]=1;
    auto r=unit;
    for (usize k=0; k<=9; ++k) {
        assert(c.pow(a,k)==r);
        assert(c.sum_powers(a,k)==s);
        s+=r;
        r=prod(r,x);
    }
    assert(!c.inv({1,-1}));
    auto inv=c.inv({0,1});
    assert(inv && (*inv)[n-1]==1 && c.mul({0,1},*inv)==unit);
    auto inv2=c.inv(a);
    assert(inv2 && prod(x,*inv2)==unit);
    auto v=c.pow({0,1},UINT64_MAX);
    assert(v[UINT64_MAX%n]==1);
    auto sum=c.sum_powers({0,1},UINT64_MAX);
    for (usize i=0; i<n; ++i) assert(sum[i]==mint(UINT64_MAX/n+(i<UINT64_MAX%n)));
    assert(c.sum_powers({1},UINT64_MAX)==unit*mint(UINT64_MAX));
}

static void samples(usize n) {
    Series f=make(n),y(n);
    for (usize i=0; i<n; ++i) y[i]=f.eval(i);
    auto [p,q]=sample_generating_function(y);
    auto deltas=forward_differences(y),z=y;
    for (usize i=0; i<n; ++i) {
        assert(deltas[i]==z[0]);
        for (usize j=1; j<n-i; ++j) z[j-1]=z[j]-z[j-1];
    }
    auto seq=p.div(q,2*n+10);
    assert(from_differences(deltas,seq.size())==seq);
    for (usize i=0; i<seq.size(); ++i) assert(seq[i]==f.eval(i));
    auto g=evaluate_geometric(f,7,3,n);
    mint point=7;
    for (auto x:g) { assert(x==f.eval(point)); point*=3; }
    assert(interpolate_geometric(g,7,3)==f);
    for (mint r:{0,1,-1,2,7}) {
        SampleSum plan(y,r);
        auto pref=plan.prefixes(0,500);
        mint s=0,t=1;
        for (usize i=0; i<pref.size(); ++i) {
            assert(pref[i]==s && plan.prefix(i)==s);
            s+=t*f.eval(i);
            t*=r;
        }
        assert(plan.sum(32,312)==pref[312]-pref[32]);
        auto large=plan.prefixes(UINT64_MAX,7);
        assert(large[0]==plan.prefix(UINT64_MAX));
        t=r.pow(UINT64_MAX);
        for (usize i=1; i<large.size(); ++i) {
            assert(large[i]-large[i-1]==t*f.eval(mint(UINT64_MAX)+mint(i-1)));
            t*=r;
        }
    }
    if (n) {
        auto h=convolve_samples(y,{1,3,9});
        auto v=shift_samples(h,0,2*n+10);
        for (usize i=0; i<v.size(); ++i) {
            mint s=0;
            for (usize j=0; j<=i; ++j) s+=seq[j]*(1+2*(i-j)*(i-j));
            assert(v[i]==s);
        }
    }
}
static void matrices() {
    for (usize len:{1,2,3,6,34,67}) for (usize n:{0,1,32,33,51,100,301,3072}) {
        SeriesMatrix a(2,std::vector<Series>(2,Series(len)));
        for (auto& row:a) for (auto& f:row) for (auto& x:f) x=rng();
        const mint first=rng(),step=n==100 ? 0 : rng();
        std::vector<Series> r{{1,0},{0,1}};
        for (usize i=0; i<n; ++i) {
            std::vector<Series> next(2,Series(2));
            for (usize j=0; j<2; ++j) for (usize k=0; k<2; ++k)
                next[j]+=r[k]*a[j][k].eval(first+step*i);
            r=next;
        }
        assert(polynomial_matrix_product(a,n,first,step)==r);
    }
    assert(polynomial_recurrence({0,1},{{1},{1}},10)==55);
    constexpr auto mod=eez::daily::ntt998::mod;
    assert(polynomial_recurrence({1},{{1,1}},mod-1)==-mint(1));
    assert(polynomial_recurrence({1},{{1,1}},UINT64_MAX)==0);
    assert(polynomial_recurrence({3},{{2}},UINT64_MAX)==3*mint(2).pow(UINT64_MAX));
    mint c=1;
    for (usize i=0; i<5000; ++i) c*=mint(4*i+2)*mint(i+2).inv();
    assert(polynomial_recurrence({1},{{2,4}},5000,{2,1})==c);
    Series u{3,4,5};
    for (usize i=0; i<2000; ++i)
        u.push_back((u[i+2]*i+u[i+1]*(1+i*i)-u[i])*mint(i+2).inv());
    assert(polynomial_recurrence({3,4,5},{{0,1},{1,0,1},{-1}},u.size()-1,{2,1})==u.back());
    try { (void)polynomial_recurrence({1},{{1}},40,{-12,1}); assert(false); }
    catch (const std::domain_error&) {}
}
int main() {
    matrices();
    for (usize n:{0,1,2,3,5,31,65,91,200}) samples(n);
    for (usize n:{1,2,3,4,5,7,12,16,17,33,64,68,117,119,128,173,238}) cyclic(n);
    for (usize n:{1,2,3,8,13,71,190}) walks(n);
    for (usize n:{1,2,3,7,16,80}) {
        std::vector<Series> a(n),b(n-1);
        for (auto& x:a) x=make(4);
        for (auto& x:b) x=make(3);
        Series p{1},q;
        for (usize i=n; i--;) {
            auto f=a[i]*p;
            if (i+1<n) f+=b[i]*q;
            q=p;
            p=f;
        }
        p.trim();
        q.trim();
        auto r=continued_fraction(a,b);
        assert(r.first==p && r.second==q && continuant(a,b)==p);
    }
    assert(continuant({},{})==Series{1});
    auto [p,q]=TridiagonalWalk({0,0},{1},{1}).walks(0,1);
    assert(p.nth(q,UINT64_MAX)==1);
    try { (void)TridiagonalWalk({1},{},{1}); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)TridiagonalWalk({1},{},{}).first_hit(1,1); assert(false); }
    catch (const std::out_of_range&) {}
}
