#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/NelderMead.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/NelderMead.hpp.html
#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::floating_point Real>
struct NelderMeadResult {
    std::vector<Real> point;
    Real value;
    std::size_t iterations,evaluations;
    bool converged;
};

// Local derivative-free minimization. The user provides all n+1 simplex vertices.
template<std::floating_point Real,class Function>
NelderMeadResult<Real> nelder_mead(std::vector<std::vector<Real>> simplex,Function objective,
    Real x_tolerance,Real f_tolerance,std::size_t max_iterations) {
    struct Vertex { std::vector<Real> x; Real f; };
    if (simplex.size()<2||!(x_tolerance>=0)||!(f_tolerance>=0)||
        !std::isfinite(x_tolerance)||!std::isfinite(f_tolerance))
        throw std::invalid_argument("Nelder-Mead parameters");
    const auto n=simplex.size()-1;
    const Real inf=std::numeric_limits<Real>::infinity();
    auto finite=[](Real x) { return std::isfinite(x); };
    for (const auto& x:simplex)
        if (x.size()!=n||!std::all_of(x.begin(),x.end(),finite))
            throw std::invalid_argument("Nelder-Mead simplex dimensions or coordinates");
    std::size_t evaluations=0;
    auto evaluate=[&](const std::vector<Real>& x) -> Real {
        if (!std::all_of(x.begin(),x.end(),finite)) return inf;
        ++evaluations;
        const Real f=objective(std::span<const Real>(x));
        return finite(f)?f:inf;
    };
    std::vector<Vertex> vertices;
    vertices.reserve(n+1);
    for (auto& x:simplex) {
        const Real f=evaluate(x);
        if (!finite(f)) throw std::invalid_argument("Nelder-Mead initial objective is not finite");
        vertices.push_back({std::move(x),f});
    }
    auto trial=[&](const std::vector<Real>& a,const std::vector<Real>& b,Real weight) {
        std::vector<Real> x(n);
        for (std::size_t j=0;j<n;++j) x[j]=std::lerp(a[j],b[j],weight);
        const Real f=evaluate(x);
        return Vertex{std::move(x),f};
    };
    std::vector<Real> center(n);
    for (std::size_t iteration=0;;++iteration) {
        std::sort(vertices.begin(),vertices.end(),[](const auto& a,const auto& b){return a.f<b.f;});
        const auto& best=vertices.front();
        auto& worst=vertices.back();
        bool converged=worst.f-best.f<=f_tolerance;
        if (converged)
            for (std::size_t i=1;i<=n&&converged;++i)
                for (std::size_t j=0;j<n;++j)
                    if (std::abs(vertices[i].x[j]-best.x[j])>x_tolerance) { converged=false; break; }
        if (converged||iteration==max_iterations)
            return {best.x,best.f,iteration,evaluations,converged};
        center=best.x;
        for (std::size_t i=1;i<n;++i)
            for (std::size_t j=0;j<n;++j)
                center[j]=std::lerp(center[j],vertices[i].x[j],Real{1}/static_cast<Real>(i+1));
        auto reflected=trial(center,worst.x,Real{-1});
        if (reflected.f<best.f) {
            auto expanded=trial(center,worst.x,Real{-2});
            worst=expanded.f<reflected.f?std::move(expanded):std::move(reflected);
        } else if (reflected.f<vertices[n-1].f) {
            worst=std::move(reflected);
        } else {
            const bool outside=reflected.f<worst.f;
            auto contracted=trial(center,worst.x,outside?Real{-0.5}:Real{0.5});
            if ((outside&&contracted.f<=reflected.f)||(!outside&&contracted.f<worst.f))
                worst=std::move(contracted);
            else
                for (std::size_t i=1;i<=n;++i) vertices[i]=trial(best.x,vertices[i].x,Real{0.5});
        }
    }
}

} // namespace eez::daily
