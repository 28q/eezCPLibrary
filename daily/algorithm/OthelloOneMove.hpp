#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OthelloOneMove.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OthelloOneMove.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct OthelloMove{Cell placed;std::vector<Cell> flips;};
// '.' empty, 'B' black, 'W' white. Exactly one legal Reversi placement; pass not counted.
inline std::optional<OthelloMove> othello_one_move(const Bits& p,const Bits& q,char player){
    if(player!='B'&&player!='W')throw std::invalid_argument("invalid player");
    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return {};
    char other=player=='B'?'W':'B';int changed=0;Cell pos{-1,-1};int placed=0;
    for(int i=0;i<h;++i)for(int j=0;j<w;++j){char a=p[i][j],b=q[i][j];auto valid=[](char c){return c=='.'||c=='B'||c=='W';};if(!valid(a)||!valid(b))throw std::invalid_argument("invalid disc");}
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]!=q[i][j]){
        if(q[i][j]!=player)return {};
        if(p[i][j]=='.'){pos={i,j};++placed;}else ++changed;}
    if(placed!=1)return {};
    OthelloMove out{pos,{}};
    for(int di=-1;di<=1;++di)for(int dj=-1;dj<=1;++dj)if(di||dj){
        int i=pos.r+di,j=pos.c+dj;std::vector<Cell> ray;auto in=[&](){return i>=0&&j>=0&&i<h&&j<w;};
        while(in()&&p[i][j]==other){ray.push_back({i,j});i+=di;j+=dj;}
        if(!in()||p[i][j]!=player)continue;
        for(auto c:ray){if(q[c.r][c.c]!=player)return {};out.flips.push_back(c);}
    }
    if(out.flips.empty()||static_cast<int>(out.flips.size())!=changed)return {};
    return out;
}
}
