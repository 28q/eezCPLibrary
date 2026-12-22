#include "fast/convolution/SparseNonnegativeConvolution.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <vector>

using namespace eez::fast;
namespace d = eez::fast::sparse_nonnegative_detail;
using U = std::uint64_t;
using W = __uint128_t;
using T = SparseNonnegativeTerm;
using V = std::vector<T>;
using S = SparseNonnegativeStatus;
using M = SparseNonnegativeMethod;
constexpr U umax = std::numeric_limits<U>::max();
struct Group { U origin, first, second; };
static void by_exp(V& a) {
    std::sort(a.begin(), a.end(), [](T x, T y) { return x.exponent < y.exponent; });
}
int main() {
    std::mt19937_64 rng(0x243f6a8885a308d3ULL);
    std::size_t verified = 0, clipped = 0;
    for (unsigned trial = 0; trial < 28; ++trial) {
        const U step = trial % 2 ? 1'000'000'007 : 700'000'007'123ULL;
        const U na = 1'857 + 17 * trial, nb = 2'211 + 11 * trial;
        const unsigned ca = 2 + trial % 2, cb = 2 + (trial / 2) % 2;
        const U weight = trial % 3 == 0 ? 137'000 : 1;
        std::array<Group,3> a{{{0, weight, weight + 1}, {step * 7 / 10, weight+3, weight+5},
                              {step / 4 + 117, weight+17, weight+21}}};
        std::array<Group,3> b{{{0, weight+2, weight+3}, {step * 7 / 10, weight+6, weight+11},
                              {step * 79 / 100 + 17, weight+23, weight+31}}};
        const auto max_origin = [](const auto& gs, unsigned count) {
            U high = 0;
            for (unsigned i = 0; i < count; ++i) high = std::max(high,gs[i].origin);
            return high;
        };
        const U top = (na+nb-2)*step+max_origin(a,ca)+max_origin(b,cb);
        const U sa = trial % 5 == 0 ? (umax-top)/2 : 13;
        const U sb = trial % 5 == 0 ? umax-top-sa : 21;
        for(auto& x:a)x.origin+=sa;
        for(auto& x:b)x.origin+=sb;
        const auto make = [&](const auto& gs,U n,unsigned c) {
            V v;
            for(unsigned r=0;r<c;++r)
                for(U i=0;i<n;++i)
                    v.push_back({gs[r].origin+i*step,i%2?gs[r].second:gs[r].first});
            by_exp(v);
            return v;
        };
        V x=make(a,na,ca), y=make(b,nb,cb);
        std::map<U,W> expected;
        for(unsigned i=0;i<ca;++i)for(unsigned j=0;j<cb;++j){
            const auto u=a[i],v=b[j];
            // Count even/odd left-index choices in the exact valid interval.
            for(U k=0;k<na+nb-1;++k){
                const U lo=k+1>nb?k+1-nb:0, hi=std::min(k,na-1);
                assert(lo<=hi);
                const U even=hi/2+(lo==0?1:0)-(lo==0?0:(lo-1)/2);
                const U odd=hi-lo+1-even;
                const U first=k%2?v.second:v.first,second=k%2?v.first:v.second;
                expected[u.origin+v.origin+k*step]+=W(even)*u.first*first+W(odd)*u.second*second;
            }
        }
        V want;
        W mass=0;
        for(auto [e,c]:expected){assert(c<=umax);mass+=c;want.push_back({e,static_cast<U>(c)});}
        assert(mass<=umax);
        SparseNonnegativeOptions options;
        options.max_dense_span=options.max_transform=8192;
        options.max_folds=0;
        const auto plan=d::ladder_plan(x,y,options,options.max_dense_span);
        assert(plan.tiles.n && plan.tiles.step==step && plan.tiles.a.size()==ca && plan.tiles.b.size()==cb);
        V local;
        assert(d::tiled(plan.a,plan.b,plan.tiles,want.size(),local)==S::exact && local==want);
        std::shuffle(x.begin(),x.end(),rng);
        std::shuffle(y.begin(),y.end(),rng);
        const auto got=sparse_nonnegative_convolution(x,y,options);
        assert(got.status==S::exact && got.method==M::dense && got.folds==0 && got.terms==want);
        auto cap=options;cap.max_output=want.size()-1;
        const auto short_result=sparse_nonnegative_convolution(x,y,cap);
        assert(short_result.status==S::output_limit && short_result.terms.empty());
        auto forced=options;forced.method=M::folded;
        assert(sparse_nonnegative_convolution(x,y,forced).status==S::work_limit);
        verified+=want.size();
        clipped+=trial%5==0;
    }
    V scattered;
    for(U i=0;i<4200;++i)scattered.push_back({i*1'000'000'007ULL+rng()%9'999'991,1});
    assert(!d::ladder_plan(scattered,scattered,{},8192).tiles.n);
    std::cout<<"28 exact ladders, "<<verified<<" coefficients, "<<clipped<<" full uint64 maxima, carry/cap rejection\n";
}
