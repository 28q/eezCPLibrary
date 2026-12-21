#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeExtremumIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html
// Owning O(1) static arg-extremum with stable ties.

#include <algorithm>
#include <bit>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

enum class ExtremumTie { earliest, latest };

template<class T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>
class RangeExtremumIndex {
    static_assert(!std::is_same_v<T, bool>, "use a byte type instead of vector<bool>");
    static constexpr int block = 64;
    std::vector<T> values_;
    [[no_unique_address]] Compare compare_;
    std::vector<std::uint64_t> masks_;
    std::vector<std::vector<int>> top_;

    // If equivalent, wins from the first/second range give the requested stable tie,
    // even when two sparse intervals overlap: the common part selects identically.
    int pick(int a, int b) const {
        if constexpr (Tie == ExtremumTie::earliest)
            return compare_(values_[b],values_[a]) ? b : a;
        else
            return compare_(values_[a],values_[b]) ? a : b;
    }
    int partial(int l, int r) const {
        const auto mask = masks_[r] & (~std::uint64_t(0) << (l % block));
        return r-r%block+std::countr_zero(mask);
    }

public:
    explicit RangeExtremumIndex(std::vector<T> values = {}, Compare compare = Compare{})
        : values_(std::move(values)), compare_(std::move(compare)) {
        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("range extremum index too large");
        const int n = size();
        masks_.resize(n);
        if (n == 0) return;
        std::vector<int> bottom;
        bottom.reserve((n-1)/block+1);
        for (int l = 0; l < n;) {
            const int end = l + std::min(block,n-l);
            std::uint64_t stack = 0;
            for (int i=l;i<end;++i) {
                while (stack) {
                    const int j = std::bit_width(stack)-1;
                    if (pick(l+j,i) == l+j) break;
                    stack ^= std::uint64_t(1) << j;
                }
                stack |= std::uint64_t(1) << (i-l);
                masks_[i] = stack;
            }
            bottom.push_back(partial(l,end-1));
            l=end;
        }
        const int blocks = int(bottom.size());
        top_.push_back(std::move(bottom));
        for (int h=1;h<=blocks/2;h*=2) {
            const auto& prev = top_.back();
            std::vector<int> row(blocks-2*h+1);
            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);
            top_.push_back(std::move(row));
        }
    }

    int size() const { return int(values_.size()); }
    std::span<const T> values() const { return values_; }

    [[nodiscard]] std::optional<int> arg_extremum(int l, int r) const {
        return search(l,r,[](int i){return i;},[&](int a,int b){return pick(a,b);});
    }

    [[nodiscard]] const T* extremum(int l, int r) const {
        return search(l,r,[&](int i){return &values_[i];},[&](const T* a,const T* b) {
            if constexpr (Tie == ExtremumTie::earliest)
                return compare_(*b,*a) ? b : a;
            else
                return compare_(*a,*b) ? a : b;
        }).value_or(nullptr);
    }

private:
    template<class Lift,class Choose>
    auto search(int l,int r,Lift lift,Choose choose) const -> std::optional<decltype(lift(0))> {
        if (l < 0 || l > r || r > size()) throw std::out_of_range("invalid extremum range");
        if (l == r) return std::nullopt;
        --r;
        const int a=l/block, b=r/block;
        if (a == b) return lift(partial(l,r));
        auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));
        if (a+1 < b) {
            const int k=std::bit_width(unsigned(b-a-1))-1;
            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));
            first=choose(first,mid);
        }
        return choose(first,last);
    }
};
} // namespace eez::daily
