#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedMergeView.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedMergeView.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Nonowning stable merge of two ranges already sorted by the same order.
template<class T,class Less=std::less<T>>
class SortedMergeView {
    std::span<const T> a_,b_;
    [[no_unique_address]] Less less_;
    bool second_first(std::size_t i,std::size_t j) const {
        return j<b_.size() && (i==a_.size() || less_(b_[j],a_[i]));
    }
public:
    struct Location {
        bool second;
        std::size_t index;
        bool operator==(const Location&) const=default;
    };
    SortedMergeView(std::span<const T> a,std::span<const T> b,Less less=Less{})
        :a_(a),b_(b),less_(std::move(less)) {
        if (b_.size()>std::numeric_limits<std::size_t>::max()-a_.size())
            throw std::length_error("merge length");
    }
    std::size_t size() const { return a_.size()+b_.size(); }
    // Numbers of a- and b-elements in the first k merged positions.
    std::pair<std::size_t,std::size_t> split(std::size_t k) const {
        if (k>size()) throw std::out_of_range("merge split");
        std::size_t lo=k>b_.size()?k-b_.size():0,hi=std::min(k,a_.size());
        while (lo<hi) {
            const auto i=lo+(hi-lo)/2,j=k-i;
            if (j && i<a_.size() && !less_(b_[j-1],a_[i])) lo=i+1;
            else hi=i;
        }
        return {lo,k-lo};
    }
    Location location(std::size_t k) const {
        if (k>=size()) throw std::out_of_range("merge position");
        const auto [i,j]=split(k);
        return second_first(i,j)?Location{true,j}:Location{false,i};
    }
    const T& at(std::size_t k) const {
        const auto z=location(k);
        return z.second?b_[z.index]:a_[z.index];
    }
    std::size_t count_before(const T& value) const {
        const auto a=std::lower_bound(a_.begin(),a_.end(),value,less_)-a_.begin();
        const auto b=std::lower_bound(b_.begin(),b_.end(),value,less_)-b_.begin();
        return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);
    }
    std::size_t count_through(const T& value) const {
        const auto a=std::upper_bound(a_.begin(),a_.end(),value,less_)-a_.begin();
        const auto b=std::upper_bound(b_.begin(),b_.end(),value,less_)-b_.begin();
        return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);
    }
    template<class Emit>
    void visit(std::size_t l,std::size_t r,Emit emit) const {
        if (l>r || r>size()) throw std::out_of_range("merge range");
        auto [i,j]=split(l);
        for (;l<r;++l) {
            if (second_first(i,j)) { emit(Location{true,j},b_[j]); ++j; }
            else { emit(Location{false,i},a_[i]); ++i; }
        }
    }
};

} // namespace eez::daily
