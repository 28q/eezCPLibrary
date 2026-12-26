#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingTwoListPairSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingTwoListPairSums.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class ChangingTwoListPairSums{
    using S=std::int32_t;using U=std::uint64_t;std::map<S,U> left_,right_;std::vector<S> b_;
public:
    ChangingTwoListPairSums(std::span<const S>a,std::span<const S>b):b_(b.begin(),b.end()){
        if(a.size()>std::numeric_limits<std::uint32_t>::max()||b.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("bag sizes");
        for(auto x:a)++left_[x];
        for(auto x:b)++right_[x];}
    void set(std::size_t i,S x){auto old=b_.at(i);if(old==x)return;auto p=right_.find(old);++right_[x];if(--p->second==0)right_.erase(p);b_[i]=x;}
    void add(std::size_t i,S d){auto v=std::int64_t(b_.at(i))+d;if(v<std::numeric_limits<S>::min()||v>std::numeric_limits<S>::max())throw std::overflow_error("updated value");set(i,static_cast<S>(v));}
    U count(std::int64_t t)const{constexpr std::int64_t lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();if(t<2*lo||t>2*hi)return 0;
        auto a=&left_,b=&right_;if(a->size()>b->size())std::swap(a,b);U ans=0;for(auto [x,f]:*a){auto y=t-x;if(y<lo||y>hi)continue;auto it=b->find(S(y));if(it!=b->end())ans+=f*it->second;}return ans;}
};
} // namespace eez::daily
