#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineShortcutDistanceHistogram.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineShortcutDistanceHistogram.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct LineShortcutDistanceHistogram {
    using I=std::int64_t;
    static std::vector<I> solve(int n,int x,int y){
        using transport_detail::check;check(n>0&&x>=0&&y>=0&&x<n&&y<n);if(x>y)std::swap(x,y);
        std::vector<I> out(n),delta(std::size_t(n)+1);if(y-x<=1){for(int d=1;d<n;++d)out[d]=n-d;return out;}
        const int a=x,b=n-1-y,c=y-x+1;
        for(int d=1;d<n;++d){out[d]=I(std::max(0,a-d))+std::max(0,b-d);
            if(d<=(c-1)/2)out[d]+=c;else if(c%2==0&&d==c/2)out[d]+=c/2;}
        auto add=[&](int l,int r,I k){if(l<=r){delta[l]+=k;delta[std::size_t(r)+1]-=k;}};
        for(int len:{a,b})for(int i=1;i<=len;++i){add(i,i,1);add(i+1,i+(c-1)/2,2);if(c%2==0)add(i+c/2,i+c/2,1);}
        if(b)for(int i=1;i<=a;++i)add(i+2,i+b+1,1);
        I s=0;for(int i=1;i<n;++i){s+=delta[i];out[i]+=s;}
        return out;
    }
};
} // namespace eez::daily
