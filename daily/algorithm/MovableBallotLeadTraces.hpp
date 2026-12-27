#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableBallotLeadTraces.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableBallotLeadTraces.hpp.html
#include <cstddef>
#include <stdexcept>
#include <string_view>

namespace eez::daily {
inline std::size_t movable_ballot_lead_traces(std::string_view fixed, char movable) {
    if (fixed.size() > 1000000000)
        throw std::length_error("ballot count");
    auto v = [](char c) {
        if (c == 'A')
            return 1;
        if (c == 'B')
            return -1;
        throw std::invalid_argument("A or B");
    };
    auto sign = [](int x) { return (x > 0) - (x < 0); };
    int add = v(movable), d = 0;
    std::size_t ans = 1;
    for (auto c : fixed) {
        auto q = v(c);
        ans += sign(d + add) != sign(d + q);
        d += q;
    }
    return ans;
}
} // namespace eez::daily
