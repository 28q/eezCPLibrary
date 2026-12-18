#include "../daily/linear-algebra/RestartedGMRES.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;

int main() {
    std::mt19937 rng(2704499);
    for (int z=0;z<1150;++z) {
        const auto n=1+rng()%18;
        std::vector<V> a(n,V(n));
        for (std::size_t i=0;i<n;++i) {
            R abs_sum=0;
            for (std::size_t j=0;j<n;++j) if (i!=j) {
                a[i][j]=(int(rng()%13)-6)/8.L;
                abs_sum+=std::abs(a[i][j]);
            }
            a[i][i]=abs_sum+3;
        }
        std::size_t calls=0;
        const auto apply=[&](std::span<const R> x) {
            ++calls;
            V y(n);
            for (std::size_t i=0;i<n;++i)
                for (std::size_t j=0;j<n;++j) y[i]+=a[i][j]*x[j];
            return y;
        };
        V target(n),start(n);
        for (auto& d:target) d=(int(rng()%260)-130)/8.L;
        for (auto& d:start) d=(int(rng()%260)-130)/8.L;
        const V b=apply(target);
        calls=0;
        const GMRESOptions options{1+rng()%15,250,1e-12L,1e-12L};
        const auto out=restarted_gmres(apply,b,options,start);
        assert(out.status==GMRESStatus::converged&&out.applications==calls);
        const auto ax=apply(out.x);
        R resid=0;
        for (std::size_t i=0;i<n;++i) {
            resid=std::hypot(resid,b[i]-ax[i]);
            assert(std::abs(out.x[i]-target[i])<1e-8L);
        }
        assert(resid==out.residual_norm);
    }
    // A nonnormal Jordan band (not SPD); no dense matrix storage.
    const V v(1200,1);
    const auto band=[](std::span<const R> x) {
        V y(x.size());
        for (std::size_t i=0;i<x.size();++i)
            y[i]=3*x[i]+(i+1<x.size()?2*x[i+1]:0);
        return y;
    };
    const auto b=band(v);
    const auto wide=restarted_gmres(band,b,{12,180,1e-12L,0});
    assert(wide.status==GMRESStatus::converged);
    for (auto e:wide.x) assert(std::abs(e-1)<1e-8L);
    const V zeros(v.size());
    const auto zero=restarted_gmres(band,zeros);
    assert(zero.status==GMRESStatus::converged&&zero.iterations==0&&zero.residual_norm==0);
    const auto limited=restarted_gmres(band,b,{1,1,1e-18L,0});
    assert(limited.status==GMRESStatus::iteration_limit&&limited.iterations==1&&limited.applications==3);
    const auto singular=restarted_gmres([](std::span<const R> x){return V(x.size());},b);
    assert(singular.status==GMRESStatus::breakdown&&singular.residual_norm>0);
    const auto nonfinite=restarted_gmres([](std::span<const R> x){return V(x.size(),std::numeric_limits<R>::infinity());},b);
    assert(nonfinite.status==GMRESStatus::breakdown&&!std::isfinite(nonfinite.residual_norm));
    try { (void)restarted_gmres(band,b,{0});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)restarted_gmres([](std::span<const R>){return V();},b);assert(false); }
    catch (const std::invalid_argument&) {}
}
