#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PublicLowerCardExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PublicLowerCardExchange.hpp.html
#include <bit>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline bool public_lower_card_exchange(std::span<const int> first,std::span<const int> second,std::span<const int> table){
    if(first.size()>12||second.size()>12||table.size()>12||first.size()+second.size()+table.size()>12)throw std::length_error("at most twelve cards");
    std::vector<int>a(first.begin(),first.end());a.insert(a.end(),second.begin(),second.end());a.insert(a.end(),table.begin(),table.end());
    unsigned n=unsigned(a.size()),all=(1u<<n)-1;std::vector<unsigned>enc(all+1);unsigned cells=1;for(unsigned i=0;i<n;++i){unsigned b=1u<<i;for(unsigned s=0;s<b;++s)enc[b+s]=cells+enc[s];cells*=3;}
    std::vector<signed char> memo(cells,-1);
    auto visit=[&](auto&& self,unsigned me,unsigned them)->bool{auto& ans=memo[enc[me]+2*enc[them]];if(ans>=0)return ans!=0;
        for(auto bits=me;bits;bits&=bits-1){auto i=std::countr_zero(bits);auto rest=me^(1u<<i);if(!self(self,them,rest)){ans=1;return true;}
            for(auto board=all^(me|them);board;board&=board-1){auto j=std::countr_zero(board);if(a[j]<a[i]&&!self(self,them,rest|(1u<<j))){ans=1;return true;}}}
        ans=0;return false;};
    return visit(visit,(1u<<first.size())-1,((1u<<second.size())-1)<<first.size());
}
} // namespace eez::daily
