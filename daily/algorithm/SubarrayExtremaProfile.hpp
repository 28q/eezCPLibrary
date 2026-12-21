#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayExtremaProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayExtremaProfile.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace eez::daily {

// Assign each nonempty window to its earliest minimum under Less.
template<class T, class Less = std::less<>>
class SubarrayExtremaProfile {
public:
    struct Span { std::size_t left, right; };
    struct Window { std::size_t left, right, extremum; };

private:
    struct ValueOnly {
        template<class U>
        const U& operator()(std::size_t, const U& x) const { return x; }
    };
    std::vector<T> a_;
    [[no_unique_address]] Less less_;
    std::vector<Span> spans_;

public:
    explicit SubarrayExtremaProfile(std::vector<T> a, Less less = {})
        : a_(std::move(a)), less_(std::move(less)), spans_(a_.size()) {
        std::vector<std::size_t> stack;
        stack.reserve(size());
        for (std::size_t i = 0; i < size(); ++i) {
            while (!stack.empty() && less_(a_[i],a_[stack.back()])) {
                spans_[stack.back()].right = i;
                stack.pop_back();
            }
            spans_[i] = {stack.empty() ? 0 : stack.back()+1, size()};
            stack.push_back(i);
        }
    }

    std::size_t size() const { return a_.size(); }
    decltype(auto) get(std::size_t i) const { return a_.at(i); }
    Span span(std::size_t i) const { return spans_.at(i); }
    std::size_t owned_count(std::size_t i, std::size_t k) const {
        const auto [l,r] = span(i);
        if (k == 0 || k > r-l) return 0;
        const auto a = i-l+1, b = r-i;
        return k - (k > a ? k-a : 0) - (k > b ? k-b : 0);
    }

    // Index k-1 answers for windows of length k.
    std::vector<Window> best_by_length() const {
        const auto n = size();
        std::vector<std::size_t> top(n,n);
        auto choose = [&](std::size_t& best, std::size_t i) {
            if (i < n && (best == n || less_(a_[best],a_[i]) ||
                (i < best && !less_(a_[i],a_[best])))) best = i;
        };
        for (std::size_t i = 0; i < n; ++i) {
            const auto [l,r] = spans_[i];
            choose(top[r-l-1],i);
        }
        std::vector<Window> ans(n);
        auto best = n;
        for (std::size_t k = n; k != 0; --k) {
            choose(best,top[k-1]);
            // The earliest global minimum has span n, so best now exists.
            const auto l = std::max(spans_[best].left, best+1 > k ? best+1-k : 0);
            ans[k-1] = {l,l+k,best};
        }
        return ans;
    }

    // Project(i,a[i]) is added for each window whose owner is i.
    // Sum is an additive abelian group; intermediates must be representable.
    template<class Sum, class Project = ValueOnly>
    std::vector<Sum> sum_by_length(Project project = {}, Sum zero = {}) const {
        const auto n = size();
        std::vector<Sum> diff(n,zero);
        for (std::size_t i = 0; i < n; ++i) {
            const auto [l,r] = spans_[i];
            const auto a = i-l+1, b = r-i;
            const Sum w = static_cast<Sum>(std::invoke(project,i,a_[i]));
            diff[0] += w;
            if (a < n) diff[a] -= w;
            if (b < n) diff[b] -= w;
            if (r-l < n-1) diff[r-l+1] += w;
        }
        Sum slope = zero, sum = zero;
        // Keep the arithmetic on actual Sum objects, also for proxy containers.
        for (std::size_t k = 0; k < n; ++k) {
            slope += static_cast<Sum>(diff[k]);
            sum += slope;
            diff[k] = sum;
        }
        return diff;
    }
};

}  // namespace eez::daily
