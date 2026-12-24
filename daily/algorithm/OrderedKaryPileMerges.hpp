#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedKaryPileMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedKaryPileMerges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct KaryPileMerge {std::size_t left,right;}; // [left,right) original cells
struct KaryPileMergeAnswer {std::int64_t cost;std::vector<KaryPileMerge> merges;};
// Merge exactly k consecutive piles to their sum; charge that sum each time.
// Source/target masses are strictly positive, so final blocks have unique cuts.
inline std::optional<KaryPileMergeAnswer> ordered_kary_pile_merges(
        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t block_limit=400){
    if(k<2)return std::nullopt;
    for(int h:p)if(h<=0)return std::nullopt;
    for(int h:q)if(h<=0)return std::nullopt;
    KaryPileMergeAnswer ans{0,{}};std::size_t pos=0;
    for(int goal:q){
        const auto start=pos;std::int64_t mass=0;
        while(pos<p.size() && mass<goal)mass+=p[pos++];
        if(mass!=goal)return std::nullopt;
        const auto n=pos-start;if(n==1)continue;
        if(k>n || (n-1)%(k-1))return std::nullopt;
        if(n>block_limit || n>20000)throw std::length_error("pile merge block DP budget");
        std::vector<std::int64_t> sums(n+1),cost(n*n);std::vector<std::size_t> split(n*n);
        for(std::size_t i=0;i<n;++i)sums[i+1]=sums[i]+p[start+i];
        for(std::size_t len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){
            const auto r=l+len-1;auto best=std::numeric_limits<std::int64_t>::max();
            for(std::size_t m=l;m<r;m+=k-1){
                auto x=cost[l*n+m]+cost[(m+1)*n+r];if(x<best){best=x;split[l*n+r]=m;}
            }
            cost[l*n+r]=best+((len-1)%(k-1)==0?sums[r+1]-sums[l]:0);
        }
        if(ans.cost>std::numeric_limits<std::int64_t>::max()-cost[n-1])throw std::overflow_error("merge cost overflow");
        ans.cost+=cost[n-1];
        struct Frame{std::size_t l,r;bool end;};std::vector<Frame> todo;todo.push_back({0,n-1,false});
        while(!todo.empty()){
            auto [l,r,end]=todo.back();todo.pop_back();if(l==r)continue;
            if(end){if((r-l)%(k-1)==0)ans.merges.push_back({start+l,start+r+1});continue;}
            auto m=split[l*n+r];todo.push_back({l,r,true});todo.push_back({m+1,r,false});todo.push_back({l,m,false});
        }
    }
    return pos==p.size()?std::optional{ans}:std::nullopt;
}
}  // namespace eez::daily
