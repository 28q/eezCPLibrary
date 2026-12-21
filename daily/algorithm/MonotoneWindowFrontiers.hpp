#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWindowFrontiers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWindowFrontiers.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct MonotoneWindowInterval {
    std::size_t l,r;
    bool operator==(const MonotoneWindowInterval&) const=default;
};
struct MonotoneWindowFrontiers {
    std::vector<std::size_t> right;
    std::uint64_t nonempty_count=0;
    std::optional<MonotoneWindowInterval> shortest,longest;
};

namespace monotone_windows_detail {
inline void check(std::size_t n) {
    if (n>std::numeric_limits<std::uint32_t>::max() || n==std::numeric_limits<std::size_t>::max())
        throw std::length_error("monotone window size");
}
inline void add(MonotoneWindowFrontiers& out,std::size_t l,std::size_t first,std::size_t last) {
    if (first>last) return;
    out.nonempty_count+=last-first+1;
    // Left endpoints are processed in ascending order, so equal-length
    // witnesses already in the result win ties.
    if (!out.shortest || first-l<out.shortest->r-out.shortest->l) out.shortest=MonotoneWindowInterval{l,first};
    if (!out.longest || last-l>out.longest->r-out.longest->l) out.longest=MonotoneWindowInterval{l,last};
}
} // namespace monotone_windows_detail

// Every subwindow of a valid window is valid; empty windows are valid.
// State starts empty. try_push_right(i) pushes iff the window stays valid;
// false must leave the state untouched. pop_left(i) removes an active item.
template<class State>
MonotoneWindowFrontiers monotone_max_right(std::size_t n,State& state) {
    monotone_windows_detail::check(n);
    MonotoneWindowFrontiers out;
    out.right.reserve(n);
    std::size_t r=0;
    for (std::size_t l=0;l<n;++l) {
        while (r<n && state.try_push_right(r)) ++r;
        out.right.push_back(r);
        monotone_windows_detail::add(out,l,l+1,r);
        if (l<r) state.pop_left(l);
        else ++r;
    }
    return out;
}

// Every superwindow of a valid window is valid. State starts empty and
// exposes push_right(i), pop_left(i), and accepts(l,r) on the current window.
// The frontier uses n+1 for a left endpoint with no valid right endpoint.
template<class State>
MonotoneWindowFrontiers monotone_min_right(std::size_t n,State& state) {
    monotone_windows_detail::check(n);
    MonotoneWindowFrontiers out;
    out.right.reserve(n);
    std::size_t r=0;
    for (std::size_t l=0;l<n;++l) {
        auto valid=state.accepts(l,r);
        while (r<n && !valid) {
            state.push_right(r++);
            valid=state.accepts(l,r);
        }
        out.right.push_back(valid?r:n+1);
        if (valid) monotone_windows_detail::add(out,l,r==l?l+1:r,n);
        if (l<r) state.pop_left(l);
        else ++r;
    }
    return out;
}

} // namespace eez::daily
