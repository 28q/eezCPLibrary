#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineOverwriteRecovery.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineOverwriteRecovery.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct LineStroke { bool row; int index; std::int32_t color; };
// Rows and columns can be overwritten with positive colors, starting blank (0).
inline std::optional<std::vector<LineStroke>> line_overwrite_recovery(const Matrix& q){
    auto [h,w]=detail::shape(q);using Hist=std::map<std::int32_t,int>;
    std::vector<Hist> rows(h),cols(w);for(int i=0;i<h;++i)for(int j=0;j<w;++j){
        if(q[i][j]<0)throw std::invalid_argument("negative paint");
        ++rows[i][q[i][j]];++cols[j][q[i][j]];
    }
    std::queue<std::pair<bool,int>> todo;auto offer=[&](bool r,int i){auto& m=r?rows[i]:cols[i];if(m.size()==1&&m.begin()->first>0)todo.emplace(r,i);};
    for(int i=0;i<h;++i)offer(true,i);
    for(int j=0;j<w;++j)offer(false,j);
    std::vector<bool> ur(h),uc(w);std::vector<LineStroke> out;
    while(!todo.empty()){
        auto [r,k]=todo.front();todo.pop();auto& m=r?rows[k]:cols[k];
        if((r?ur[k]:uc[k])||m.empty())continue;
        auto c=m.begin()->first;out.push_back({r,k,c});(r?ur:uc)[k]=true;
        for(int i=0;i<(r?w:h);++i){if((r?uc:ur)[i])continue;auto& o=(r?cols:rows)[i];auto it=o.find(c);if(!--it->second)o.erase(it);offer(!r,i);}
    }
    for(int i=0;i<h;++i)if(!ur[i])for(int j=0;j<w;++j)if(!uc[j]&&q[i][j])return {};
    std::reverse(out.begin(),out.end());return out;
}
}
