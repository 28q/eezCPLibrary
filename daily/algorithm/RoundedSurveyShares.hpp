#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSurveyShares.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSurveyShares.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RoundedSurveyPlan {
    unsigned published_sum;
    std::vector<std::uint32_t> counts;
};
inline RoundedSurveyPlan rounded_survey_shares(std::uint32_t n, std::vector<std::uint32_t> c) {
    using U = std::uint64_t;
    if (!n || n > 1000000000)
        throw std::invalid_argument("survey total");
    U left = n;
    for (auto x : c) {
        if (x > left)
            throw std::invalid_argument("more existing votes than total");
        left -= x;
    }
    U r = 100 % n;
    auto ceildiv = [](U a, U b) { return a / b + (a % b != 0); };
    if (r) {
        auto first = ceildiv(n, 2 * r);
        std::vector<std::pair<U, std::size_t>> options;
        for (std::size_t i = 0; i < c.size(); ++i) {
            U v = (2 * r * c[i] + n) / (2 * U(n));
            U step = ceildiv((2 * v + 1) * n, 2 * r) - c[i];
            if (step < first)
                options.emplace_back(step, i);
        }
        std::sort(options.begin(), options.end());
        for (auto [take, i] : options) {
            if (take > left)
                break;
            c[i] += static_cast<std::uint32_t>(take);
            left -= take;
        }
        while (left >= first) {
            c.push_back(static_cast<std::uint32_t>(first));
            left -= first;
        }
    }
    if (left) {
        if (c.empty())
            c.push_back(0);
        c[0] += static_cast<std::uint32_t>(left);
    }
    unsigned sum = 0;
    for (auto x : c)
        sum += static_cast<unsigned>((200 * U(x) + n) / (2 * U(n)));
    return {sum, std::move(c)};
}
} // namespace eez::daily
