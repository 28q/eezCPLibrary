#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitionIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitionIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class IntegerPartitionIndex {
public:
    struct Count {
        std::uint64_t value=0;
        bool at_least_two_to_64=false;
    };
private:
    using I=std::size_t;
    using U=std::uint64_t;
    I n_,m_,stride_;
    bool distinct_;
    std::vector<Count> table_;
    static Count plus(Count a,Count b) {
        constexpr auto max=std::numeric_limits<U>::max();
        if(a.at_least_two_to_64 || b.at_least_two_to_64 || a.value>max-b.value)
            return {0,true};
        return {a.value+b.value,false};
    }
    Count at(I s,I m) const { return table_[s*stride_+m]; }
    static bool above(Count c,U k) { return c.at_least_two_to_64 || c.value>k; }

public:
    // Partitions are nonincreasing lists, ordered lexicographically by those lists.
    explicit IntegerPartitionIndex(I n,I max_part=std::numeric_limits<I>::max(),bool distinct=false)
        : n_(n),m_(std::min(n,max_part)),stride_(0),distinct_(distinct) {
        if(n==std::numeric_limits<I>::max()) throw std::length_error("partition index too large");
        stride_=m_+1;
        if(n+1>table_.max_size()/stride_) throw std::length_error("partition index too large");
        table_.resize((n+1)*stride_);
        for(I m=0;m<=m_;++m) table_[m]={1,false};
        for(I s=1;s<=n_;++s) for(I m=1;m<=m_;++m) {
            auto c=at(s,m-1);
            if(m<=s) c=plus(c,at(s-m,distinct_?m-1:m));
            table_[s*stride_+m]=c;
        }
    }

    Count count() const { return at(n_,m_); }

    std::optional<std::vector<I>> kth(U k) const {
        if(!above(count(),k)) return std::nullopt;
        I remaining=n_,cap=m_;
        std::vector<I> out;
        while(remaining) {
            I l=1,r=std::min(cap,remaining);
            while(l<r) {
                const auto mid=l+(r-l)/2;
                if(above(at(remaining,mid),k)) r=mid;
                else l=mid+1;
            }
            k-=at(remaining,l-1).value;
            out.push_back(l);
            remaining-=l;
            cap=distinct_?l-1:l;
        }
        return out;
    }

    // nullopt means malformed/out-of-scope partition, or a rank at least 2^64.
    std::optional<U> rank(std::span<const I> parts) const {
        I remaining=n_,cap=m_;
        Count acc;
        for(const auto x:parts) {
            if(!x || x>cap || x>remaining) return std::nullopt;
            acc=plus(acc,at(remaining,x-1));
            if(acc.at_least_two_to_64) return std::nullopt;
            remaining-=x;
            cap=distinct_?x-1:x;
        }
        if(remaining) return std::nullopt;
        return acc.value;
    }
};
}  // namespace eez::daily
