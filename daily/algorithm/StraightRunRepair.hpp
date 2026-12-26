// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightRunRepair.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightRunRepair.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RunRepair {int repairs; Cell begin; bool vertical;};
inline std::optional<RunRepair> straight_run_repair(const Bits& g,int k){
    auto [h,w]=detail::shape(g);if(k<=0)throw std::invalid_argument("nonpositive length");
    std::optional<RunRepair> best;
    for(int vert=0;vert<2;++vert){
        int lines=vert?w:h,len=vert?h:w;
        for(int a=0;a<lines;++a){
            int holes=0,blocked=0;
            auto at=[&](int b){return vert?g[b][a]:g[a][b];};
            for(int b=0;b<len;++b){
                char z=at(b);if(z!='x'&&z!='.'&&z!='o')throw std::invalid_argument("invalid mark");
                holes+=z=='.';blocked+=z=='x';
                if(b>=k){z=at(b-k);holes-=z=='.';blocked-=z=='x';}
                if(b>=k-1&&!blocked&&(!best||holes<best->repairs)){
                    best=RunRepair{holes,vert?Cell{b-k+1,a}:Cell{a,b-k+1},vert!=0};
                }
            }
        }
    }
    return best;
}
} // namespace eez::daily::board
