#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BlockedStaticFold.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class T,class Op>
class BlockedStaticFold {
    using S=std::size_t;
    std::vector<T> a_,pre_,suf_,blocks_;
    std::vector<std::vector<T>> table_;
    [[no_unique_address]] Op op_;
    S width_;

public:
    explicit BlockedStaticFold(std::vector<T> a,Op op,S block_size=32)
        : a_(std::move(a)),pre_(a_),suf_(a_),op_(std::move(op)),width_(block_size) {
        if (!width_) throw std::invalid_argument("zero fold block size");
        for (S l=0;l<a_.size();) {
            const S r=l+std::min(width_,a_.size()-l);
            for (S i=l+1;i<r;++i) pre_[i]=op_(pre_[i-1],a_[i]);
            for (S i=r-1;i>l;--i) suf_[i-1]=op_(a_[i-1],suf_[i]);
            blocks_.push_back(pre_[r-1]);
            l=r;
        }
        const S n=blocks_.size();
        for (S half=1;half<n;) {
            auto& row=table_.emplace_back(blocks_);
            for (S l=0;l<n;) {
                const S m=l+std::min(half,n-l), r=m+std::min(half,n-m);
                for (S i=m-1;i>l;--i) row[i-1]=op_(blocks_[i-1],row[i]);
                if (m<r) for (S i=m+1;i<r;++i) row[i]=op_(row[i-1],blocks_[i]);
                l=r;
            }
            if (half>=n-half) break;
            half*=2;
        }
    }

    S size() const { return a_.size(); }

    [[nodiscard]] std::optional<T> fold(S l,S r) const {
        if (l>r || r>size()) throw std::out_of_range("invalid static fold range");
        if (l==r) return std::nullopt;
        --r;
        const S x=l/width_, y=r/width_;
        if (x==y) {
            T acc=a_[l];
            for (S i=l+1;i<=r;++i) acc=op_(acc,a_[i]);
            return acc;
        }
        if (y-x==1) return op_(suf_[l],pre_[r]);
        const S i=x+1,j=y-1;
        if (i==j) return op_(op_(suf_[l],blocks_[i]),pre_[r]);
        const auto& row=table_[std::bit_width(i^j)-1];
        return op_(op_(suf_[l],op_(row[i],row[j])),pre_[r]);
    }
};
} // namespace eez::daily
