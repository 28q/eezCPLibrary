#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRectangleStickStock.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRectangleStickStock.hpp.html
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>

namespace eez::daily {
class ShapeStickStock{
    using U=std::uint64_t;std::map<std::uint32_t,U> counts_;U total_=0,pairs_=0,quads_=0;
public:
    void add(std::uint32_t len,U n=1){if(!len)throw std::invalid_argument("positive stick length");if(!n)return;
        if(n>std::numeric_limits<U>::max()-total_)throw std::overflow_error("stick stock");
        auto& c=counts_[len];auto old=c;c+=n;total_+=n;pairs_+=c/2-old/2;quads_+=c/4-old/4;}
    bool remove(std::uint32_t len,U n=1){if(!len)throw std::invalid_argument("positive stick length");if(!n)return true;
        auto it=counts_.find(len);if(it==counts_.end()||it->second<n)return false;
        auto old=it->second,c=old-n;total_-=n;pairs_-=old/2-c/2;quads_-=old/4-c/4;if(c)it->second=c;else counts_.erase(it);return true;}
    bool can_make(U squares,U rectangles)const{return squares<=quads_ && squares<=pairs_/2 && rectangles<=pairs_/2-squares;}
};
} // namespace eez::daily
