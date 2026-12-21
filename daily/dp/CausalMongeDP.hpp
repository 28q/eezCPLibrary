#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/CausalMongeDP.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/CausalMongeDP.hpp.html
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>
#include "../algorithm/Smawk.hpp"

namespace eez::daily {

template<class T>
struct CausalMongeResult {
    std::vector<T> values;
    std::vector<std::size_t> predecessor;
};

// The caller supplies exact arithmetic and a fixed Monge transition matrix.
template<class T,class Cost,class RowWeight>
CausalMongeResult<T> causal_monge_dp(std::size_t n,T initial,Cost cost,RowWeight row_weight){
    using S=std::size_t;
    struct Choice {T value;S from;};
    CausalMongeResult<T> out;
    if(!n)return out;
    std::vector<T> weight;
    out.values.reserve(n);out.predecessor.reserve(n);weight.reserve(n);
    const auto emit=[&](Choice value){
        const S j=out.values.size();
        out.values.push_back(std::move(value.value));
        out.predecessor.push_back(value.from);
        weight.push_back(row_weight(j,std::as_const(out.values.back())));
    };
    emit({std::move(initial),n});
    const auto value=[&](S i,S j)->T{return weight[i]+cost(i,j);};

    // Pending memo entries summarize earlier rows with prefix validity.
    std::vector<S> memo(n,n);
    S r=0,c=1,memo_end=1;
    while(c<n){
        const S p=c+std::min(c-r,n-1-c);
        const auto source=[&](S j,S i){return i?r+i-1:j<memo_end?memo[j]:n;};
        const auto found=smawk(p-c+1,c-r+1,[&](S offset,S candidate,S incumbent){
            const S j=c+offset,a=source(j,candidate),b=source(j,incumbent);
            if(a==n)return false;
            if(b==n)return true;
            return value(a,j)<value(b,j);
        });
        std::vector<Choice> best;
        best.reserve(found.size());
        for(S k=0;k<found.size();++k){
            const S j=c+k,i=source(j,found[k]);
            if(i==n)throw std::logic_error("inconsistent causal Monge matrix");
            best.push_back({value(i,j),i});
        }
        emit(best[0]);
        bool restart=false;
        for(S j=c+1;j<=p;++j){
            T v=value(j-1,j);
            if(v<best[j-c].value){
                emit({std::move(v),j-1});
                r=j-1;c=j+1;memo_end=c;restart=true;break;
            }
            emit(best[j-c]);
            if(j<p && value(j-1,p)<best.back().value){
                for(S k=j+1;k<=p;++k)memo[k]=best[k-c].from;
                r=j-1;c=j+1;memo_end=p+1;restart=true;break;
            }
        }
        if(!restart){c=p+1;r=std::max(r,best.back().from);}
    }
    return out;
}

} // namespace eez::daily
