#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AdaptiveRK45.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AdaptiveRK45.hpp.html
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RK45Options {
    long double initial_step=0.01L,abs_tol=1e-9L,rel_tol=1e-9L;
    std::size_t max_attempts=100000;
};

enum class RK45Status { reached_end, attempt_limit, step_underflow, nonfinite };

struct RK45Solution {
    long double time;
    std::vector<long double> state;
    std::size_t accepted=0,rejected=0,evaluations=0;
    RK45Status status=RK45Status::reached_end;
};

// f(t, state, derivative) fills the entire derivative span.
template<class Function>
RK45Solution adaptive_rk45(Function&& f,long double start,long double end,
                           std::vector<long double> state,RK45Options options={}) {
    using R=long double;
    using V=std::vector<R>;
    if (!std::isfinite(start)||!std::isfinite(end)||
        !std::isfinite(options.initial_step)||!(options.initial_step>0)||
        !std::isfinite(options.abs_tol)||!(options.abs_tol>0)||
        !std::isfinite(options.rel_tol)||!(options.rel_tol>=0&&options.rel_tol<=1))
        throw std::invalid_argument("invalid RK45 options");
    const auto finite=[](const V& v) {
        return std::all_of(v.begin(),v.end(),[](R x){return std::isfinite(x);});
    };
    if (!finite(state)) throw std::invalid_argument("invalid RK45 state");
    RK45Solution out{start,std::move(state)};
    if (start==end) return out;

    static constexpr std::array<R,7> c{0.L,1.L/5,3.L/10,4.L/5,8.L/9,1.L,1.L};
    static constexpr R a[7][7]{
        {},
        {1.L/5},
        {3.L/40,9.L/40},
        {44.L/45,-56.L/15,32.L/9},
        {19372.L/6561,-25360.L/2187,64448.L/6561,-212.L/729},
        {9017.L/3168,-355.L/33,46732.L/5247,49.L/176,-5103.L/18656},
        {35.L/384,0.L,500.L/1113,125.L/192,-2187.L/6784,11.L/84}
    };
    static constexpr std::array<R,7> b4{5179.L/57600,0.L,7571.L/16695,393.L/640,
                                        -92097.L/339200,187.L/2100,1.L/40};
    const auto n=out.state.size();
    std::array<V,7> k;
    for (auto& v:k) v.resize(n);
    V stage(n);
    const R direction=start<end?1.L:-1.L;
    R h=options.initial_step;
    for (std::size_t attempt=0;attempt<options.max_attempts;++attempt) {
        const R t=out.time;
        const R next=std::abs(end-t)<=h?end:
            (direction>0?std::min(end,t+h):std::max(end,t-h));
        const R dt=next-t;
        if (next==t||!std::isfinite(dt)) {
            out.status=RK45Status::step_underflow;
            return out;
        }
        for (std::size_t s=0;s<7;++s) {
            for (std::size_t i=0;i<n;++i) {
                R total=0;
                for (std::size_t j=0;j<s;++j) total+=a[s][j]*k[j][i];
                stage[i]=out.state[i]+dt*total;
            }
            if (!finite(stage)) { out.status=RK45Status::nonfinite; return out; }
            std::fill(k[s].begin(),k[s].end(),std::numeric_limits<R>::quiet_NaN());
            f(std::lerp(t,next,c[s]),std::span<const R>(stage),std::span<R>(k[s]));
            ++out.evaluations;
            if (!finite(k[s])) { out.status=RK45Status::nonfinite; return out; }
        }
        // The last stage is the fifth-order estimate. Form the embedded difference
        // directly from coefficients rather than subtracting two rounded states.
        R error=0;
        for (std::size_t i=0;i<n;++i) {
            R diff=0;
            for (std::size_t j=0;j<7;++j) diff+=(a[6][j]-b4[j])*k[j][i];
            const R scale=std::max(std::abs(out.state[i]),std::abs(stage[i]));
            const R tol=options.abs_tol+options.rel_tol*scale;
            const R local=std::abs(dt*diff);
            if (!std::isfinite(local)) { out.status=RK45Status::nonfinite; return out; }
            error=std::max(error,local/tol);
        }
        if (error<=1) {
            out.time=next;
            out.state.swap(stage);
            ++out.accepted;
            if (next==end) return out;
        } else ++out.rejected;
        const R factor=error==0?5.L:std::clamp(0.9L*std::pow(error,-0.2L),0.2L,5.L);
        h=std::min(std::numeric_limits<R>::max(),std::abs(dt)*factor);
    }
    out.status=RK45Status::attempt_limit;
    return out;
}

} // namespace eez::daily
