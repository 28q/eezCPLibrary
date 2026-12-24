#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetrominoHardDrop.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TetrominoHardDrop.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct TetrominoPlacement{int quarter_turns,top,left;std::vector<int> cleared_rows;};
// Spawn at top already oriented, drop straight until blocked, then remove all full rows.
inline std::vector<TetrominoPlacement> tetromino_hard_drops(const Bits& p,const Bits& q,char kind){
    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return {};
    std::array<Cell,4> cells{};
    switch(kind){
    case 'I':cells={Cell{0,0},{0,1},{0,2},{0,3}};break;
    case 'O':cells={Cell{0,0},{0,1},{1,0},{1,1}};break;
    case 'T':cells={Cell{0,0},{0,1},{0,2},{1,1}};break;
    case 'L':cells={Cell{0,0},{1,0},{2,0},{2,1}};break;
    case 'J':cells={Cell{0,1},{1,1},{2,1},{2,0}};break;
    case 'S':cells={Cell{0,1},{0,2},{1,0},{1,1}};break;
    case 'Z':cells={Cell{0,0},{0,1},{1,1},{1,2}};break;
    default:throw std::invalid_argument("unknown tetromino");}
    if(!h||!w)return {};
    for(auto const& row:p)if(row.find('0')==std::string::npos)throw std::invalid_argument("source already contains full line");
    std::vector<TetrominoPlacement> out;std::vector<unsigned> seen;
    for(int rot=0;rot<4;++rot){
        unsigned signature=0;int height=0,width=0;for(auto c:cells){signature|=1U<<(c.r*4+c.c);height=std::max(height,c.r+1);width=std::max(width,c.c+1);}
        if(std::find(seen.begin(),seen.end(),signature)==seen.end()&&height<=h&&width<=w){seen.push_back(signature);
            for(int l=0;l<=w-width;++l){auto fit=[&](int t){if(t>h-height)return false;for(auto c:cells)if(p[t+c.r][l+c.c]=='1')return false;return true;};
                if(!fit(0))continue;
                int t=0;while(t<h-height&&fit(t+1))++t;Bits v=p;for(auto c:cells)v[t+c.r][l+c.c]='1';
                std::vector<int> full;int dest=h-1;for(int i=h-1;i>=0;--i){if(v[i].find('0')==std::string::npos)full.push_back(i);else{if(i!=dest)v[dest]=v[i];--dest;}}
                for(int i=0;i<=dest;++i)v[i]=std::string(w,'0');
                if(v==q){std::reverse(full.begin(),full.end());out.push_back({rot,t,l,std::move(full)});}
            }}
        for(auto& c:cells)c={c.c,height-1-c.r};
    }
    return out;
}
}
