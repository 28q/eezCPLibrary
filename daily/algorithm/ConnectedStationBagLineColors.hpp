#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedStationBagLineColors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedStationBagLineColors.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct ConnectedStationBagLineColors {
    struct Result{int colors;std::vector<int> line;};
    static Result solve(std::span<const int> p,int m,std::span<const std::vector<int>> bags){
        using namespace transport_detail;Tree t(p);check(m>=0&&p.size()==bags.size());
        std::vector<std::vector<int>> b(bags.begin(),bags.end());int palette=m>0;
        for(auto &row:b){std::sort(row.begin(),row.end());check(std::adjacent_find(row.begin(),row.end())==row.end());
            if(!row.empty())check(row.front()>=0&&row.back()<m);
            palette=std::max(palette,size(row.size()));
        }
        std::vector<int> line(m,-1),mark(palette,-1);std::vector<char> top(m);
        for(int u:t.order){
            for(int id:b[u]){
                if(p[u]<0||!std::binary_search(b[p[u]].begin(),b[p[u]].end(),id)){check(!top[id]);top[id]=1;}
                if(line[id]>=0){check(mark[line[id]]!=u);mark[line[id]]=u;}
            }
            int c=0;for(int id:b[u])if(line[id]<0){while(mark[c]==u)++c;line[id]=c;mark[c]=u;}
        }
        for(int &c:line)if(c<0)c=0;
        return {palette,std::move(line)};
    }
};
} // namespace eez::daily
