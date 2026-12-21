#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubtractionGameGrundy.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace eez::daily {

class SubtractionGameGrundy {
    using U=std::uint64_t;
    using I=std::size_t;
    std::vector<I> values_;
    std::optional<std::pair<I,I>> period_;

public:
    // Compute at most max_values entries. Zero-sized moves are invalid.
    explicit SubtractionGameGrundy(std::vector<U> moves,I max_values) {
        static_assert(std::numeric_limits<I>::digits<=64);
        if(!max_values || max_values>values_.max_size())
            throw std::invalid_argument("invalid subtraction game budget");
        std::sort(moves.begin(),moves.end());
        moves.erase(std::unique(moves.begin(),moves.end()),moves.end());
        if(moves.empty()) { values_.push_back(0);period_={{0,1}};return; }
        if(!moves[0]) throw std::invalid_argument("subtraction move must be positive");
        const auto width=moves.back()<=max_values?static_cast<I>(moves.back()):I{0};
        constexpr U base=0xc2b2ae3d27d4eb4fULL;
        U high=1;
        for(auto x=base,p=U(width);p;) {
            if(p&1) high*=x;
            p>>=1;
            if(p) x*=x;
        }
        U hash=0;
        std::vector<I> mark(moves.size()+1,0);
        std::unordered_multimap<U,I> seen;
        for(I i=0;i<max_values;++i) {
            for(auto m:moves) {
                if(m>i) break;
                mark[values_[i-static_cast<I>(m)]]=i+1;
            }
            I x=0;
            while(mark[x]==i+1) ++x;
            values_.push_back(x);
            if(!width) continue;
            hash=hash*base+U(x)+1;
            if(i>=width) hash-=(U(values_[i-width])+1)*high;
            if(i+1<width) continue;
            const I start=i+1-width;
            const auto [l,r]=seen.equal_range(hash);
            for(auto it=l;it!=r;++it) {
                const auto before=it->second;
                if(std::equal(values_.begin()+start,values_.end(),values_.begin()+before)) {
                    period_={{before,start-before}};
                    return;
                }
            }
            seen.emplace(hash,start);
        }
    }

    I computed() const { return values_.size(); }

    // If present: first valid index, positive period length.
    std::optional<std::pair<I,I>> period() const { return period_; }

    I grundy(U heap) const {
        if(heap<values_.size()) return values_[static_cast<I>(heap)];
        if(!period_) throw std::out_of_range("subtraction game beyond computed prefix");
        const auto [start,length]=*period_;
        return values_[start+static_cast<I>((heap-start)%length)];
    }
};
}  // namespace eez::daily
