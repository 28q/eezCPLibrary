#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastCircularStationVisitors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastCircularStationVisitors.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct LastCircularStationVisitors {
    struct Guest{int start;bool clockwise;};
    static std::vector<int> count(int n,std::span<const Guest> guests,std::uint64_t steps){
        using namespace transport_detail;check(n>0);using I=std::int64_t;I offset=I(steps%std::uint64_t(n));
        std::array<std::vector<int>,2> points{std::vector<int>(n,-1),std::vector<int>(n,-1)},credit{std::vector<int>(n),std::vector<int>(n)};
        std::vector<int> end;end.reserve(guests.size());for(auto [s,c]:guests){check(s>=0&&s<n);int e=int((s+(c?offset:-offset)+n)%n);
            points[c][e]=e;end.push_back(e);}
        for(int dir=0;dir<2;++dir){int seen=-1;auto&p=points[dir];for(int pass=0;pass<2;++pass)
            for(int j=0;j<n;++j){int i=dir?n-1-j:j;if(p[i]==i)seen=i;if(pass)p[i]=seen;}}
        for(int x=0;x<n;++x){std::array<I,2> dist{n,n};for(int dir=0;dir<2;++dir){int e=points[dir][x];
                if(e>=0)dist[dir]=(I(n)+(dir?I(e)-x:I(x)-e))%n;}
            for(int d=0;d<2;++d)if(dist[d]<n&&U(dist[d])<=steps&&dist[d]<=dist[1-d])++credit[d][points[d][x]];}
        std::vector<int> ans;ans.reserve(end.size());for(std::size_t i=0;i<end.size();++i)ans.push_back(credit[guests[i].clockwise][end[i]]);return ans;
    }
};
} // namespace eez::daily
