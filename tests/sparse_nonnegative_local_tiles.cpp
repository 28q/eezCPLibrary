#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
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
namespace d=eez::fast::sparse_nonnegative_detail;

std::vector<T> brute(std::vector<T> const& a,std::vector<T> const& b) {
    std::map<U,W> r;
    for(const auto x:a)for(const auto y:b)r[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
    std::vector<T> out;
    for(const auto& [e,c]:r){assert(c<=~U(0));if(c)out.push_back({e,static_cast<U>(c)});}
    return out;
}
int main() {
    std::mt19937_64 rng(0x1bf2357890daf421ULL);
    std::array<unsigned,4> counts{};
    std::size_t terms=0,nontrivial=0,rejected=0;
    for(int k=0;k<180;++k) {
        std::vector<T> a,b;
        const bool overlapping=k%2;
        const unsigned weight_mode=static_cast<unsigned>(k%3)+1;
        const auto make=[&](std::vector<T>& x,int base) {
            for(int i=0;i<4+k%4;++i) {
                const U s=U(i)*U(17+base)*(1ULL<<41)+(rng()%(overlapping?17:(1ULL<<36)));
                for(unsigned j=0;j<32+static_cast<unsigned>((k+i)%30);++j) if(j<16 || rng()%4) {
                    const U w=weight_mode==3 && !i && j==7 ? 3'000'000'001ULL :
                              1+rng()%(weight_mode==2 ? 250'001 : 11);
                    x.push_back({s+j,w});
                }
            }
        };
        make(a,0);make(b,overlapping?0:2);
        const auto sa=std::accumulate(a.begin(),a.end(),U(0),[](U a,T b){return a+b.coefficient;});
        const auto sb=std::accumulate(b.begin(),b.end(),U(0),[](U a,T b){return a+b.coefficient;});
        assert(W(sa)*sb<=~U(0));
        const auto ref=brute(a,b);
        SparseNonnegativeOptions o;
        o.max_pair_products=0;
        o.max_transform=1024;
        o.max_dense_span=1024;
        const auto plan=d::tiled_plan(a,b,o,o.max_dense_span);
        assert(plan.n>0 && plan.moduli==weight_mode);
        ++counts[plan.moduli];terms+=ref.size();
        std::vector<T> r;
        assert(d::tiled(a,b,plan,o.max_output,r)==S::exact&&r==ref);
        r.clear();
        assert(d::tiled(a,b,plan,ref.size()-1,r)==S::output_limit);++nontrivial;
        auto tiny=o; tiny.max_transform=8;
        assert(!d::tiled_plan(a,b,tiny,o.max_dense_span).n);
        ++rejected;
        if(k%10==0) {
            const U shift_a=(~U(0)-ref.back().exponent)/2;
            const U shift_b=~U(0)-ref.back().exponent-shift_a;
            for(auto& t:a)t.exponent+=shift_a;
            for(auto& t:b)t.exponent+=shift_b;
            std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);
            auto expected=ref;
            for(auto& t:expected)t.exponent+=shift_a+shift_b;
            auto result=sparse_nonnegative_convolution(a,b,o);
            assert(result.status==S::exact&&result.terms==expected);
            o.max_output=expected.size()-1;
            result=sparse_nonnegative_convolution(a,b,o);
            assert(result.status==S::output_limit&&result.terms.empty());
        }
    }
    std::vector<T>x,y;
    for(U i=0;i<421;++i)x.push_back({i*(1ULL<<38)+(i%7),1});
    for(U i=0;i<479;++i)y.push_back({i*(1ULL<<34)+(i%13),1});
    SparseNonnegativeOptions o;o.max_pair_products=0;
    assert(!d::tiled_plan(x,y,o,o.max_dense_span).n);
    // End-to-end automatic selection on irregular offsets: neither
    // whole-span nor mixed-radix packing can find a plan within the cap.
    std::vector<T> u,v;
    for(U i=0;i<8;++i)for(U j=0;j<49;++j){
        u.push_back({i*(1ULL<<51)+j,3+(i+j)%29});
        v.push_back({i*(1ULL<<51)+j,2+(i+2*j)%17});
    }
    // Give each dense interval its own reproducible, irregular lower offset.
    for(U i=1;i<8;++i) {
        const U su=rng()%(1ULL<<43), sv=rng()%(1ULL<<43);
        for(U j=0;j<49;++j) {u[i*49+j].exponent+=su;v[i*49+j].exponent+=sv;}
    }
    o.max_dense_span=1024;
    assert(!d::dense_plan(u,v,o.max_dense_span).a);
    assert(!d::mixed_dense_plan(u,v,o.max_dense_span).a);
    assert(d::tiled_plan(u,v,o,o.max_dense_span).n);
    const auto actual=sparse_nonnegative_convolution(u,v,o);
    assert(actual.status==S::exact&&actual.method==M::dense&&actual.folds==0&&actual.terms==brute(u,v));
    const std::vector<T> singleton{{23,7}};
    const auto one=sparse_nonnegative_convolution(singleton,v,o);
    assert(one.status==S::exact&&one.method==M::direct&&one.terms==brute(singleton,v));
    assert(counts[1]==60&&counts[2]==60&&counts[3]==60&&nontrivial==180&&rejected==180);
    std::cout<<"exact tiled oracle 180 ("<<counts[1]<<" single, "<<counts[2]<<" two, "<<counts[3]
             <<" three CRT primes), "<<terms<<" output terms, overlap/output-budget/UINT64 max and sparse rejection pass\n";
}
