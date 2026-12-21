#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimulatedAnnealing.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/SimulatedAnnealing.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace eez::daily {

struct SimulatedAnnealingOptions {
    std::size_t restarts=1,iterations=10000;
    long double hot=1,cold=0.001L;
    std::uint64_t seed=0x3af9d830591f37a3ULL;
    bool maximize=true;
};

template<class State>
struct SimulatedAnnealingResult {
    State best;
    long double score;
    std::size_t attempted,accepted;
};

// propose(const State&, rng) returns optional<Move>. Apply only runs on acceptance.
template<class Make,class Score,class Propose,class CandidateScore,class Apply>
auto simulated_annealing(Make make,Score score,Propose propose,CandidateScore candidate_score,
                         Apply apply,SimulatedAnnealingOptions options={}) {
    using R=long double;
    using State=std::remove_cvref_t<std::invoke_result_t<Make&,std::size_t,std::mt19937_64&>>;
    using Result=SimulatedAnnealingResult<State>;
    if(!options.restarts || options.iterations>std::numeric_limits<std::size_t>::max()/options.restarts ||
       !std::isfinite(options.hot) || !std::isfinite(options.cold) ||
       !(options.hot>=options.cold && options.cold>=0) || (options.hot>0 && options.cold==0))
        throw std::invalid_argument("invalid annealing budget or temperatures");
    const bool greedy=options.hot==0;
    const R log_hot=greedy?0:std::log(options.hot),log_cold=greedy?0:std::log(options.cold);
    auto rng=std::mt19937_64(options.seed);
    std::optional<Result> result;
    std::size_t attempted=0,accepted=0;
    const auto better=[&](R a,R b){ return options.maximize?a>b:a<b; };
    for(std::size_t restart=0;restart<options.restarts;++restart) {
        auto state=make(restart,rng);
        R current=score(static_cast<const State&>(state));
        if(!std::isfinite(current)) throw std::invalid_argument("nonfinite annealing score");
        if(!result || better(current,result->score)) result=Result{state,current,0,0};
        for(std::size_t i=0;i<options.iterations;++i) {
            ++attempted;
            const auto move=propose(static_cast<const State&>(state),rng);
            if(!move) continue;
            const R next=candidate_score(static_cast<const State&>(state),*move,current);
            if(!std::isfinite(next)) throw std::domain_error("nonfinite annealing candidate score");
            bool accept=!better(current,next);
            if(!accept && !greedy) {
                const R f=options.iterations>1?R(i)/R(options.iterations-1):0;
                const R t=std::clamp(std::exp(std::lerp(log_hot,log_cold,f)),options.cold,options.hot);
                const R gain=options.maximize?next-current:current-next;
                const R u=R((rng()>>12)+1)/4503599627370497.0L;
                accept=std::log(u)*t<gain;
            }
            if(!accept) continue;
            apply(state,*move);current=next;++accepted;
            if(better(current,result->score)) result=Result{state,current,0,0};
        }
    }
    result->attempted=attempted;result->accepted=accepted;
    return std::move(*result);
}
}  // namespace eez::daily
