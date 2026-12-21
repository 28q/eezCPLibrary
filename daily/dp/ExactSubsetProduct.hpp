#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/ExactSubsetProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/ExactSubsetProduct.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct ExactSubsetProduct {
    std::uint64_t count=0;
    std::optional<std::vector<std::size_t>> indices;
};

inline ExactSubsetProduct exact_subset_product(std::span<const std::uint64_t> values,
                                               std::uint64_t target) {
    using U=std::uint64_t;
    if (values.size()>=std::numeric_limits<U>::digits)
        throw std::length_error("subset product count can exceed uint64_t");
    if (!target) {
        std::size_t nonzero=0, first_zero=values.size();
        for (std::size_t i=0;i<values.size();++i) {
            if (values[i]) ++nonzero;
            else if (first_zero==values.size()) first_zero=i;
        }
        if (first_zero==values.size()) return {};
        return {(U{1}<<values.size())-(U{1}<<nonzero),std::vector<std::size_t>{first_zero}};
    }
    struct State { U count; U previous; std::size_t picked; };
    std::map<U,State> states;
    states.emplace(1,State{1,0,0});
    for (std::size_t i=0;i<values.size();++i) {
        const auto v=values[i];
        if (!v||target%v) continue;
        if (v==1) {
            for (auto& [product,state]:states) state.count*=2;
            continue;
        }
        // Every new product is larger, so descending traversal cannot use i twice.
        for (auto it=states.end();it!=states.begin();) {
            --it;
            const auto p=it->first;
            if (p>target/v) continue;
            const auto next=p*v;
            if (target%next) continue;
            states.try_emplace(next,State{0,p,i}).first->second.count+=it->second.count;
        }
    }
    const auto hit=states.find(target);
    if (hit==states.end()) return {};
    ExactSubsetProduct out{hit->second.count,std::vector<std::size_t>{}};
    for (auto p=target;p!=1;) {
        const auto& state=states.find(p)->second;
        out.indices->push_back(state.picked);
        p=state.previous;
    }
    // Reverse the witness so that indices are in input order.
    std::reverse(out.indices->begin(),out.indices->end());
    return out;
}

} // namespace eez::daily
