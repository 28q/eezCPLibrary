#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedLeftDonorPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedLeftDonorPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct SignedLeftDonation {std::size_t from,to;int delta,times;};
// Inputs must be -1,0,+1. Choose donor i<j currently equal to s in {-1,+1},
// then add s to position j, leaving i unchanged.
inline std::optional<std::vector<SignedLeftDonation>> signed_left_donor_plan(
        std::span<const int> p,std::span<const int> q) {
    if(p.size()!=q.size()) return std::nullopt;
    const auto n=p.size();std::size_t pos=n,neg=n;
    std::vector<SignedLeftDonation> out;
    for(std::size_t i=0;i<n;++i){
        if(p[i]<-1 || p[i]>1 || q[i]<-1 || q[i]>1)return std::nullopt;
        const int d=q[i]-p[i];
        if(d && (d>0?pos:neg)==n)return std::nullopt;
        if(d)out.push_back({d>0?pos:neg,i,d>0?1:-1,d>0?d:-d});
        if(p[i]==1)pos=i;
        if(p[i]==-1)neg=i;
    }
    std::reverse(out.begin(),out.end());
    return out;
}
}  // namespace eez::daily
