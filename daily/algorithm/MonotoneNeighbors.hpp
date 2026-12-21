#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneNeighbors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::daily {

enum class NeighborSide { left, right };
enum class NeighborOrder { strict, or_equal };

// Missing neighbors use a.size(). better selects smaller or larger elements.
template<class Seq, class Better = std::less<>>
std::vector<std::size_t> nearest_better(const Seq& a, NeighborSide side,
    NeighborOrder order = NeighborOrder::strict, Better better = {}) {
    const auto n = a.size();
    std::vector<std::size_t> ans(n,n), st;
    for (std::size_t t=0; t<n; ++t) {
        auto i = side == NeighborSide::left ? t : n-1-t;
        while (!st.empty() && (order==NeighborOrder::strict ? !better(a[st.back()],a[i])
                                                             : better(a[i],a[st.back()]))) st.pop_back();
        if (!st.empty()) ans[i]=st.back();
        st.push_back(i);
    }
    return ans;
}

struct HistogramRectangle {
    std::size_t left=0, right=0;  // half-open [left,right)
    std::uint64_t height=0, area=0;
};
template<class Seq>
HistogramRectangle largest_histogram_rectangle(const Seq& h) {
    using T = std::remove_cvref_t<decltype(h[0])>;
    static_assert(std::is_integral_v<T> && sizeof(T)<=8);
    HistogramRectangle ans;
    std::vector<std::size_t> st;
    auto flush = [&](std::size_t r) {
        const auto height = static_cast<std::uint64_t>(h[st.back()]);
        st.pop_back();
        const auto l = st.empty() ? 0 : st.back()+1;
        const auto width = r-l;
        if (height > std::numeric_limits<std::uint64_t>::max()/width)
            throw std::overflow_error("histogram area exceeds uint64_t");
        if (height*width>ans.area) ans={l,r,height,height*width};
    };
    for (std::size_t i=0; i<h.size(); ++i) {
        if constexpr (std::is_signed_v<T>) if (h[i]<0) throw std::invalid_argument("negative height");
        while (!st.empty() && h[st.back()]>=h[i]) flush(i);
        st.push_back(i);
    }
    while (!st.empty()) flush(h.size());
    return ans;
}

} // namespace eez::daily
