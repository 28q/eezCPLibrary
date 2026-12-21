#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSumRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSumRectangle.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct SumRectangle {
    std::int64_t sum;
    std::size_t top, left, bottom, right; // half-open
};

inline std::optional<SumRectangle> maximum_sum_rectangle(
    const std::vector<std::vector<std::int64_t>>& a) {
    if (a.empty()) return std::nullopt;
    const auto h=a.size(), w=a.front().size();
    for (const auto& row:a)
        if (row.size()!=w) throw std::invalid_argument("ragged sum rectangle grid");
    if (!w) return std::nullopt;
    const bool flipped=h>w;
    const auto short_axis=std::min(h,w), long_axis=std::max(h,w);
    using I = std::int64_t;
    const auto add=[](I x,I y) {
        if ((y>0 && x>std::numeric_limits<I>::max()-y) ||
            (y<0 && x<std::numeric_limits<I>::min()-y))
            throw std::overflow_error("rectangle sum");
        return x+y;
    };
    std::vector<I> line(long_axis);
    std::optional<SumRectangle> best;
    const auto tie=[](const SumRectangle& b) { return std::tie(b.top,b.left,b.bottom,b.right); };
    for (std::size_t l=0;l<short_axis;++l) {
        std::fill(line.begin(),line.end(),0);
        for (std::size_t r=l;r<short_axis;++r) {
            I sum=0;
            std::size_t from=0;
            for (std::size_t i=0;i<long_axis;++i) {
                line[i]=add(line[i],flipped?a[i][r]:a[r][i]);
                if (sum<0) { from=i;sum=0; }
                sum=add(sum,line[i]);
                const auto c=flipped?SumRectangle{sum,from,l,i+1,r+1}
                                    :SumRectangle{sum,l,from,r+1,i+1};
                if (!best || best->sum<sum || (best->sum==sum && tie(c)<tie(*best))) best=c;
            }
        }
    }
    return best;
}

} // namespace eez::daily
