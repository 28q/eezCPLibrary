#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MinimumCapitalSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MinimumCapitalSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct CapitalTransaction { std::uint64_t payment, cashback; };
struct MinimumCapitalResult {
    std::uint64_t capital;
    std::vector<std::size_t> order;
};

inline MinimumCapitalResult minimum_capital_schedule(
    std::span<const CapitalTransaction> transactions) {
    using U = std::uint64_t;
    U payments=0;
    for (auto t:transactions) {
        if (t.payment>std::numeric_limits<U>::max()-payments)
            throw std::overflow_error("transaction payment sum");
        payments+=t.payment;
    }
    MinimumCapitalResult result{0,std::vector<std::size_t>(transactions.size())};
    std::iota(result.order.begin(),result.order.end(),std::size_t{0});
    std::sort(result.order.begin(),result.order.end(),[&](auto i,auto j){
        const auto a=transactions[i],b=transactions[j];
        const bool gain=a.payment<=a.cashback, gain_b=b.payment<=b.cashback;
        if (gain!=gain_b) return gain;
        const U x=gain?a.payment:a.cashback, y=gain?b.payment:b.cashback;
        if (x==y) return i<j;
        return gain?x<y:x>y;
    });
    for (auto i=result.order.size();i--;) {
        const auto t=transactions[result.order[i]];
        result.capital=t.payment+(result.capital>t.cashback?result.capital-t.cashback:0);
    }
    return result;
}

} // namespace eez::daily
