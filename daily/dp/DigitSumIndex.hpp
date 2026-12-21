#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitSumIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/DigitSumIndex.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace eez::daily {

class DigitSumIndex {
    using U=std::uint64_t;
    using I=std::size_t;
    const U upper_;
    const unsigned base_,sum_;
    std::vector<unsigned> digits_;
    std::vector<std::vector<U>> free_,tight_;

    static U sat_add(U x,U y) {
        constexpr auto max=std::numeric_limits<U>::max();
        return x>max-y?max:x+y;
    }

public:
    // Numbers in [0,upper] with the selected base-b digit sum, in numeric order.
    DigitSumIndex(U upper,unsigned base,unsigned digit_sum)
        : upper_(upper),base_(base),sum_(digit_sum) {
        if(base<2 || base>36) throw std::invalid_argument("digit sum base must be in [2,36]");
        for(auto x=upper;;x/=base) {
            digits_.push_back(static_cast<unsigned>(x%base));
            if(x<base) break;
        }
        std::reverse(digits_.begin(),digits_.end());
        const auto n=digits_.size();
        if(digit_sum>n*(base-1)) return;
        free_.assign(n+1,std::vector<U>(digit_sum+1));
        tight_=free_;
        free_[n][0]=tight_[n][0]=1;
        for(auto i=n;i-- >0;) for(unsigned s=0;s<=digit_sum;++s) {
            for(unsigned d=0;d<base && d<=s;++d) {
                free_[i][s]=sat_add(free_[i][s],free_[i+1][s-d]);
                if(d<=digits_[i]) {
                    const auto& row=d==digits_[i]?tight_[i+1]:free_[i+1];
                    tight_[i][s]=sat_add(tight_[i][s],row[s-d]);
                }
            }
        }
    }

    U count() const { return tight_.empty()?0:tight_[0][sum_]; }

    std::optional<U> kth(U k) const {
        if(k>=count()) return std::nullopt;
        U x=0;
        auto remain=sum_;
        bool tight=true;
        for(I i=0;i<digits_.size();++i) {
            const auto lim=tight?digits_[i]:base_-1;
            for(unsigned d=0;d<=lim && d<=remain;++d) {
                const bool next_tight=tight && d==digits_[i];
                const auto ways=(next_tight?tight_:free_)[i+1][remain-d];
                if(k>=ways) { k-=ways;continue; }
                x=x*base_+d;
                remain-=d;tight=next_tight;
                break;
            }
        }
        return x;
    }

    std::optional<U> rank(U x) const {
        if(x>upper_ || !count()) return std::nullopt;
        auto digits=digits_;
        for(auto i=digits.size();i-- >0;) { digits[i]=static_cast<unsigned>(x%base_);x/=base_; }
        auto remain=sum_;
        U ans=0;
        for(I i=0;i<digits.size();++i) {
            const auto c=digits[i];
            if(c>remain) return std::nullopt;
            for(unsigned d=0;d<c;++d) ans+=free_[i+1][remain-d];
            remain-=c;
        }
        if(remain) return std::nullopt;
        return ans;
    }
};
}  // namespace eez::daily
