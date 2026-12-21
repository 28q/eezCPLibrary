#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/CircularCapacityPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/CircularCapacityPartition.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class CircularCapacityPartition {
    std::size_t n_;
    bool possible_=true;
    std::vector<std::vector<std::size_t>> jump_;
    void check(std::size_t start)const{
        if(start>=n_)throw std::out_of_range("circular partition start");
    }
public:
    CircularCapacityPartition(std::span<const std::uint64_t> a,std::uint64_t capacity):n_(a.size()){
        if(n_>(std::numeric_limits<std::size_t>::max()-1)/2)
            throw std::length_error("circular partition size");
        for(auto x:a)if(x>capacity){possible_=false;return;}
        if(!n_)return;
        const auto end=2*n_;
        jump_.emplace_back(end+1,end);
        std::uint64_t weight=0;
        std::size_t r=0;
        for(std::size_t l=0;l<end;++l){
            const auto bound=l+std::min(n_,end-l);
            while(r<bound && a[r%n_]<=capacity-weight)weight+=a[r++%n_];
            jump_[0][l]=r;
            weight-=a[l%n_];
        }
        const auto levels=std::size_t(std::bit_width(n_));
        for(std::size_t b=1;b<levels;++b){
            std::vector<std::size_t> row(end+1);
            for(std::size_t j=0;j<=end;++j)row[j]=jump_[b-1][jump_[b-1][j]];
            jump_.push_back(std::move(row));
        }
    }
    std::optional<std::size_t> minimum_parts(std::size_t start) const {
        check(start);
        if(!possible_)return std::nullopt;
        auto at=start;
        const auto end=start+n_;
        std::size_t count=0;
        for(auto b=jump_.size();b--;)if(jump_[b][at]<end){
            at=jump_[b][at];count+=std::size_t{1}<<b;
        }
        return count+1;
    }
    std::optional<std::pair<std::size_t,std::size_t>> best_start() const {
        if(!n_ || !possible_)return std::nullopt;
        std::pair<std::size_t,std::size_t> ans{*minimum_parts(0),0};
        for(std::size_t i=1;i<n_;++i)ans=std::min(ans,std::pair{*minimum_parts(i),i});
        return ans; // (part count, start)
    }
    std::optional<std::vector<std::size_t>> lengths(std::size_t start) const{
        check(start);
        if(!possible_)return std::nullopt;
        std::vector<std::size_t> ans;
        const auto end=start+n_;
        for(auto curr=start;curr<end;){
            const auto after=std::min(end,jump_[0][curr]);
            ans.push_back(after-curr);curr=after;
        }
        return ans;
    }
};

} // namespace eez::daily
