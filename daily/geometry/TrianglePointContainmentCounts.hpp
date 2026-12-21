#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TrianglePointContainmentCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/TrianglePointContainmentCounts.hpp.html
#include "ArgumentSort.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct TrianglePointContainmentCounts {
    std::uint64_t interior, boundary, outside;
};

inline TrianglePointContainmentCounts
triangle_point_containment_counts(std::span<const IntPoint> points, IntPoint q) {
    using U = std::uint64_t;
    using I = std::size_t;
    if (points.size() > 4800000)
        throw std::length_error("triangle point containment count needs at most 4800000 points");
    const auto validate = [](IntPoint p) {
        constexpr auto b = 1000000000LL;
        if (p.x < -b || p.x > b || p.y < -b || p.y > b)
            throw std::invalid_argument("triangle point containment coordinate outside [-1e9,1e9]");
    };
    validate(q);
    std::vector<IntPoint> dirs;
    dirs.reserve(points.size());
    for (auto p : points) {
        validate(p);
        p.x -= q.x;
        p.y -= q.y;
        const auto g = std::gcd(p.x,p.y);
        if (g) dirs.push_back({p.x/g,p.y/g});
    }
    const auto choose3 = [](U n) -> U {
        if (n < 3) return 0;
        U a = n, b = n - 1, c = n - 2;
        if (a % 2 == 0) a /= 2; else b /= 2;
        if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;
        return a * b * c;
    };
    std::sort(dirs.begin(), dirs.end(), ArgumentLess{});
    struct Group { IntPoint direction; U count; };
    std::vector<Group> groups;
    for (const auto v : dirs) {
        if (groups.empty() || groups.back().direction != v) groups.push_back({v, 1});
        else ++groups.back().count;
    }
    const I m = groups.size();
    const auto opposite = [&](I i, I j) {
        const auto a = groups[i].direction, b = groups[j].direction;
        return a.x == -b.x && a.y == -b.y;
    };

    const auto semicircle_triples = [&](bool closed) {
        U sum = 0, answer = 0;
        I r = 0;
        for (I i = 0; i < m; ++i) {
            while (r < i + m) {
                const auto a = groups[i].direction, b = groups[r % m].direction;
                const bool forward = a.x * b.y > a.y * b.x;
                if (r != i && !forward && !(closed && opposite(i,r % m))) break;
                sum += groups[r++ % m].count;
            }
            const U start = groups[i].count;
            U ways = choose3(sum) - choose3(sum - start);
            const I last = (r - 1) % m;
            if (closed && i > last && opposite(i,last)) {
                // A triple using only these two antipodal rays has two valid starts.
                // Remove it from one window before adding, keeping the total in uint64_t.
                const U end = groups[last].count;
                ways -= choose3(start + end) - choose3(start) - choose3(end);
            }
            answer += ways;
            sum -= start;
        }
        return answer;
    };

    const U interior = choose3(dirs.size()) - semicircle_triples(true);
    const U outside = semicircle_triples(false);
    return {interior, choose3(points.size()) - interior - outside, outside};
}

} // namespace eez::daily
