#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicBoardResidue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicBoardResidue.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
// Every row and every column must be a palindrome. Specify number of ones modulo 4.
inline std::optional<std::vector<Cell>> palindromic_board_residue(const Bits& p,int residue=0){
    auto [h,w]=detail::bits(p);if(residue<0||residue>=4)throw std::invalid_argument("invalid residue");
    struct Orbit{int i,j,size,ones;std::array<signed char,4> take;};std::vector<Orbit> o;
    using T=std::int64_t;constexpr T inf=std::numeric_limits<T>::max()/4;std::array<T,4> d={0,inf,inf,inf};
    for(int i=0;i<(h+1)/2;++i)for(int j=0;j<(w+1)/2;++j){
        int y=h-1-i,x=w-1-j,k=1+(y!=i)+(x!=j)+((y!=i)&&(x!=j));
        int ones=(p[i][j]=='1')+(y!=i&&p[y][j]=='1')+(x!=j&&p[i][x]=='1')+(y!=i&&x!=j&&p[y][x]=='1');
        Orbit orbit{i,j,k,ones,{}};std::array<T,4> e={inf,inf,inf,inf};
        for(int r=0;r<4;++r)if(d[r]!=inf)for(int b:{0,1}){int s=(r+b*k)%4;T val=d[r]+(b?k-ones:ones);
            if(val<e[s]){e[s]=val;orbit.take[s]=static_cast<signed char>(b);}}
        d=e;o.push_back(orbit);
    }
    if(d[residue]==inf)return {};
    std::vector<Cell> out;
    for(auto it=o.rbegin();it!=o.rend();++it){int b=it->take[residue],i=it->i,j=it->j,y=h-1-i,x=w-1-j;
        auto put=[&](int r,int c){if(p[r][c]-'0'!=b)out.push_back({r,c});};
        put(i,j);if(y!=i)put(y,j);if(x!=j)put(i,x);if(x!=j&&y!=i)put(y,x);residue=(residue+4-(b*it->size)%4)%4;}
    return out;
}
}
