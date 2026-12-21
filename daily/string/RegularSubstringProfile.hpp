#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RegularSubstringProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RegularSubstringProfile {
    std::uint64_t total = 0;
    std::vector<std::uint64_t> ending_at, by_final_state;
    std::optional<std::pair<std::size_t,std::size_t>> shortest, longest;
};

template<class Seq, class Step, class Accept>
RegularSubstringProfile
regular_substring_profile(const Seq& text, std::size_t states, std::size_t initial,
                          Step step, Accept accept, std::uint64_t mod) {
    using Id = std::size_t;
    using U = std::uint64_t;
    if (initial >= states || mod == 0) throw std::invalid_argument("invalid regular substring profile DFA or modulus");
    constexpr Id absent = std::numeric_limits<Id>::max();
    struct Group { U count = 0; Id first = absent, last = 0; };
    std::vector<Group> current(states), next(states);
    std::vector<bool> accepting(states);
    for (Id q=0;q<states;++q) accepting[q]=accept(q);
    RegularSubstringProfile out;
    const Id n = text.size();
    out.ending_at.resize(n);
    out.by_final_state.resize(states);
    const auto add=[&](U a,U b) { return a>=mod-b ? a-(mod-b) : a+b; };
    const auto update=[](auto& result, Id l, Id r, bool longest) {
        if (result) {
            const Id old=result->second-result->first, len=r-l;
            if (len==old ? l>=result->first : (longest ? len<old : len>old)) return;
        }
        result.emplace(l,r);
    };

    for (Id i=0;i<n;++i) {
        auto& start=current[initial];
        start.count=add(start.count,U(1)%mod);
        if (start.first==absent) start.first=i;
        start.last=i;
        std::fill(next.begin(),next.end(),Group{});
        for (Id q=0;q<states;++q) {
            const auto& from=current[q];
            if (from.first==absent) continue;
            const std::optional<Id> v=step(q,text[i]);
            if (!v) continue;
            if (*v>=states) throw std::out_of_range("regular substring DFA transition");
            auto& to=next[*v];
            to.count=add(to.count,from.count);
            to.first=std::min(to.first,from.first);
            to.last=std::max(to.last,from.last);
        }
        for (Id q=0;q<states;++q) {
            const auto& v=next[q];
            if (v.first==absent) continue;
            out.by_final_state[q]=add(out.by_final_state[q],v.count);
            if (accepting[q]) {
                out.ending_at[i]=add(out.ending_at[i],v.count);
                update(out.longest,v.first,i+1,true);
                update(out.shortest,v.last,i+1,false);
            }
        }
        out.total=add(out.total,out.ending_at[i]);
        current.swap(next);
    }
    return out;
}

} // namespace eez::daily
