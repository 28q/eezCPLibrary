#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeElevatorRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeElevatorRoutes.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
#include <bit>

namespace eez::daily {
struct LiftSpan{int building;std::int32_t low,high;};
class SkybridgeElevatorRoutes{
    using I=std::int32_t;using U=std::uint64_t;using P=std::pair<I,I>;
    std::vector<std::vector<P>> local_;std::vector<I> starts_,upper_,ends_;std::vector<std::vector<int>> jump_;
    P reach(int a,I x)const{const auto& row=local_[a];auto it=std::upper_bound(row.begin(),row.end(),P{x,std::numeric_limits<I>::max()});
        if(it!=row.begin()){--it;if(x<=it->second)return *it;}return {x,x};}
    std::optional<I> advance(I x)const{auto it=std::upper_bound(starts_.begin(),starts_.end(),x);if(it==starts_.begin())return {};
        I y=upper_[std::size_t(it-starts_.begin()-1)];return y>x?std::optional<I>(y):std::nullopt;}
public:
    SkybridgeElevatorRoutes(int n,std::span<const LiftSpan> lifts){using namespace transport_detail;check(n>=0);size(lifts.size());local_.resize(n);
        for(auto [a,l,r]:lifts){check(a>=0&&a<n&&l<=r);local_[a].emplace_back(l,r);}std::vector<P>ranges;
        for(auto& row:local_){std::sort(row.begin(),row.end());std::vector<P> v;
            for(auto [l,r]:row){if(v.empty()||v.back().second<l)v.emplace_back(l,r);else v.back().second=std::max(v.back().second,r);}
            row.swap(v);ranges.insert(ranges.end(),row.begin(),row.end());}
        std::sort(ranges.begin(),ranges.end());for(auto [l,r]:ranges){starts_.push_back(l);upper_.push_back(upper_.empty()?r:std::max(upper_.back(),r));ends_.push_back(r);}
        std::sort(ends_.begin(),ends_.end());ends_.erase(std::unique(ends_.begin(),ends_.end()),ends_.end());int h=size(ends_.size());
        if(!h)return;
        jump_.assign(std::bit_width(unsigned(h)),std::vector<int>(h));
        for(int i=0;i<h;++i){auto y=advance(ends_[i]);jump_[0][i]=y?int(std::lower_bound(ends_.begin(),ends_.end(),*y)-ends_.begin()):i;}
        for(std::size_t k=1;k<jump_.size();++k)for(int i=0;i<h;++i)jump_[k][i]=jump_[k-1][jump_[k-1][i]];
    }
    std::optional<U> travel(int a,I y,int b,I w)const{using namespace transport_detail;check(a>=0&&std::size_t(a)<local_.size()&&b>=0&&std::size_t(b)<local_.size());
        if(y>w){std::swap(a,b);std::swap(y,w);}U vertical=U(std::int64_t(w)-y);I x=reach(a,y).second;
        if(a==b&&x>=w)return vertical;
        I goal=reach(b,w).first;if(x>=goal)return vertical+1;
        auto first=advance(x);if(!first)return {};U inside=1;int i=int(std::lower_bound(ends_.begin(),ends_.end(),*first)-ends_.begin());
        if(ends_[i]<goal){for(int k=int(jump_.size())-1;k>=0;--k){int j=jump_[k][i];if(j!=i&&ends_[j]<goal){i=j;inside+=U(1)<<k;}}
            if(ends_[jump_[0][i]]<goal)return {};
            ++inside;}
        return vertical+inside+1;
    }
};
} // namespace eez::daily
