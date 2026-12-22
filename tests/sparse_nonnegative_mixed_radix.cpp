#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using M=SparseNonnegativeMethod;
using S=SparseNonnegativeStatus;
using V=std::vector<T>;

static std::mt19937_64 rng(1095821730927ULL);
static std::size_t packed_pairs=0,public_queries=0,sum_values=0,rejected=0;

V brute(const V& a,const V& b){
    std::map<U,W> out;
    for(auto x:a)if(x.coefficient)for(auto y:b)if(y.coefficient)
        out[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
    V ans;
    for(auto [p,c]:out){
        assert(c<=std::numeric_limits<U>::max());
        ans.push_back({p,U(c)});
    }
    return ans;
}

V axis_grid(const std::array<U,4>& base,const std::array<int,4>& count,
            bool trim=false,U scale=1){
    V out;
    for(int i=0;i<count[0];++i)for(int j=0;j<count[1];++j)
        for(int k=0;k<count[2];++k)for(int z=0;z<count[3];++z){
            const auto x=U(i)*base[0]+U(j)*base[1]+U(k)*base[2]+U(z)*base[3];
            if(x&&trim&&rng()%5==0)continue;
            out.push_back({x,1+(rng()%11)*scale});
        }
    assert(std::is_sorted(out.begin(),out.end(),sparse_nonnegative_detail::by_exponent));
    return out;
}

unsigned check_private(const V& a,const V& b,std::size_t lim){
    for(const auto* xs:{&a,&b})for(std::size_t j=1;j<xs->size();++j)
        assert((*xs)[j-1].exponent<(*xs)[j].exponent);
    auto p=sparse_nonnegative_detail::mixed_dense_plan(a,b,lim);
    if(!p.a){++rejected;return 0;}
    assert(p.size()<=lim);
    for(const auto* xs:{&a,&b}){
        std::size_t prev=0;
        for(std::size_t j=0;j<xs->size();++j){
            const auto x=(*xs)[j].exponent;
            const auto q=p.pack(x);
            assert(p.unpack(q)==x);
            if(j)assert(prev<q);
            prev=q;
        }
    }
    std::map<std::size_t,U> decoded;
    for(auto x:a)for(auto y:b){
        const auto index=p.pack(x.exponent)+p.pack(y.exponent);
        assert(index<p.size());
        const U e=x.exponent+y.exponent;
        assert(p.unpack(index)==e);
        const auto [at,inserted]=decoded.emplace(index,e);
        assert(inserted||at->second==e);
        ++packed_pairs;
    }
    bool first=true;U prev=0;
    for(auto [idx,e]:decoded){assert(first||e>prev);first=false;prev=e;}
    return p.depth;
}

void check_public(const V& a,const V& b,SparseNonnegativeOptions o,bool mandatory){
    const auto exp=brute(a,b);
    const auto got=sparse_nonnegative_convolution(a,b,o);
    if(got.status==S::work_limit&&!mandatory){assert(got.terms.empty());return;}
    const auto want=exp.size()>o.max_output?S::output_limit:S::exact;
    if(got.status!=want||(want==S::exact?got.terms!=exp:!got.terms.empty())){
        std::cerr<<"FAIL a="<<a.size()<<" b="<<b.size()<<" lim="<<o.max_dense_span
                 <<" expected="<<exp.size()<<" got="<<got.terms.size()<<" status="<<int(got.status)
                 <<" route="<<int(got.method)<<" samples="<<public_queries<<'\n';
        std::abort();
    }
    ++public_queries;
    sum_values+=exp.size();
}

int main(){
    SparseNonnegativeOptions dense;
    dense.method=M::dense;dense.max_dense_span=1u<<15;dense.max_folds=0;
    SparseNonnegativeOptions planned=dense;planned.method=M::automatic;planned.max_pair_products=0;
    const std::array<U,4> three{83'456'789'001'200'003ULL,78'912'382'031ULL,10'030'137ULL,1};
    const std::array<U,4> four{53'456'789'081'200'003ULL,78'912'382'549ULL,10'030'027ULL,7};
    for(auto base:{three,four}){
        const bool d4=base==four;
        auto a=axis_grid(base,{3,4,3,d4?2:1},false,1'300'000);
        auto b=axis_grid(base,{5,3,2,d4?3:1},false,1'120'000);
        assert(check_private(a,b,1u<<15)==(d4?3u:2u));
        check_public(a,b,dense,true);check_public(a,b,planned,true);
        const U hi=std::numeric_limits<U>::max()-(a.back().exponent+b.back().exponent);
        for(auto& x:a)x.exponent+=hi-17;
        for(auto& x:b)x.exponent+=17;
        std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);
        check_public(a,b,dense,true);check_public(a,b,planned,true);
    }
    for(int i=0;i<670;++i){
        std::array<U,4> base{i%4==0?four[0]:three[0],three[1]+(rng()%53),four[2]+(rng()%79),1+rng()%13};
        const int last=i%2?2:1;
        auto a=axis_grid(base,{2+int(rng()%3),2+int(rng()%3),2+int(rng()%2),last},i%3!=0);
        auto b=axis_grid(base,{2+int(rng()%2),2+int(rng()%3),2+int(rng()%2),last},i%4!=0);
        if(i%5==0){a.back().exponent+=37+rng()%1200;b.back().exponent+=1+rng()%31;}
        check_private(a,b,1u<<12);
        if(i%11==0)a.back().coefficient=(std::numeric_limits<U>::max()-1)/(11*b.size()+1)-11*a.size();
        if(i%7==0){
            a.push_back({a.front().exponent,3});
            b.push_back({b.back().exponent,0});
            std::shuffle(a.begin(),a.end(),rng);
        }
        check_public(a,b,i%3?dense:planned,false);
    }
    for(int i=0;i<800;++i){
        const U radix=(U(1)<<46)+1+rng()%935;
        V a{{0,1},{radix-1,2},{radix+1,3},{2*radix+7,1}};
        V b{{0,3},{radix-7,1},{radix+11,2},{2*radix+4,1}};
        if(i%2){const U offset=10+rng()%4;for(auto& x:a)x.exponent+=offset;}
        if(i%3==0){const U offset=10+rng()%9;for(auto& x:b)x.exponent+=offset;}
        check_private(a,b,1024);
        check_public(a,b,planned,false);
    }
    {
        const auto a=axis_grid(four,{3,4,3,3}),b=axis_grid(four,{4,3,2,2});
        const auto expected=brute(a,b);
        auto limit=planned;limit.max_output=expected.size()-1;
        assert(limit.max_output>=a.size()+b.size()-1);
        check_public(a,b,limit,true);
        limit.max_dense_span=1;limit.max_output=expected.size();
        const auto got=sparse_nonnegative_convolution(a,b,limit);
        assert(got.status==S::work_limit&&got.terms.empty());
    }
    std::cout<<"accepted public comparisons "<<public_queries<<", oracle output terms "<<sum_values
             <<", private packed pair checks "<<packed_pairs<<", exact-budget plan rejections "<<rejected<<'\n';
}
