#include "../daily/optimization/LimitedMemoryBFGS.hpp"
#include <cassert>
#include <limits>
#include <random>
#include <span>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;

int main() {
    std::mt19937 rng(240887);
    for (int z=0;z<1400;++z) {
        const auto n=1+rng()%17;
        V target(n),start(n),slope(n),coupling(n);
        for (std::size_t i=0;i<n;++i) {
            target[i]=(int(rng()%280)-140)/13.L;
            start[i]=(int(rng()%280)-140)/17.L;
            slope[i]=1+(rng()%60)/10.L;
            coupling[i]=(int(rng()%280)-140)/170.L;
        }
        std::size_t calls=0;
        const auto f=[&](std::span<const R> x) {
            ++calls;
            R value=0,projection=0;
            V g(n);
            for (std::size_t i=0;i<n;++i) {
                const R d=x[i]-target[i];
                g[i]=d*slope[i];
                value+=d*g[i]/2;
                projection+=d*coupling[i];
            }
            for (std::size_t i=0;i<n;++i) g[i]+=projection*coupling[i];
            value+=projection*projection/2;
            return LBFGSEvaluation{value,std::move(g)};
        };
        const auto opt=limited_memory_bfgs(f,start,{z%4?9U:0U,400,35,1e-9L,z%4?1.L:0.08L,1e-4L});
        assert(opt.status==LBFGSStatus::converged&&opt.evaluations==calls);
        assert(opt.value<1e-16L&&opt.gradient_norm<=1e-9L);
        for (std::size_t i=0;i<n;++i) assert(std::abs(opt.x[i]-target[i])<1e-8L);
    }
    const auto rosen=[](std::span<const R> x) {
        const auto b=x[1]-x[0]*x[0],c=1-x[0];
        return LBFGSEvaluation{100*b*b+c*c,V{-400*x[0]*b-2*c,200*b}};
    };
    const auto valley=limited_memory_bfgs(rosen,{-1.2L,1},{10,3000,50,1e-9L,1,1e-4L});
    assert(valley.status==LBFGSStatus::converged&&valley.value<1e-16L);
    assert(std::abs(valley.x[0]-1)<1e-8L&&std::abs(valley.x[1]-1)<1e-8L);
    const auto limit=limited_memory_bfgs(rosen,{-1.2L,1},{8,0});
    assert(limit.status==LBFGSStatus::iteration_limit&&limit.evaluations==1);

    unsigned outside=0;
    const auto barrier=[&](std::span<const R> x) {
        if (x[0]<=0) {++outside;return LBFGSEvaluation{std::numeric_limits<R>::infinity(),V(1)};}
        const auto d=x[0]-0.02L;
        return LBFGSEvaluation{d*d/2-0.001L*std::log(x[0]),V{d-0.001L/x[0]}};
    };
    const auto domain=limited_memory_bfgs(barrier,{1},{8,500,55,1e-8L,20,1e-4L});
    const auto analytic=(0.02L+std::sqrt(0.0004L+0.004L))/2;
    assert(domain.status==LBFGSStatus::converged&&outside&&std::abs(domain.x[0]-analytic)<1e-7L);
    const auto open=[](std::span<const R> x) {
        return LBFGSEvaluation{x[0]>=0?x[0]:std::numeric_limits<R>::infinity(),V{1}};
    };
    const auto blocked=limited_memory_bfgs(open,{0},{8,500,5});
    assert(blocked.status==LBFGSStatus::line_search_failed&&blocked.x[0]==0&&blocked.evaluations==6);
    const auto nonfinite=limited_memory_bfgs(open,{-1});
    assert(nonfinite.status==LBFGSStatus::breakdown);
    try { (void)limited_memory_bfgs(rosen,{0,0},{8,300,0});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)limited_memory_bfgs([](std::span<const R>){return LBFGSEvaluation{0,{}};},{1});assert(false); }
    catch (const std::invalid_argument&) {}
}
