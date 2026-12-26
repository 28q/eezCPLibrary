#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedTopElection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedTopElection.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::uint64_t>> guaranteed_election_votes(std::span<const std::uint64_t> votes,std::size_t seats,std::uint64_t remaining){
    using U=std::uint64_t;const auto n=votes.size();
    if(!seats||seats>n) throw std::invalid_argument("seat count");
    U total=remaining;for(auto v:votes){if(v>std::numeric_limits<U>::max()-total)throw std::overflow_error("vote total");total+=v;}
    std::vector<std::optional<U>> ans(n);
    if(seats==n){std::fill(ans.begin(),ans.end(),0);return ans;}
    std::vector<std::size_t> ord(n);std::iota(ord.begin(),ord.end(),std::size_t{0});
    std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return votes[i]<votes[j];});
    std::vector<U> a(n),sum(n+1);
    for(std::size_t i=0;i<n;++i){a[i]=votes[ord[i]];sum[i+1]=sum[i]+a[i];}
    for(std::size_t i=0;i<n;++i){
        const std::size_t start=n-seats-(i>=n-seats);
        auto safe=[&](U x){
            if(a[i]+x==std::numeric_limits<U>::max())return true;
            const U target=a[i]+x+1;
            const auto end=std::size_t(std::lower_bound(a.begin()+start,a.end(),target)-a.begin());
            U count=end-start,already=sum[end]-sum[start];
            if(start<=i && i<end){--count;already-=a[i];}
            // Compare count*target > already + (remaining-x) without multiplying.
            return count && target>(already+remaining-x)/count;
        };
        if(!safe(remaining))continue;
        U lo=0,hi=remaining;
        while(lo<hi){const U m=lo+(hi-lo)/2;if(safe(m))hi=m;else lo=m+1;}
        ans[ord[i]]=lo;
    }
    return ans;
}
inline std::vector<std::optional<std::uint64_t>> guaranteed_election_votes(std::span<const std::uint32_t> votes,std::size_t seats,std::uint64_t remaining){
    std::vector<std::uint64_t> wide(votes.begin(),votes.end());return guaranteed_election_votes(wide,seats,remaining);
}
} // namespace eez::daily
