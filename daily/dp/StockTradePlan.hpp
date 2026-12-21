#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/StockTradePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/StockTradePlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct StockTradePlanResult {
    std::int64_t profit;
    std::vector<std::pair<std::size_t,std::size_t>> trades;
};

// A completed trade pays fee. After selling on d the next buy is at least d+cooldown+1.
inline StockTradePlanResult stock_trade_plan(
    std::span<const std::int64_t> price,std::size_t k,std::int64_t fee,std::size_t cooldown=0) {
    using I=std::int64_t;
    if (fee<0) throw std::invalid_argument("negative trade fee");
    for (auto x:price) if (x<0) throw std::invalid_argument("negative trade price");
    const auto n=price.size();
    k=std::min(k,n/2);
    if (!k) return {0,{}};
    k=std::min(k,1+(cooldown>n-2?std::size_t{0}:(n-2)/(cooldown+2)));
    struct State {
        std::optional<I> profit;
        bool advanced=false;
    };
    std::vector<std::vector<State>> cash(k+1,std::vector<State>(n+1)),hold=cash;
    cash[0][0].profit=0;
    const auto previous=[&](std::size_t d) {return d-1>cooldown?d-1-cooldown:0;};
    for (std::size_t t=0;t<=k;++t) {
        for (std::size_t d=1;d<=n;++d) {
            const auto p=price[d-1];
            cash[t][d]={cash[t][d-1].profit,false};
            hold[t][d]={hold[t][d-1].profit,false};
            if (t && hold[t-1][d-1].profit) {
                const auto x=*hold[t-1][d-1].profit, y=p-fee;
                if (x>0 && y>std::numeric_limits<I>::max()-x)
                    throw std::overflow_error("optimal trading profit");
                // Negative cash states can be ignored: their entire closed prefix can be omitted.
                if (x>=-y) {
                    const auto value=x+y;
                    if (!cash[t][d].profit || value>*cash[t][d].profit) cash[t][d]={value,true};
                }
            }
            if (cash[t][previous(d)].profit) {
                const auto value=*cash[t][previous(d)].profit-p;
                if (!hold[t][d].profit || value>*hold[t][d].profit) hold[t][d]={value,true};
            }
        }
    }
    std::size_t best=0;
    for (std::size_t t=1;t<=k;++t)
        if (cash[t][n].profit && *cash[t][n].profit>*cash[best][n].profit) best=t;
    StockTradePlanResult out{*cash[best][n].profit,{}};
    for (auto t=best,d=n;t;) {
        while (!cash[t][d].advanced) --d;
        const auto sale=d;
        for (--t,--d;!hold[t][d].advanced;--d) {}
        out.trades.emplace_back(d-1,sale-1);
        d=previous(d);
    }
    std::reverse(out.trades.begin(),out.trades.end());
    return out;
}

} // namespace eez::daily
