#include "../daily/optimization/SimplexProjection.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;

static V exhaustive(const V& y,R mass) {
    for (std::uint64_t mask=1;mask<(std::uint64_t{1}<<y.size());++mask) {
        R sum=0;
        unsigned count=0;
        for (std::size_t i=0;i<y.size();++i) if ((mask>>i)&1) {
            sum+=y[i];
            ++count;
        }
        const R threshold=(sum-mass)/count;
        V out(y.size());
        bool feasible=true;
        for (std::size_t i=0;i<y.size();++i) {
            if ((mask>>i)&1) {
                if (y[i]<threshold) { feasible=false;break; }
                out[i]=y[i]-threshold;
            } else if (y[i]>threshold) { feasible=false;break; }
        }
        if (feasible) return out;
    }
    assert(false);
    return {};
}

static void compare(const V& a,const V& b) {
    assert(a.size()==b.size());
    for (std::size_t i=0;i<a.size();++i) assert(std::abs(a[i]-b[i])<2e-12L);
}

int main() {
    std::mt19937 rng(667582);
    for (int z=0;z<3800;++z) {
        V y(1+rng()%11);
        for (auto& v:y) v=(int(rng()%101)-50)/4.L;
        const R mass=(1+rng()%341)/4.L;
        const auto reference=exhaustive(y,mass);
        const auto x=simplex_projection(y,mass);
        compare(x,reference);
        V abs=y;
        R total=0;
        for (auto& v:abs) { v=std::abs(v);total+=v; }
        const auto l1=l1_ball_projection(y,mass);
        if (total<=mass) assert(l1==y);
        else {
            auto best=exhaustive(abs,mass);
            for (std::size_t i=0;i<best.size();++i) best[i]=std::copysign(best[i],y[i]);
            compare(l1,best);
        }
        // Independently test the variational inequality on random feasible points.
        for (int q=0;q<6;++q) {
            V other(y.size());
            R sum=0;
            for (auto& v:other) { v=1+rng()%91;sum+=v; }
            R dot=0;
            for (std::size_t i=0;i<y.size();++i) {
                const auto p=other[i]*mass/sum;
                dot+=(y[i]-x[i])*(p-x[i]);
            }
            assert(dot<1e-10L);
        }
    }
    const auto wide=std::numeric_limits<R>::max();
    assert((simplex_projection(V{wide,wide,-wide})==V{0.5L,0.5L,0}));
    assert((simplex_projection(V{wide,std::nextafter(wide,0.L),-wide})==V{1,0,0}));
    assert((l1_ball_projection(V{-wide,wide,0},4)==V{-2,2,0}));
    assert((simplex_projection(V{3,-2,5},0)==V{0,0,0}));
    assert(simplex_projection({},0).empty()&&l1_ball_projection({},5).empty());
    try { (void)simplex_projection({});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)simplex_projection(V{0,1},-1);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)l1_ball_projection(V{wide,std::numeric_limits<R>::infinity()});assert(false); }
    catch (const std::invalid_argument&) {}
}
