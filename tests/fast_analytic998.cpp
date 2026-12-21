#include "../fast/fps/Analytic998.hpp"

#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using namespace eez::fps998;

// Deliberately no transforms, FPS inverse, or daily FPS in any oracle.
static poly mult(const poly& a,const poly& b,usize n) {
    poly r(n);
    for(usize i=0;i<std::min(n,a.size());++i)
        for(usize j=0;j<std::min(n-i,b.size());++j)r[i+j]+=a[i]*b[j];
    return r;
}
static poly binpow(poly a,std::uint64_t k,usize n) {
    poly r(n);if(n)r[0]=1;
    while(k){if(k&1)r=mult(r,a,n);k>>=1;if(k)a=mult(a,a,n);}
    return r;
}
static poly exp_ref(const poly& a,usize n) {
    poly r(n);if(n)r[0]=1;
    for(usize i=1;i<n;++i){
        for(usize j=1;j<=i&&j<a.size();++j)r[i]+=mint(j)*a[j]*r[i-j];
        r[i]*=mint(i).inv();
    }
    return r;
}
// Compare f*(log f)' = f' coefficientwise, also at padded indices.
static void log_identity(const poly& a,usize n) {
    auto l=log(a,n);assert(l.size()==n);if(n)assert(l[0]==mint(0));
    for(usize i=1;i<n;++i){
        mint sum=0;
        for(usize j=1;j<=i;++j)if(i-j<a.size())sum+=mint(j)*l[j]*a[i-j];
        assert(sum==(i<a.size()?mint(i)*a[i]:mint{}));
    }
}
template<class E,class F> static void must_throw(F fn) {
    bool hit=false;try{fn();}catch(const E&){hit=true;}assert(hit);
}
int main() {
    auto no_root=[](mint)->std::optional<mint>{return {};};
    std::mt19937 rng(998721);
    // Direct/NTT, short-tail, mid-tail, full doubled correction, sparse cutoffs.
    for(usize n:std::array<usize,22>{0,1,2,15,16,17,63,64,65,79,80,81,95,96,97,127,128,129,193,255,256,301})
        for(unsigned shape=0;shape<5;++shape) {
            usize m=shape==0?n/2:shape==1?n+9:n;
            poly a(m);for(usize i=1;i<m;++i)a[i]=mint(rng());
            if(shape>=3)for(usize i=shape==3?13:14;i<m;++i)a[i]=0;
            const auto orig=a;
            assert(exp(a,n)==exp_ref(a,n));assert(a==orig);
            if(!a.empty())a[0]=1;else if(n)a.push_back(1);
            log_identity(a,n);
            if(!a.empty())a[0]=rng()%9+1;
            for(unsigned k: {0u,1u,2u,3u,117u})assert(pow(a,k,n)==binpow(a,k,n));
            if(!a.empty())a[0]=0;
            assert(pow(a,5,n)==binpow(a,5,n));
            for(usize v:std::array<usize,3>{0,1,3}) {
                poly want(n);
                if(v<n)want[v]=mint(3);
                for(usize j=v+1;j<n;++j)want[j]=mint(rng());
                const auto square=mult(want,want,n);
                for(int sign:{1,-1}) {
                    auto s=sqrt(square,n,[sign](mint)->std::optional<mint>{return mint(3*sign);});
                    assert(s&&s->size()==n&&mult(*s,*s,n)==square);
                    if(2*v<n){
                        for(usize j=0;j<n-v;++j)assert((*s)[j]==mint(sign)*want[j]);
                        for(usize j=n-v;j<n;++j)assert((*s)[j]==mint(0));
                    }else assert(*s==poly(n));
                }
            }
        }
    // Sparse recurrences: cluster or spread terms, either side of the cutoff,
    // and retain leading valuation/sign. Inputs need not be polynomial squares.
    for(usize nn:std::array<usize,3>{65,128,193})for(usize nnz:{12,13,23,24,25})
        for(bool spread:{false,true}){
            poly a(nn);a[0]=9;
            for(usize j=0;j<nnz;++j)a[1+(spread?j*(nn-2)/nnz:j)]=mint(rng()%100000+1);
            assert(pow(a,117,nn)==binpow(a,117,nn));
            auto y=sqrt(a,nn,[](mint)->std::optional<mint>{return mint(-3);});
            assert(y&&y->front()==mint(-3)&&mult(*y,*y,nn)==a);
            a[0]=1;log_identity(a,nn);a[0]=0;assert(exp(a,nn)==exp_ref(a,nn));
        }
    auto max=std::numeric_limits<std::uint64_t>::max();
    for(auto k:std::array<std::uint64_t,4>{max,998244353,998244354,2ull*998244353})
        for(const auto& a:{poly{2,3,5},poly{0,1,3},poly{},poly{0,0,4}})
            assert(pow(a,k,63)==binpow(a,k,63));
    assert(exp(poly{0,1},5)==exp_ref(poly{0,1},5));
    assert(log(poly{},0).empty());assert(exp(poly{1},0).empty());assert(pow(poly{},0,0).empty());
    assert(sqrt(poly{2},0,no_root)==std::optional(poly{}));
    assert(sqrt(poly(7),7,no_root)==std::optional(poly(7)));
    assert(!sqrt(poly{0,1},3,no_root));
    assert(!sqrt(poly{1},3,no_root));
    assert(!sqrt(poly{1},4,[](mint)->std::optional<mint>{return mint(2);}));
    must_throw<std::invalid_argument>([]{log(poly{},1);});
    must_throw<std::invalid_argument>([]{log(poly{0},1);});
    must_throw<std::invalid_argument>([]{exp(poly{1},1);});
    must_throw<std::length_error>([]{exp(poly{},analytic_max_size+1);});
    must_throw<std::length_error>([]{log(poly{},analytic_max_size+1);});
    must_throw<std::length_error>([]{pow(poly{},0,analytic_max_size+1);});
    must_throw<std::length_error>([&]{sqrt(poly{},analytic_max_size+1,no_root);});
    std::cout<<"fast analytic FPS: differential and domain checks passed\n";
}
