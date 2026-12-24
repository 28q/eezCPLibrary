#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCourierRequests.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCourierRequests.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// Serve requests in their given order. Either of two couriers may travel to each request.
inline std::int64_t two_courier_requests(std::int32_t a, std::int32_t b,
                                         std::span<const std::int32_t> q) {
    using I = std::int64_t;
    transport_detail::size(q.size());
    std::vector<I> coord(q.begin(), q.end());
    coord.push_back(a);
    coord.push_back(b);
    std::sort(coord.begin(), coord.end());
    coord.erase(std::unique(coord.begin(), coord.end()), coord.end());
    const auto n = coord.size();
    const I inf = std::numeric_limits<I>::max();
    std::vector<I> minus(n + 1, inf), plus(n + 1, inf);
    auto rank = [&](I x) {
        return std::size_t(std::lower_bound(coord.begin(), coord.end(), x) - coord.begin());
    };
    auto put = [&](auto &bit, std::size_t i, I val) {
        for (; i <= n; i += i & -i)
            bit[i] = std::min(bit[i], val);
    };
    auto get = [&](const auto &bit, std::size_t i) {
        I v = inf;
        for (; i; i -= i & -i)
            v = std::min(v, bit[i]);
        return v;
    };
    auto update = [&](I x, I val) {
        auto j = rank(x);
        put(minus, j + 1, val - x);
        put(plus, n - j, val + x);
    };
    update(b, 0);
    I offset = 0, best = 0, active = a;
    for (I x : q) {
        auto j = rank(x);
        I l = get(minus, j + 1), r = get(plus, n - j);
        const I old = std::min(l == inf ? inf : l + x, r == inf ? inf : r - x);
        const I direct = std::max(x - active, active - x), alt = old - direct;
        update(active, alt);
        best = std::min(best, alt);
        offset += direct;
        active = x;
    }
    return offset + best;
}
} // namespace eez::daily
