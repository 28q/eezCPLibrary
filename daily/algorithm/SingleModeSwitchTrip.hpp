#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleModeSwitchTrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleModeSwitchTrip.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t,int> single_switch_trip(const std::vector<std::vector<std::uint32_t>>&d,std::uint32_t a,std::uint32_t b,std::uint32_t c,int s,int t){
    using namespace transport_detail;int n=size(d.size());check(s>=0&&s<n&&t>=0&&t<n);for(auto& row:d)check(row.size()==d.size());
    constexpr U hi=std::numeric_limits<U>::max();auto shortest=[&](int start,bool rev){
        std::vector<std::optional<U>>p(n);std::vector<bool>done(n);p[start]=0;
        for(int it=0;it<n;++it){int u=-1;for(int j=0;j<n;++j)if(p[j]&&!done[j]&&(u<0||*p[j]<*p[u]))u=j;
            if(u<0)break;
            done[u]=true;
            for(int v=0;v<n;++v){U w=rev?U(d[v][u])*b+c:U(d[u][v])*a;
                if(*p[u]<=hi-w){U x=*p[u]+w;if(!p[v]||x<*p[v])p[v]=x;}}}return p;};
    auto p=shortest(s,false),q=shortest(t,true);int at=-1;U val=0;for(int i=0;i<n;++i)if(p[i]&&q[i]&&*p[i]<=hi-*q[i]){
        U x=*p[i]+*q[i];if(at<0||x<val){at=i;val=x;}}
    if(at<0)throw std::overflow_error("switch trip total fare");
    return {val,at};
}
} // namespace eez::daily
