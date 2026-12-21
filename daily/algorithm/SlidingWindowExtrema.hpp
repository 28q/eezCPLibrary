#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingWindowExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingWindowExtrema.hpp.html
#include <cstddef>
#include <deque>
#include <functional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

enum class WindowTie { first, last };

// One index for each full window. less<> selects minima, greater<> maxima.
template<class Seq, class Better = std::less<>>
std::vector<std::size_t> sliding_argbest(const Seq& a, std::size_t width,
                                          Better better = {}, WindowTie tie = WindowTie::first) {
    if (!width) throw std::invalid_argument("window width must be positive");
    std::vector<std::size_t> out;
    if (width > a.size()) return out;
    out.reserve(a.size()-width+1);
    std::deque<std::size_t> q;
    for (std::size_t i=0; i<a.size(); ++i) {
        if (i>=width && q.front()==i-width) q.pop_front();
        while (!q.empty() && (tie == WindowTie::first ? better(a[i],a[q.back()])
                                                       : !better(a[q.back()],a[i]))) q.pop_back();
        q.push_back(i);
        if (i>=width-1) out.push_back(q.front());
    }
    return out;
}

} // namespace eez::daily
