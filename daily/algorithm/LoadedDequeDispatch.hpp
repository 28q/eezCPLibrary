#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LoadedDequeDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LoadedDequeDispatch.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <string>
namespace eez::daily {
// Initially all cars are parked. A car exits at either end; equal labels allowed.
inline std::optional<std::string> loaded_deque_dispatch(std::span<const int> p,std::span<const int> q) {
    if(p.size()!=q.size())return std::nullopt;
    const int n=transport_detail::size(p.size());
    // stage k, left removals i: record one last move. Triangular storage.
    std::vector<std::string> dir(std::size_t(n)+1);dir[0]="*";
    for(int k=0;k<n;++k){
        auto& next=dir[k+1];next.assign(std::size_t(k)+2,'?');bool any=false;
        for(int i=0;i<=k;++i)if(dir[k][i]!='?'){
            if(p[i]==q[k]){next[i+1]='L';any=true;}
            if(p[n-1-k+i]==q[k]){next[i]='R';any=true;}
        }
        if(!any)return std::nullopt;
    }
    std::size_t i=dir[n].find_first_not_of('?');std::string out(n,'?');
    for(int k=n;k>0;--k){out[k-1]=dir[k][i];i-=out[k-1]=='L';}
    return out;
}
}
