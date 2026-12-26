// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastMonotoneBoardWord.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastMonotoneBoardWord.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::string least_monotone_board_word(const Bits& g){
    auto [h,w]=detail::shape(g);if(!h||!w)throw std::invalid_argument("empty");
    std::vector<int> rows{0},next;std::string out(1,g[0][0]);
    for(int d=1;d<=h-1+(w-1);++d){
        next.clear();unsigned best=256;
        auto see=[&](int r){int c=d-r;
            if(r>=h||c<0||c>=w)return;
            unsigned ch=static_cast<unsigned char>(g[r][c]);if(ch>best)return;
            if(ch<best){best=ch;next.clear();}
            if(next.empty()||next.back()!=r)next.push_back(r);
        };
        for(int r:rows){see(r);see(r+1);}
        rows.swap(next);out.push_back(g[rows[0]][d-rows[0]]);
    }
    return out;
}
} // namespace eez::daily::board
