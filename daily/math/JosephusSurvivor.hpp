#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/JosephusSurvivor.hpp
// https://28q.github.io/eezCPLibrary/daily/math/JosephusSurvivor.hpp.html
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Zero-based survivor, first removal is at index (k-1) % n.
inline std::uint64_t josephus_survivor(std::uint64_t n, std::uint64_t k) {
    using U=std::uint64_t;
    if(!n || !k) throw std::invalid_argument("Josephus size and step must be positive");
    if(k==1) return n-1;
    std::vector<U> levels;
    while(n/k>=2) {
        levels.push_back(n);
        n-=n/k;
    }
    U r=0;
    for(U m=2;m<=n;++m) {
        const auto t=k%m;
        r=r>=m-t?r-(m-t):r+t;
    }
    for(auto it=levels.rbegin();it!=levels.rend();++it) {
        const auto m=*it, rem=m%k;
        if(r<rem) r=m-(rem-r);
        else {
            r-=rem;
            r+=r/(k-1);
        }
    }
    return r;
}
}  // namespace eez::daily
