#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourCityWorldTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourCityWorldTour.hpp.html
#include "detail/TransportHopMatrix.hpp"
#include <array>
#include <optional>

namespace eez::daily {
struct WorldTourFour{std::int64_t length;std::array<int,4>cities;};
inline std::optional<WorldTourFour> four_city_world_tour(int n,const std::vector<std::pair<int,int>>&arc,std::size_t max_cells=12000000){
    using namespace transport_detail;auto d=hop_matrix(n,arc,true,max_cells);std::vector<std::array<int,3>>in(n,{-1,-1,-1}),out=in;
    auto keep=[](auto&best,int fresh,auto score){for(int&z:best)if(z<0||score(fresh)>score(z)){std::swap(z,fresh);if(fresh<0)break;}};
    for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(u!=v&&d[u][v]>=0){keep(in[v],u,[&](int x){return d[x][v];});keep(out[u],v,[&](int x){return d[u][x];});}
    std::optional<WorldTourFour>best;for(int b=0;b<n;++b)for(int c=0;c<n;++c)if(b!=c&&d[b][c]>=0){
        for(int a:in[b])if(a>=0&&a!=c)for(int x:out[c])if(x>=0&&x!=a&&x!=b){auto len=std::int64_t(d[a][b])+d[b][c]+d[c][x];
            if(!best||best->length<len)best=WorldTourFour{len,{a,b,c,x}};}}
    return best;
}
} // namespace eez::daily
