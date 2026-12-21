#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingClassMatcher.hpp
// https://28q.github.io/eezCPLibrary/daily/string/StreamingClassMatcher.hpp.html
#include <algorithm>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class StreamingClassMatcher {
    using Word=std::uint64_t;
    std::size_t size_,limit_,words_;
    Word last_=0;
    std::vector<Word> masks_,states_;

public:
    using Class=std::bitset<256>;

    explicit StreamingClassMatcher(std::span<const Class> pattern,std::size_t limit=0)
        : size_(pattern.size()),limit_(std::min(limit,size_)),words_(size_/64+(size_%64!=0)) {
        if (!size_) return;
        if (words_>masks_.max_size()/256 || limit_>=states_.max_size()/words_)
            throw std::length_error("streaming class matcher too large");
        last_=Word{1}<<((size_-1)%64);
        masks_.resize(256*words_);
        states_.resize((limit_+1)*words_);
        for (std::size_t i=0;i<size_;++i) {
            const auto bit=Word{1}<<(i%64);
            for (std::size_t c=0;c<256;++c)
                if (pattern[i][c]) masks_[c*words_+i/64]|=bit;
        }
    }
    std::size_t length() const { return size_; }
    std::size_t limit() const { return limit_; }
    void reset() { std::fill(states_.begin(),states_.end(),0); }

    // True iff a match with at most limit() substitutions ends here.
    bool push(unsigned char c) {
        if (!size_) return true;
        const auto mask=std::size_t(c)*words_;
        for (std::size_t e=limit_+1;e;) {
            --e;
            const auto base=e*words_;
            Word carry=1,lower_carry=1;
            for (std::size_t i=0;i<words_;++i) {
                const Word old=states_[base+i],allowed=masks_[mask+i];
                Word v=((old<<1)|carry)&allowed;
                carry=old>>63;
                if (e) {
                    const Word lower=states_[base-words_+i];
                    v|=((lower<<1)|lower_carry)&~allowed;
                    lower_carry=lower>>63;
                }
                states_[base+i]=v;
            }
        }
        return (states_.back()&last_)!=0;
    }
    // Exact when within the configured limit, nullopt otherwise.
    std::optional<std::size_t> mismatches() const {
        if (!size_) return 0;
        for (std::size_t e=0;e<=limit_;++e)
            if (states_[(e+1)*words_-1]&last_) return e;
        return std::nullopt;
    }
};

} // namespace eez::daily
