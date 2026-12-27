#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCompassSurvival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCompassSurvival.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CompassRegion {
    int top, bottom, left, right;
    bool contains(Cell p) const { return top <= p.r && p.r < bottom && left <= p.c && p.c < right; }
};
inline CompassRegion adversarial_compass_survival(int h, int w, const std::string &s, const std::string &t) {
    detail::positive(h, w);
    if (s.size() != t.size())
        throw std::invalid_argument("commands of unequal length");
    auto dir = [](char ch) {
        switch (ch) {
        case 'U':
            return Cell{-1, 0};
        case 'D':
            return Cell{1, 0};
        case 'L':
            return Cell{0, -1};
        case 'R':
            return Cell{0, 1};
        default:
            throw std::invalid_argument("invalid compass command");
        }
    };
    for (char ch : s)
        dir(ch);
    for (char ch : t)
        dir(ch);
    CompassRegion a{0, h, 0, w};
    for (auto k = s.size(); k--;) {
        auto d = dir(t[k]);
        if (d.r < 0 && a.bottom < h)
            ++a.bottom;
        if (d.r > 0 && a.top > 0)
            --a.top;
        if (d.c < 0 && a.right < w)
            ++a.right;
        if (d.c > 0 && a.left > 0)
            --a.left;
        d = dir(s[k]);
        if (d.r < 0)
            ++a.top;
        if (d.r > 0)
            --a.bottom;
        if (d.c < 0)
            ++a.left;
        if (d.c > 0)
            --a.right;
        if (a.top >= a.bottom || a.left >= a.right)
            return {0, 0, 0, 0};
    }
    return a;
}
} // namespace eez::daily::board
