#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularHoleSlide.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularHoleSlide.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Swap the unique -1 blank with a cyclic neighbor. Signed optimal number of clockwise moves.
inline std::optional<std::int64_t> circular_hole_slide(std::span<const int> p, std::span<const int> q) {
    using namespace transport_detail;
    check(p.size() == q.size() && !p.empty());
    int n = size(p.size()), m = n - 1;
    auto read = [&](auto a, int &h) {
        auto it = std::find(a.begin(), a.end(), -1);
        check(it != a.end() && std::find(it + 1, a.end(), -1) == a.end());
        h = int(it - a.begin());
        std::vector<int> x;
        for (int i = (h + 1 == n ? 0 : h + 1); i != h; i = i + 1 == n ? 0 : i + 1)
            x.push_back(a[i]);
        return x;
    };
    int h = 0, g = 0;
    auto a = read(p, h), b = read(q, g);
    if (!m)
        return 0;
    std::vector<int> pi(m);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j && b[j] != b[i])
            j = pi[j - 1];
        if (b[j] == b[i])
            ++j;
        pi[i] = j;
    }
    using I = std::int64_t;
    I delta = (I(g) - h + n) % n, back = (I(h) - g + n) % n;
    std::optional<I> best;
    auto offer = [&](I x) {
        if (!best || std::max(x, -x) < std::max(*best, -*best))
            best = x;
    };
    for (I i = 0, j = 0; i < 2 * I(m) - 1; ++i) {
        int x = a[i % m];
        while (j && b[j] != x)
            j = pi[j - 1];
        if (b[j] == x)
            ++j;
        if (j == m) {
            I shift = i - m + 1;
            offer(delta + I(n) * ((shift - delta % m + m) % m));
            offer(-(back + I(n) * ((2 * I(m) - shift - back % m) % m)));
            j = pi[j - 1];
        }
    }
    return best;
}
} // namespace eez::daily
