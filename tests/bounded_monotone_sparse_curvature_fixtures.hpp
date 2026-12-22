#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace curvature_fixture {
using I=__int128_t;
using U=std::uint64_t;
using V=std::vector<std::int64_t>;

inline std::pair<V,V> make(int n,int m,int mode,U seed){
    std::mt19937_64 rng(seed);
    const auto create=[&](int len,bool right){
        V x(len);
        if(mode==242){
            std::int64_t d=right?2LL*len+2089:2048;
            for(int i=1;i<len;++i){
                if(right)d+=i%12389==527?1024:-2;
                else d+=i%18181==867?-511:1;
                x[i]=x[i-1]+d;
            }
            return x;
        }
        const int span=std::max(7,len/(right?13:9));
        const std::int64_t initial=mode==240?1000+len/8:1000;
        std::int64_t d=initial;
        for(int i=1;i<len;++i){
            if(mode==243)d=140+std::int64_t(rng()%359);
            else if(mode==244)d=2000-i/1024;
            else if(mode==248)d=(i%2?151:1)+std::int64_t(rng()%10);
            else if(mode==249)d=97+(i/std::max(1,len/7)%2?21:0)+(right?2:0);
            else if(mode==250)d=(right?110:140)+std::int64_t(rng()%201);
            else if(mode==240||mode==241||mode==245||mode==246||mode==247){
                if((i+(right?span/3:0))%span==0)d=initial;
                else d-=mode==240?std::int64_t(rng()%2):std::int64_t(rng()%59==0);
                const bool cluster=mode==245&&3*len/5<=i&&i<3*len/5+len/240;
                if(cluster)d+=(i%2?31:-31);
            }else throw std::invalid_argument("curvature mode");
            x[i]=x[i-1]+d;
        }
        return x;
    };
    auto a=create(n,false),b=create(m,true);
    if(mode==246||mode==247){
        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));
        for(auto* v:{&a,&b}){
            const I base=mode==246?I(std::numeric_limits<std::int64_t>::max())-I(v->back())*scale:
                                   I(std::numeric_limits<std::int64_t>::min());
            for(auto& x:*v)x=std::int64_t(base+I(x)*scale);
        }
    }
    return {std::move(a),std::move(b)};
}
} // namespace curvature_fixture
