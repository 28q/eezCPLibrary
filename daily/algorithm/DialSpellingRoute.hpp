#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DialSpellingRoute.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/DialSpellingRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <string>
namespace eez::daily {
// Initially aligned at ring[0]. Unit reversible rotation; one press emits the aligned character.
inline std::optional<std::int64_t> dial_spelling_route(const std::string &ring,
                                                       const std::string &word) {
    using namespace transport_detail;
    using I = std::int64_t;
    int n = size(ring.size());
    size(word.size());
    if (word.empty())
        return I(0);
    if (!n)
        return std::nullopt;
    I inf = std::numeric_limits<I>::max() / 2;
    std::vector<I> d(n, inf);
    d[0] = 0;
    for (char c : word) {
        for (int pass = 0; pass < 2; ++pass) {
            for (int i = 0; i < n; ++i)
                d[i] = std::min(d[i], d[i ? i - 1 : n - 1] + 1);
            for (int i = n; i-- > 0;)
                d[i] = std::min(d[i], d[i + 1 == n ? 0 : i + 1] + 1);
        }
        bool any = false;
        for (int i = 0; i < n; ++i)
            if (ring[i] == c) {
                ++d[i];
                any = true;
            } else
                d[i] = inf;
        if (!any)
            return std::nullopt;
    }
    return *std::min_element(d.begin(), d.end());
}
} // namespace eez::daily
