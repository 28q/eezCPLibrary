#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedTripReimbursements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedTripReimbursements.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RoundedTripPlan {
    std::uint64_t transferred;
    std::vector<std::uint64_t> final_paid;
};
inline RoundedTripPlan rounded_trip_reimbursements(std::span<const std::uint64_t> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("traveler count");
    if (a.empty())
        return {0, {}};
    std::vector<std::size_t> p(a.size());
    U sum = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i] > 1000000000000ULL)
            throw std::out_of_range("expense");
        sum += a[i];
        p[i] = i;
    }
    std::sort(p.begin(), p.end(), [&](auto x, auto y) { return a[x] > a[y]; });
    auto lo = sum / a.size(), extra = sum % a.size();
    RoundedTripPlan z{0, std::vector<U>(a.size())};
    for (std::size_t j = 0; j < p.size(); ++j) {
        auto i = p[j];
        U t = lo + (j < extra);
        z.final_paid[i] = t;
        if (a[i] > t)
            z.transferred += a[i] - t;
    }
    return z;
}
} // namespace eez::daily
