#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/FunctionalGraphIndependentSet.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/FunctionalGraphIndependentSet.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct FunctionalIndependentSetResult {
    std::uint64_t weight;
    std::vector<bool> selected;
};

// Each arc (i,to[i]) forbids selecting both endpoints; self-loops forbid i.
inline FunctionalIndependentSetResult functional_graph_independent_set(
    std::span<const std::size_t> to, std::span<const std::int64_t> weights) {
    using U = std::uint64_t;
    const auto n=to.size();
    if (n!=weights.size()) throw std::invalid_argument("functional graph weight size");
    std::vector<std::size_t> indegree(n);
    std::vector<U> out(n),in(n);
    U positive_total=0;
    for (std::size_t i=0;i<n;++i) {
        if (to[i]>=n) throw std::out_of_range("functional graph successor");
        ++indegree[to[i]];
        in[i]=weights[i]>0?U(weights[i]):0;
        if (in[i]>std::numeric_limits<U>::max()-positive_total)
            throw std::overflow_error("sum of positive independent-set weights");
        positive_total+=in[i];
    }
    std::vector<std::size_t> peeled;
    for (std::size_t i=0;i<n;++i) if (!indegree[i]) peeled.push_back(i);
    for (std::size_t i=0;i<peeled.size();++i) {
        const auto v=peeled[i],p=to[v];
        out[p]+=std::max(out[v],in[v]);
        in[p]+=out[v];
        if (!--indegree[p]) peeled.push_back(p);
    }

    std::vector<bool> selected(n);
    U total=0;
    for (std::size_t r=0;r<n;++r) if (indegree[r]) {
        if (to[r]==r) { total+=out[r];indegree[r]=0;continue; }
        std::vector<std::size_t> cycle;
        auto v=r;
        do {
            cycle.push_back(v);
            indegree[v]=0;
            v=to[v];
        } while (v!=r);
        const auto size=cycle.size();

        U best=0;
        std::vector<bool> choice(size);
        for (bool first:{false,true}) {
            std::vector<std::array<bool,2>> parent(size);
            std::optional<U> no, yes;
            if (first) yes=in[r];
            else no=out[r];
            for (std::size_t i=1;i<size;++i) {
                v=cycle[i];
                const bool take_prev=yes && (!no || *yes>*no);
                parent[i][0]=take_prev;
                auto next_yes=no?std::optional<U>{*no+in[v]}:std::nullopt;
                no=*(take_prev?yes:no)+out[v];
                yes=next_yes;
            }
            bool state=!first && yes && *yes>*no;
            const auto value=*(state?yes:no);
            if (first && value<=best) continue;
            best=value;
            for (auto i=size;i--;) {
                choice[i]=state;
                state=parent[i][state];
            }
        }
        for (std::size_t i=0;i<size;++i) selected[cycle[i]]=choice[i];
        total+=best;
    }
    for (auto i=peeled.size();i--;) {
        const auto v=peeled[i];
        selected[v]=!selected[to[v]] && in[v]>out[v] && weights[v]>0;
    }
    // Negative roots are never needed: dropping one can only increase the objective.
    for (std::size_t i=0;i<n;++i) if (weights[i]<0) selected[i]=false;
    return {total,std::move(selected)};
}

} // namespace eez::daily
