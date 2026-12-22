#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace marginal_fixture {
using I=__int128_t;
using U=std::uint64_t;
using V=std::vector<std::int64_t>;

inline std::pair<V,V> make(int n,int m,int mode,U seed){
    std::mt19937_64 rng(seed);
    const auto gen=[&](int length,bool side){
        V x(length);
        const bool fast=side==(mode==302);
        for(int i=1;i<length;++i){
            U d=fast?500+rng()%129:95+rng()%73;
            if(mode==301||mode==302||mode==307||mode==311||mode==312){
                // Reserve deterministic, irregular very sparse outlier positions.
                if((i%24317==1219)||(i%29389==4711))d=fast?rng()%5:900+rng()%121;
            }else if(mode==303){
                d=fast?44+rng()%8:31+rng()%13;
                if(i%51031==1103)d=fast?21:67;
            }else if(mode==304){
                d=100+rng()%171;
            }else if(mode==305){
                d=123+rng()%13;
            }else if(mode==306){
                if(i%2149==131)d=fast?71:661;
            }else if(mode==308){
                d=(fast?(i%2?29:131):(i%2?62:70))+rng()%5;
            }else if(mode==309){
                constexpr U a[4]={14,20,145,177},b[4]={70,84,68,82};
                d=(fast?a[i%4]:b[i%4])+rng()%5;
                if(i%66007==373)d=fast?2:332;
            }else if(mode==310){
                d=(i%2?151:1)+rng()%10;
            }else if(mode==313){
                d=fast?(i%2?36:114):(i%2?16:45);
            }else if(mode!=300)throw std::invalid_argument("unknown marginal shape");
            x[i]=x[i-1]+std::int64_t(d);
        }
        return x;
    };
    auto a=gen(n,false),b=gen(m,true);
    if(mode==307||mode==311||mode==312){
        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));
        for(auto* x:{&a,&b}){
            const bool high=mode==311||(mode==307&&x==&b);
            const I base=high?I(std::numeric_limits<std::int64_t>::max())-I(x->back())*scale:
                              I(std::numeric_limits<std::int64_t>::min());
            for(auto& v:*x)v=std::int64_t(base+I(v)*scale);
        }
    }
    return {std::move(a),std::move(b)};
}
} // namespace marginal_fixture
