#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubstringEditDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubstringEditDistance.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

enum class StreamingEditMode { any_suffix, entire_prefix };

class StreamingSubstringEditDistance {
    using Word=std::uint64_t;
    std::size_t size_,words_,distance_,fed_=0;
    StreamingEditMode mode_;
    Word last_=0;
    std::array<std::size_t,256> mask_index_{};
    std::vector<Word> masks_,pv_,mv_;

public:
    explicit StreamingSubstringEditDistance(std::string_view pattern,
        StreamingEditMode mode=StreamingEditMode::any_suffix)
        : size_(pattern.size()),words_(size_/64+(size_%64!=0)),distance_(size_),mode_(mode) {
        if (!words_) return;
        last_=Word{1}<<((size_-1)%64);
        std::size_t rows=1;
        for (unsigned char c:pattern) if (!mask_index_[c]) mask_index_[c]=rows++;
        if (words_>masks_.max_size()/rows) throw std::length_error("edit distance masks too large");
        masks_.resize(rows*words_);
        for (std::size_t i=0;i<size_;++i)
            masks_[mask_index_[static_cast<unsigned char>(pattern[i])]*words_+i/64]|=Word{1}<<(i%64);
        pv_.assign(words_,~Word{0});
        mv_.assign(words_,0);
    }
    std::size_t distance() const { return distance_; }
    void reset() {
        fed_=0;
        distance_=size_;
        std::fill(pv_.begin(),pv_.end(),~Word{0});
        std::fill(mv_.begin(),mv_.end(),0);
    }

    std::size_t push(unsigned char c) {
        const bool global=mode_==StreamingEditMode::entire_prefix;
        if (global) {
            if (fed_==std::numeric_limits<std::size_t>::max())
                throw std::length_error("streamed prefix too long");
            ++fed_;
        }
        if (!words_) return distance_=fed_;
        const auto mask=mask_index_[c]*words_;
        Word carry=0,pos_carry=Word(global),neg_carry=0;
        for (std::size_t i=0;i<words_;++i) {
            const Word p=pv_[i],m=mv_[i],e=masks_[mask+i];
            const Word xv=e|m;
            const Word a=e&p,b=a+p,s=b+carry;
            carry=Word(b<a || s<b);
            const Word xh=(s^p)|e;
            Word ph=m|~(xh|p),mh=p&xh;
            if (i+1==words_) {
                if (ph&last_) ++distance_;
                if (mh&last_) --distance_;
            }
            const Word next_pos=ph>>63,next_neg=mh>>63;
            ph=(ph<<1)|pos_carry;
            mh=(mh<<1)|neg_carry;
            pos_carry=next_pos; neg_carry=next_neg;
            pv_[i]=mh|~(xv|ph);
            mv_[i]=ph&xv;
        }
        return distance_;
    }
};

} // namespace eez::daily
