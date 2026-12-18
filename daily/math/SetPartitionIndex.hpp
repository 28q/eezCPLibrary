#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Lexicographic order of restricted-growth strings: block IDs are assigned by first appearance.
class SetPartitionIndex {
    using U=std::uint64_t;
    static constexpr auto max_u=std::numeric_limits<U>::max();
    struct Count {
        U value=0;
        bool overflow=false;
    };
    std::size_t n_,width_;
    std::optional<std::size_t> blocks_;
    std::vector<Count> dp_;

    static Count add(Count a,Count b) {
        if (a.overflow||b.overflow||a.value>max_u-b.value) return {0,true};
        return {a.value+b.value,false};
    }
    static Count repeat(Count a,std::size_t times) {
        if (!times) return {};
        if (a.overflow||a.value>max_u/times) return {0,true};
        return {a.value*times,false};
    }
    Count& at(std::size_t left,std::size_t b) { return dp_[left*width_+b]; }
    Count at(std::size_t left,std::size_t b) const { return dp_[left*width_+b]; }

public:
    explicit SetPartitionIndex(std::size_t n,std::optional<std::size_t> blocks=std::nullopt)
        :n_(n),width_(0),blocks_(blocks) {
        if (blocks_&&*blocks_>n_) throw std::invalid_argument("more blocks than elements");
        if (n_==std::numeric_limits<std::size_t>::max()) throw std::length_error("set-partition table");
        width_=blocks_.value_or(n_)+1;
        if (n_+1>dp_.max_size()/width_) throw std::length_error("set-partition table");
        dp_.resize((n_+1)*width_);
        for (std::size_t b=0;b<width_;++b) at(0,b)={(!blocks_||b==*blocks_)?U{1}:U{0},false};
        for (std::size_t r=1;r<=n_;++r)
            for (std::size_t b=0;b<width_;++b) {
                at(r,b)=repeat(at(r-1,b),b);
                if (b+1<width_) at(r,b)=add(at(r,b),at(r-1,b+1));
            }
    }

    // nullopt means there are more than UINT64_MAX partitions.
    std::optional<U> count() const {
        const Count total=at(n_,0);
        return total.overflow?std::nullopt:std::optional<U>{total.value};
    }

    // nullopt means a valid word's rank exceeds UINT64_MAX; an invalid word is rejected.
    std::optional<U> rank(std::span<const std::size_t> word) const {
        if (word.size()!=n_) throw std::invalid_argument("set-partition word length");
        std::size_t b=0;
        Count index{};
        for (std::size_t i=0;i<n_;++i) {
            const auto c=word[i];
            if (c>b||(c==b&&b+1==width_)) throw std::invalid_argument("invalid restricted-growth word");
            index=add(index,repeat(at(n_-i-1,b),c));
            if (c==b) ++b;
        }
        if (blocks_&&b!=*blocks_) throw std::invalid_argument("wrong number of set-partition blocks");
        return index.overflow?std::nullopt:std::optional<U>{index.value};
    }

    std::optional<std::vector<std::size_t>> select(U index) const {
        const auto total=at(n_,0);
        if (!total.overflow&&index>=total.value) return std::nullopt;
        std::vector<std::size_t> word;
        word.reserve(n_);
        std::size_t b=0;
        for (std::size_t r=n_;r>0;--r) {
            const auto per=at(r-1,b);
            if (b&&per.overflow) {
                word.push_back(0);
            } else if (b&&per.value&&index/per.value<b) {
                word.push_back(static_cast<std::size_t>(index/per.value));
                index%=per.value;
            } else {
                // The preceding b equal groups fit in index in this branch.
                index-=per.value*b;
                word.push_back(b++);
            }
        }
        return word;
    }
};

} // namespace eez::daily
