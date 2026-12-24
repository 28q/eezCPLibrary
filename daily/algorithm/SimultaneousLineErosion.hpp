#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousLineErosion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousLineErosion.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct ErosionRound{std::vector<int> rows,columns;};
struct ErosionResult{std::vector<ErosionRound> rounds;std::vector<int> rows,columns;};
// In each synchronous round erase every monochrome surviving line of current length >=2.
inline ErosionResult simultaneous_line_erosion(const Matrix& p){
    auto [h,w]=detail::shape(p);using Hist=std::map<std::int32_t,int>;
    std::vector<Hist> rh(h),ch(w);for(int i=0;i<h;++i)for(int j=0;j<w;++j){++rh[i][p[i][j]];++ch[j][p[i][j]];}
    std::vector<bool> gone_r(h),gone_c(w);ErosionRound cur;int alive_h=h,alive_w=w;
    for(int i=0;i<h;++i)if(w>=2&&rh[i].size()==1)cur.rows.push_back(i);
    for(int j=0;j<w;++j)if(h>=2&&ch[j].size()==1)cur.columns.push_back(j);
    ErosionResult out;
    while(!cur.rows.empty()||!cur.columns.empty()){
        for(auto i:cur.rows)gone_r[i]=true;
        for(auto j:cur.columns)gone_c[j]=true;
        alive_h-=static_cast<int>(cur.rows.size());alive_w-=static_cast<int>(cur.columns.size());
        ErosionRound next;
        auto drop=[](Hist& m,std::int32_t x){auto it=m.find(x);if(!--it->second){m.erase(it);return m.size()==1;}return false;};
        for(auto i:cur.rows)for(int j=0;j<w;++j)if(!gone_c[j]&&drop(ch[j],p[i][j])&&alive_h>=2)next.columns.push_back(j);
        for(auto j:cur.columns)for(int i=0;i<h;++i)if(!gone_r[i]&&drop(rh[i],p[i][j])&&alive_w>=2)next.rows.push_back(i);
        out.rounds.push_back(std::move(cur));cur=std::move(next);
    }
    for(int i=0;i<h;++i)if(!gone_r[i])out.rows.push_back(i);
    for(int j=0;j<w;++j)if(!gone_c[j])out.columns.push_back(j);
    return out;
}
}
