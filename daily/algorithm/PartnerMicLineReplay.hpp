#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerMicLineReplay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerMicLineReplay.hpp.html
#include <iterator>
#include <list>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::vector<unsigned>, std::vector<unsigned>>
partner_mic_line_replay(unsigned pairs, std::string_view commands) {
    if (!pairs || pairs > 1000000)
        throw std::invalid_argument("pairs");
    std::list<unsigned> q;
    std::vector<std::list<unsigned>::iterator> at;
    for (unsigned i = 0; i < 2 * pairs; ++i) {
        q.push_back(i);
        at.push_back(std::prev(q.end()));
    }
    auto cur = q.begin();
    std::vector<unsigned> said;
    for (auto c : commands) {
        if (c == 'P')
            said.push_back(*cur ^ 1u);
        else if (c == 'F') {
            if (cur == q.begin())
                throw std::out_of_range("front");
            --cur;
        } else if (c == 'B') {
            ++cur;
            if (cur == q.end())
                throw std::out_of_range("back");
        } else if (c == 'R' || c == 'C') {
            auto old = cur;
            if (++cur == q.end())
                cur = q.begin();
            auto to = c == 'R' ? q.end() : std::next(at[*old ^ 1u]);
            q.splice(to, q, old);
        } else
            throw std::invalid_argument("command");
    }
    return {said, {q.begin(), q.end()}};
}
} // namespace eez::daily
