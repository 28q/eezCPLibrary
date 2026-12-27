#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTwoResourceBundles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTwoResourceBundles.hpp.html
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class DistinctTwoResourceBundles {
    unsigned R_, B_;
    std::vector<unsigned> d;

  public:
    DistinctTwoResourceBundles(unsigned red, unsigned blue) : R_(red), B_(blue) {
        if (red > 500 || blue > 500)
            throw std::out_of_range("bundle caps <=500");
        auto width = blue + 1;
        d.assign((red + 1) * width, 0);
        for (unsigned x = 0; x * (x + 1) / 2 <= red; ++x) {
            std::vector<std::pair<unsigned, unsigned>> options;
            for (unsigned t = 1;; ++t) {
                unsigned r = x * t, b = t * (t - 1) / 2 + (x == 0 ? t : 0);
                if (r > red || b > blue)
                    break;
                options.emplace_back(r, b);
            }
            for (unsigned ri = red + 1; ri-- > 0;) {
                for (unsigned bi = blue + 1; bi-- > 0;) {
                    auto &cur = d[ri * width + bi];
                    for (unsigned j = 0; j < options.size(); ++j) {
                        auto [r, b] = options[j];
                        if (r > ri || b > bi)
                            break;
                        cur = std::max(cur, d[(ri - r) * width + bi - b] + j + 1);
                    }
                }
            }
        }
    }
    unsigned max_groups(unsigned r, unsigned b) const {
        if (r > R_ || b > B_)
            throw std::out_of_range("outside precomputed bundle caps");
        return d[r * (B_ + 1) + b];
    }
};
} // namespace eez::daily
