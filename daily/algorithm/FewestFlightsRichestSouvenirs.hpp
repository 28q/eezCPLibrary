#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFlightsRichestSouvenirs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFlightsRichestSouvenirs.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct ShortestSouvenirTrip{int flights;std::uint64_t value;};
class FewestFlightsRichestSouvenirs{
    int n_;std::vector<std::vector<ShortestSouvenirTrip>> table_;
public:
    FewestFlightsRichestSouvenirs(const std::vector<std::uint64_t>& value,const std::vector<std::pair<int,int>>& flights):n_(transport_detail::size(value.size())),table_(n_,std::vector<ShortestSouvenirTrip>(n_,{-1,0})){
        std::vector<std::vector<int>> g(n_);for(auto[u,v]:flights){transport_detail::check(u>=0 && u<n_ && v>=0 && v<n_);g[u].push_back(v);}
        for(int s=0;s<n_;++s){auto& row=table_[s];std::vector<int> q{s};row[s]={0,value[s]};
            for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u]){
                int d=row[u].flights+1;if(row[v].flights>=0 && row[v].flights!=d)continue;
                auto score=transport_detail::add(row[u].value,value[v]);
                if(row[v].flights<0){row[v]={d,score};q.push_back(v);}else if(row[v].flights==d)row[v].value=std::max(row[v].value,score);
            }}
        }
    }
    std::optional<ShortestSouvenirTrip> query(int from,int to)const{
        transport_detail::check(from>=0 && from<n_ && to>=0 && to<n_);auto s=table_[from][to];if(s.flights<0)return std::nullopt;return s;
    }
};
} // namespace eez::daily
