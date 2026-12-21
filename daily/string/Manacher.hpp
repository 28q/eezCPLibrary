#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Manacher.hpp
// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace eez::daily {

class Manacher {
    std::vector<std::size_t> odd_, even_;

    template<bool Odd, class Seq>
    static std::vector<std::size_t> radii(const Seq& s) {
        const std::size_t n = s.size();
        std::vector<std::size_t> d(n);
        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {
            // [l,r) is the previously reached rightmost palindrome.
            auto k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};
            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;
            d[i] = k;
            if (i + k > r) {
                l = i - (k - Odd);
                r = i + k;
            }
        }
        return d;
    }

public:
    template<class Seq>
    explicit Manacher(const Seq& s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}

    const std::vector<std::size_t>& odd() const { return odd_; }
    const std::vector<std::size_t>& even() const { return even_; }

    bool is_palindrome(std::size_t l, std::size_t r) const {
        assert(l <= r && r <= odd_.size());
        const auto len = r - l, m = l + len / 2;
        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m] >= len / 2);
    }

    std::pair<std::size_t, std::size_t> longest() const {
        std::size_t l = 0, r = 0;
        for (std::size_t i = 0; i < odd_.size(); ++i) {
            if (odd_[i] + (odd_[i] - 1) > r - l) {
                l = i - (odd_[i] - 1);
                r = i + odd_[i];
            }
            if (even_[i] + even_[i] > r - l) {
                l = i - even_[i];
                r = i + even_[i];
            }
        }
        return {l, r};
    }
};

} // namespace eez::daily
