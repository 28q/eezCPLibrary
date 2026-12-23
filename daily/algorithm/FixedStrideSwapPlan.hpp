#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedStrideSwapPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedStrideSwapPlan.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include "../string/AdjacentSwapStringDistance.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::daily {

// A move exchanges i and i+stride. Nonzero blocked[i] closes that edge.
// A run (from,to) bubbles the element at from left to to inside one chain.
class FixedStrideSwapPlan {
public:
    struct Run { std::size_t from, to; };
    std::uint64_t count() const { return count_; }
    std::size_t stride() const { return stride_; }
    const std::vector<Run>& runs() const { return runs_; }
    template<class Emit> void for_each_swap(Emit emit) const {
        for (const auto [from,to] : runs_)
            for (std::size_t i=from; i>to; i-=stride_) emit(i-stride_,i);
    }
    template<class Seq> requires std::integral<typename Seq::value_type>
    static std::optional<FixedStrideSwapPlan> build(const Seq& p, const Seq& q, std::size_t k,
                                                    std::span<const unsigned char> blocked = {}) {
        if (p.size() != q.size()) return std::nullopt;
        const std::size_t n = p.size(), possible = k && k<n ? n-k : 0;
        if (!blocked.empty() && blocked.size()!=possible)
            throw std::invalid_argument("stride-swap mask length");
        FixedStrideSwapPlan ans; ans.stride_ = k;
        if (!possible) {
            for (std::size_t i=0; i<n; ++i) if (p[i]!=q[i]) return std::nullopt;
            return ans;
        }
        using T = typename Seq::value_type;
        using Value = std::conditional_t<std::same_as<T,bool>,unsigned char,T>;
        std::vector<Value> a,b;
        for (std::size_t r=0; r<k; ++r) {
            for (std::size_t start=r;;) {
                std::size_t end=start;
                bool same = p[end]==q[end];
                while (k<n-end && (blocked.empty() || !blocked[end])) {
                    end+=k; same = same && p[end]==q[end];
                }
                if (!same) {
                    const std::size_t len = (end-start)/k+1;
                    if (len==1) return std::nullopt;
                    if (len==2) {
                        if (p[start]!=q[end] || p[end]!=q[start]) return std::nullopt;
                        ans.record(end,start,1);
                    } else {
                        a.clear(); b.clear();
                        for (std::size_t j=0; j<len; ++j) {
                            a.push_back(p[start+j*k]); b.push_back(q[start+j*k]);
                        }
                        auto m = adjacent_swap_distance(std::span(a),std::span(b));
                        if (!m) return std::nullopt;
                        FenwickTree<std::size_t> taken(len);
                        for (std::size_t j=0; j<len; ++j) {
                            const auto i=m->source_indices[j];
                            const auto rank=i-taken.prefix_sum(i);
                            if (rank) ans.record(start+(j+rank)*k,start+j*k,rank);
                            taken.add(i,1);
                        }
                    }
                }
                if (k>=n-end) break;
                start=end+k;
            }
        }
        return ans;
    }
private:
    FixedStrideSwapPlan() = default;
    std::vector<Run> runs_;
    std::size_t stride_ = 0;
    std::uint64_t count_ = 0;
    void record(std::size_t from,std::size_t to,std::size_t distance) {
        if (distance>std::numeric_limits<std::uint64_t>::max()-count_)
            throw std::overflow_error("stride-swap distance too large");
        runs_.push_back({from,to}); count_ += distance;
    }
};

} // namespace eez::daily
