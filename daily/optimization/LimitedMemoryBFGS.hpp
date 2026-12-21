#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LimitedMemoryBFGS.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/LimitedMemoryBFGS.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <deque>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class LBFGSStatus { converged,iteration_limit,line_search_failed,breakdown };
struct LBFGSOptions {
    std::size_t memory=8,max_iterations=300,max_backtracks=40;
    long double gradient_tolerance=1e-8L,initial_step=1,armijo=1e-4L;
};
struct LBFGSEvaluation {
    long double value;
    std::vector<long double> gradient;
};
struct LBFGSResult {
    std::vector<long double> x;
    long double value,gradient_norm;
    std::size_t iterations=0,evaluations=0;
    LBFGSStatus status=LBFGSStatus::breakdown;
};

// Smooth unconstrained local minimization with objective and gradient callback.
template<class Evaluate>
LBFGSResult limited_memory_bfgs(Evaluate&& evaluate,std::vector<long double> initial,
                                LBFGSOptions options={}) {
    using R=long double;
    using V=std::vector<R>;
    const auto n=initial.size();
    const auto finite=[](const V& v) {
        return std::all_of(v.begin(),v.end(),[](R x){return std::isfinite(x);});
    };
    if (!finite(initial)||!options.max_backtracks||
        !(options.gradient_tolerance>=0&&std::isfinite(options.gradient_tolerance))||
        !(options.initial_step>0&&std::isfinite(options.initial_step))||
        !(options.armijo>0&&options.armijo<1))
        throw std::invalid_argument("invalid L-BFGS options or initial point");
    const auto norm=[](const V& v) {
        R s=0;
        for (const auto x:v) s=std::hypot(s,x);
        return s;
    };
    const auto dot=[&](const V& a,const V& b) {
        R x=0;
        for (std::size_t i=0;i<n;++i) x=std::fma(a[i],b[i],x);
        return x;
    };
    const auto axpy=[&](V& a,R factor,const V& b) {
        for (std::size_t i=0;i<n;++i) a[i]=std::fma(factor,b[i],a[i]);
    };
    const R inf=std::numeric_limits<R>::infinity();
    LBFGSResult out{std::move(initial),inf,inf};
    const auto call=[&](const V& point) {
        LBFGSEvaluation e=evaluate(point);
        ++out.evaluations;
        if (e.gradient.size()!=n) throw std::invalid_argument("invalid L-BFGS gradient size");
        return e;
    };
    auto current=call(out.x);
    if (!std::isfinite(current.value)||!finite(current.gradient)) return out;
    out.value=current.value;
    out.gradient_norm=norm(current.gradient);
    if (!std::isfinite(out.gradient_norm)) return out;

    struct Update { V s,y; R rho,scale; };
    std::deque<Update> history;
    V trial(n),direction;
    LBFGSEvaluation next{0,{}};
    R next_norm=0;
    const auto line_search=[&](R slope) {
        R step=options.initial_step;
        for (std::size_t k=0;k<options.max_backtracks&&step>0;++k,step/=2) {
            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(step,direction[i],out.x[i]);
            if (trial==out.x) break;
            if (!finite(trial)) continue;
            next=call(trial);
            if (!std::isfinite(next.value)||!finite(next.gradient)) continue;
            if (!(next.value<current.value&&
                  next.value<=std::fma(options.armijo*step,slope,current.value))) continue;
            next_norm=norm(next.gradient);
            if (std::isfinite(next_norm)) return true;
        }
        return false;
    };

    for (;;) {
        if (out.gradient_norm<=options.gradient_tolerance) {
            out.status=LBFGSStatus::converged;
            return out;
        }
        if (out.iterations==options.max_iterations) {
            out.status=LBFGSStatus::iteration_limit;
            return out;
        }

        direction=current.gradient;
        V alpha(history.size());
        for (std::size_t i=history.size();i-->0;) {
            const auto& h=history[i];
            alpha[i]=h.rho*dot(h.s,direction);
            axpy(direction,-alpha[i],h.y);
        }
        if (!history.empty()) for (auto& x:direction) x*=history.back().scale;
        for (std::size_t i=0;i<history.size();++i) {
            const auto& h=history[i];
            const R beta=h.rho*dot(h.y,direction);
            axpy(direction,alpha[i]-beta,h.s);
        }
        for (auto& x:direction) x=-x;
        R slope=dot(current.gradient,direction);
        const auto valid_slope=[](R x){return std::isfinite(x)&&x<0;};
        const auto steepest=[&]{
            history.clear();
            direction=current.gradient;
            for (auto& x:direction) x=-x;
            slope=dot(current.gradient,direction);
        };
        if (!valid_slope(slope)||!finite(direction)) steepest();
        if (!valid_slope(slope)) return out;
        bool accepted=line_search(slope);
        if (!accepted&&!history.empty()) {
            steepest();
            if (valid_slope(slope)) accepted=line_search(slope);
        }
        if (!accepted) { out.status=LBFGSStatus::line_search_failed;return out; }

        if (options.memory) {
            V s(n),y(n);
            for (std::size_t i=0;i<n;++i) {
                s[i]=trial[i]-out.x[i];y[i]=next.gradient[i]-current.gradient[i];
            }
            const R sy=dot(s,y),ns=norm(s),ny=norm(y);
            const R cutoff=(32*std::numeric_limits<R>::epsilon()*ns)*ny;
            if (std::isfinite(sy)&&sy>cutoff&&ny>0) {
                const R scale=(sy/ny)/ny,rho=1/sy;
                if (scale>0&&std::isfinite(scale)&&std::isfinite(rho)) {
                    if (history.size()==options.memory) history.pop_front();
                    history.push_back({std::move(s),std::move(y),rho,scale});
                }
            }
        }
        out.x.swap(trial);
        current=std::move(next);
        out.value=current.value;
        out.gradient_norm=next_norm;
        ++out.iterations;
    }
}

} // namespace eez::daily
