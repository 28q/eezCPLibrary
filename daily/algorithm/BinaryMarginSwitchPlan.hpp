#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryMarginSwitchPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryMarginSwitchPlan.hpp.html
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct MarginSwitch{int r,s,c,d;}; // rows r,s and columns c,d, diagonally opposite bits equal
// Only checkerboards 10/01 <-> 01/10 are legal; margins stay fixed.
inline std::optional<std::vector<MarginSwitch>> binary_margin_switch_plan(const Bits& p,const Bits& q){
    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return {};
    std::vector<int> col(w),check(w);
    for(int i=0;i<h;++i){int a=0,b=0;for(int j=0;j<w;++j){a+=p[i][j]-'0';b+=q[i][j]-'0';col[j]+=p[i][j]-'0';check[j]+=q[i][j]-'0';}if(a!=b)return {};}
    if(col!=check)return {};
    auto canonical=[&](Bits x){
        auto remain=col;std::vector<int> perm(w);std::iota(perm.begin(),perm.end(),0);std::vector<MarginSwitch> out;
        for(int i=0;i<h;++i){
            std::sort(perm.begin(),perm.end(),[&](int a,int b){return remain[a]!=remain[b]?remain[a]>remain[b]:a<b;});
            int k=static_cast<int>(std::count(x[i].begin(),x[i].end(),'1'));std::vector<int> need,extra;
            for(int z=0;z<w;++z){int j=perm[z];if(z<k&&x[i][j]=='0')need.push_back(j);if(z>=k&&x[i][j]=='1')extra.push_back(j);}
            for(std::size_t z=0;z<need.size();++z){
                int c=need[z],d=extra[z],s=i+1;while(s<h&&(x[s][c]!='1'||x[s][d]!='0'))++s;
                if(s==h)throw std::logic_error("missing margin donor");
                out.push_back({i,s,c,d});std::swap(x[i][c],x[i][d]);std::swap(x[s][c],x[s][d]);}
            for(int j=0;j<w;++j)remain[j]-=x[i][j]-'0';
        }
        return out;
    };
    auto a=canonical(p),b=canonical(q);a.insert(a.end(),b.rbegin(),b.rend());return a;
}
}
