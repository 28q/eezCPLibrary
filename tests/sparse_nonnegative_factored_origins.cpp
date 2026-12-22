#include "fast/convolution/SparseNonnegativeConvolution.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <vector>

using namespace eez::fast;
namespace d=eez::fast::sparse_nonnegative_detail;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using V=std::vector<T>;
using S=SparseNonnegativeStatus;
using M=SparseNonnegativeMethod;
constexpr U umax=std::numeric_limits<U>::max();
struct Input { V terms,origins,shape; };
static V to_terms(const std::map<U,W>& p){
    V v;
    W mass=0;
    for(auto [e,c]:p){
        assert(c&&c<=umax);
        mass+=c;
        v.push_back({e,static_cast<U>(c)});
    }
    assert(mass<=umax);
    return v;
}
static V product(const V& a,const V& b){
    std::map<U,W> p;
    for(T x:a)for(T y:b){
        assert(W(x.exponent)+y.exponent<=umax);
        p[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
    }
    return to_terms(p);
}
static Input make(U period,U n,std::array<U,3> residues,unsigned classes,bool side,bool mass,
                  unsigned width,std::mt19937_64& rng){
    Input out;
    for(unsigned i=0;i<width;++i)
        if(i%9!=3+unsigned(side))out.shape.push_back({i,1+(3*i+unsigned(side))%5});
    for(U q=0;q<n;++q)for(unsigned j=0;j<classes;++j){
        const U origin=q*period+residues[j];
        const U scale=mass&&q==4&&j==1?17'000'003:1+rng()%35;
        out.origins.push_back({origin,scale});
        for(T t:out.shape)out.terms.push_back({origin+t.exponent,scale*t.coefficient});
    }
    return out;
}
static void move(Input& p,U shift){
    for(T& x:p.terms)x.exponent+=shift;
    for(T& x:p.origins)x.exponent+=shift;
}
int main(){
    std::mt19937_64 rng(0x35be2e9efae4c671ULL);
    std::size_t outputs=0,overlap=0,full=0;
    for(unsigned t=0;t<26;++t){
        // Consecutive origins within each input are far apart, while the two
        // products of cross phases may begin only a few integer points apart.
        const bool t_public=t>=22;
        const U period=t%2?1'000'000'013'127ULL:17'241'579'181'325'237ULL;
        const unsigned groups=t_public?3:2;
        const U na=t_public?171:73+t,nb=t_public?167:83+t;
        const std::array<U,3> ra=t_public?std::array<U,3>{0,period/10*3+173,period/10*7+101}
                                             :std::array<U,3>{0,period/3,0};
        const std::array<U,3> rb=t_public?std::array<U,3>{0,period/10*4+197,period/10*8+619}
                                             :std::array<U,3>{0,period/3+(t%3?4:1000),0};
        Input a=make(period,na,ra,groups,false,t%4==0,t_public?32:24,rng);
        Input b=make(period,nb,rb,groups,true,t%4==0,t_public?32:23,rng);
        if(t%4==0){
            const W top=W(a.terms.back().exponent)+b.terms.back().exponent;
            assert(top<=umax);
            const U extra=umax-static_cast<U>(top),left=extra/2;
            move(a,left);move(b,extra-left);++full;
        }
        const auto high=product(a.origins,b.origins),low=product(a.shape,b.shape);
        const auto expected=product(high,low);
        if(high.size()*low.size()>expected.size())++overlap;
        if(t==0)assert(product(a.terms,b.terms)==expected);
        SparseNonnegativeOptions opts;
        opts.max_output=expected.size();
        d::Result r;
        assert(d::factored_origin_product(a.terms,b.terms,opts,opts.max_dense_span,r));
        assert(r.status==S::exact&&r.terms==expected&&r.method==M::dense);
        d::Result short_r;
        opts.max_output=expected.size()-1;
        assert(d::factored_origin_product(a.terms,b.terms,opts,opts.max_dense_span,short_r));
        assert(short_r.status==S::output_limit&&short_r.terms.empty());
        d::Result tiny_r;
        opts.max_output=1;
        assert(d::factored_origin_product(a.terms,b.terms,opts,opts.max_dense_span,tiny_r));
        assert(tiny_r.status==S::output_limit&&tiny_r.terms.empty());
        opts.max_output=expected.size();
        opts.max_pair_products=a.origins.size()*b.origins.size()-1;
        d::Result declined;
        assert(!d::factored_origin_product(a.terms,b.terms,opts,opts.max_dense_span,declined));
        assert(declined.method==M::automatic&&declined.terms.empty());
        auto broken=a.terms;
        ++broken[25].coefficient;
        opts.max_pair_products=1'000'000;
        assert(!d::factored_origin_product(broken,b.terms,opts,opts.max_dense_span,declined));
        assert(!d::factored_origin_product(a.terms,b.terms,opts,16,declined));
        if(t_public){
            opts.max_folds=0;
            std::shuffle(a.terms.begin(),a.terms.end(),rng);
            std::shuffle(b.terms.begin(),b.terms.end(),rng);
            const auto result=sparse_nonnegative_convolution(a.terms,b.terms,opts);
            assert(result.status==S::exact&&result.method==M::dense&&result.folds==0&&result.terms==expected);
            opts.method=M::folded;
            assert(sparse_nonnegative_convolution(a.terms,b.terms,opts).status==S::work_limit);
        }
        outputs+=expected.size();
    }
    assert(overlap&&full);
    std::cout<<"26 exact origin factorizations, "<<outputs<<" coefficients, "<<overlap<<" overlap controls, "<<full<<" uint64 top controls\n";
}
