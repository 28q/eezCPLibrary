#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalCoverage.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::integral Int>
requires (!std::is_same_v<Int, bool> && std::is_same_v<Int, std::remove_cv_t<Int>> && sizeof(Int) <= sizeof(std::uint64_t))
class IntervalCoverage {
    using Count = std::uint64_t;
    struct Node { Count cover = 0, peak = 0, length = 0; };
    std::vector<Int> xs_;
    std::vector<Node> tree_;
    std::map<std::pair<std::size_t,std::size_t>,Count> intervals_;
    Count size_ = 0;

    std::size_t segments() const { return xs_.empty() ? 0 : xs_.size()-1; }
    std::size_t id(Int x) const {
        auto it = std::lower_bound(xs_.begin(),xs_.end(),x);
        if (it == xs_.end() || *it != x) throw std::out_of_range("unregistered interval endpoint");
        return it-xs_.begin();
    }

    void update(std::size_t i,std::size_t l,std::size_t r,std::size_t ql,std::size_t qr,bool add) {
        auto& here = tree_[i];
        if (ql <= l && r <= qr) {
            if (add) ++here.cover; else --here.cover;
        } else {
            auto m = l+(r-l)/2;
            if (ql < m) update(2*i,l,m,ql,qr,add);
            if (m < qr) update(2*i+1,m,r,ql,qr,add);
        }
        here.peak = here.cover;
        if (r-l > 1) here.peak += std::max(tree_[2*i].peak,tree_[2*i+1].peak);
        here.length = here.cover ? Count(xs_[r])-Count(xs_[l]) : 0;
        if (!here.cover && r-l > 1) here.length = tree_[2*i].length+tree_[2*i+1].length;
    }

public:
    explicit IntervalCoverage(std::vector<Int> endpoints) : xs_(std::move(endpoints)) {
        std::sort(xs_.begin(),xs_.end());
        xs_.erase(std::unique(xs_.begin(),xs_.end()),xs_.end());
        if (segments() > tree_.max_size()/4) throw std::length_error("too many intervals");
        tree_.resize(segments() ? 4*segments() : 2);
    }

    Count size() const { return size_; }
    Count union_length() const { return tree_[1].length; }
    Count max_overlap() const { return tree_[1].peak; }

    void insert(Int l,Int r) {
        if (r < l) throw std::invalid_argument("reversed interval");
        if (l == r) return;
        if (size_ == std::numeric_limits<Count>::max()) throw std::overflow_error("too many intervals");
        auto a=id(l), b=id(r);
        ++intervals_[{a,b}]; ++size_;
        update(1,0,segments(),a,b,true);
    }

    bool erase_one(Int l,Int r) {
        if (r < l) throw std::invalid_argument("reversed interval");
        if (l == r) return false;
        auto a=id(l), b=id(r);
        auto it=intervals_.find({a,b});
        if (it==intervals_.end()) return false;
        if (--it->second==0) intervals_.erase(it);
        --size_;
        update(1,0,segments(),a,b,false);
        return true;
    }

    Count coverage(Int x) const {
        if (xs_.empty() || x<xs_.front() || x>=xs_.back()) return 0;
        const auto p=std::size_t(std::upper_bound(xs_.begin(),xs_.end(),x)-xs_.begin()-1);
        std::size_t i=1,l=0,r=segments();
        Count count=0;
        for (;;) {
            count+=tree_[i].cover;
            if (r-l==1) return count;
            const auto m=l+(r-l)/2;
            if (p<m) { i*=2; r=m; }
            else { i=2*i+1; l=m; }
        }
    }
};

} // namespace eez::daily
