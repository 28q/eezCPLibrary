#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeOccurrenceIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeOccurrenceIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// One flat posting list per comparator-equivalence class.
template<class T,class Compare=std::less<T>>
class RangeOccurrenceIndex {
public:
    using Index=std::size_t;
private:
    struct Entry { T key; Index start; };
    [[no_unique_address]] Compare compare_;
    std::vector<Entry> classes_;
    std::vector<Index> positions_;
    bool same(const T& a,const T& b) const { return !compare_(a,b) && !compare_(b,a); }
    std::span<const Index> list(const T& key) const {
        auto it=std::lower_bound(classes_.begin(),classes_.end(),key,
                                 [&](const auto& e,const T& x){ return compare_(e.key,x); });
        if (it==classes_.end() || compare_(key,it->key)) return {};
        auto next=it+1;
        auto end=next==classes_.end()?positions_.size():next->start;
        return std::span<const Index>(positions_).subspan(it->start,end-it->start);
    }
public:
    explicit RangeOccurrenceIndex(std::span<const T> a,Compare cmp=Compare{}):compare_(std::move(cmp)) {
        if (!std::in_range<std::ptrdiff_t>(a.size())) throw std::length_error("occurrence array length");
        positions_.resize(a.size());
        std::iota(positions_.begin(),positions_.end(),Index{0});
        std::sort(positions_.begin(),positions_.end(),[&](Index i,Index j) {
            if (compare_(a[i],a[j])) return true;
            if (compare_(a[j],a[i])) return false;
            return i<j;
        });
        for (Index i=0;i<positions_.size();++i) {
            const auto& x=a[positions_[i]];
            if (classes_.empty() || !same(classes_.back().key,x)) classes_.push_back({x,i});
        }
    }
    Index size() const { return positions_.size(); }
    Index distinct() const { return classes_.size(); }
    // View references this object and remains valid until it is destroyed or moved.
    std::span<const Index> positions(Index l,Index r,const T& key) const & {
        if (l>r || r>size()) throw std::out_of_range("occurrence interval");
        auto p=list(key);
        if (p.empty()) return {};
        auto a=std::lower_bound(p.begin(),p.end(),l);
        auto b=std::lower_bound(a,p.end(),r);
        return {a,b};
    }
    std::span<const Index> positions(Index,Index,const T&) const &&=delete;
    Index count(Index l,Index r,const T& key) const { return positions(l,r,key).size(); }
    std::optional<Index> kth(Index l,Index r,const T& key,Index k) const {
        auto p=positions(l,r,key);
        return k<p.size()?std::optional<Index>(p[k]):std::nullopt;
    }
    std::optional<Index> next(Index l,const T& key) const { return kth(l,size(),key,0); }
    std::optional<Index> previous(Index r,const T& key) const {
        auto p=positions(0,r,key);
        return p.empty()?std::nullopt:std::optional<Index>(p.back());
    }
};

} // namespace eez::daily
