#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrientedSegmentPlotterTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrientedSegmentPlotterTour.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>
#include <array>
#include <utility>

namespace eez::daily {
struct OrientedSegmentPlotterTour {
    using Point=std::pair<int,int>;struct Segment{Point a,b;};
    static long double minimum(Point start,const std::vector<Segment>& seg,long double travel,long double draw){
        using transport_detail::check;check(travel>0&&draw>0&&std::isfinite(travel)&&std::isfinite(draw)&&seg.size()<=16);
        int n=int(seg.size());if(!n)return 0;
        using F=long double;auto dist=[](Point p,Point q){return std::hypot(F(p.first)-q.first,F(p.second)-q.second);};
        std::vector<Point> end;F fixed=0;for(auto x:seg){end.push_back(x.a);end.push_back(x.b);fixed+=dist(x.a,x.b)/draw;}
        int lanes=2*n,m=1<<n;std::vector<std::vector<F>> link(lanes,std::vector<F>(lanes));
        for(int i=0;i<lanes;++i)for(int j=0;j<lanes;++j)link[i][j]=dist(end[i],end[j^1]);
        std::vector<F>d(std::size_t(m)*lanes,std::numeric_limits<F>::infinity());
        auto at=[&](int mask,int j)->F&{return d[std::size_t(mask)*lanes+j];};
        for(int i=0;i<lanes;++i)at(1<<(i/2),i)=dist(start,end[i^1]);
        for(int mask=1;mask<m;++mask)for(int i=0;i<lanes;++i)if(mask>>(i/2)&1)
            for(int j=0;j<lanes;++j)if(!(mask>>(j/2)&1)){auto& to=at(mask|(1<<(j/2)),j);to=std::min(to,at(mask,i)+link[i][j]);}
        return fixed+*std::min_element(d.end()-lanes,d.end())/travel;
    }
};
} // namespace eez::daily
