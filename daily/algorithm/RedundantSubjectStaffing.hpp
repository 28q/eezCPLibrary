#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantSubjectStaffing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantSubjectStaffing.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct StaffSkillOffer {
    std::uint32_t wage, skills;
    bool required;
};
inline std::optional<std::uint64_t> redundant_subject_staffing(std::span<const unsigned> demand,
                                                               std::span<const StaffSkillOffer> staff) {
    using U = std::uint64_t;
    if (demand.size() > 15 || staff.size() > 1000)
        throw std::length_error("staff dimensions");
    unsigned n = 1;
    std::vector<unsigned> stride;
    for (auto q : demand) {
        if (q > 3 || n > 200000 / (q + 1))
            throw std::length_error("coverage states");
        stride.push_back(n);
        n *= q + 1;
    }
    auto advance = [&](unsigned s, unsigned mask) {
        for (unsigned j = 0; j < demand.size(); ++j)
            if ((mask >> j & 1) && s / stride[j] % (demand[j] + 1) < demand[j])
                s += stride[j];
        return s;
    };
    unsigned base = 0;
    U wage = 0;
    for (auto t : staff) {
        if (t.skills >> demand.size())
            throw std::invalid_argument("unknown subject");
        if (t.required) {
            base = advance(base, t.skills);
            wage += t.wage;
        }
    }
    auto inf = std::numeric_limits<U>::max();
    std::vector<U> d(n, inf);
    d[base] = wage;
    for (auto t : staff)
        if (!t.required)
            for (unsigned s = n; s--;)
                if (d[s] != inf) {
                    auto to = advance(s, t.skills);
                    d[to] = std::min(d[to], d[s] + t.wage);
                }
    if (d.back() == inf)
        return std::nullopt;
    return d.back();
}
} // namespace eez::daily
