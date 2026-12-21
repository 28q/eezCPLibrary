#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctPalindromicSubsequences.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DistinctPalindromicSubsequences.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class DistinctPalindromicSubsequences {
    using Z=std::size_t;
    using U=std::uint64_t;
    Z n_;
    U mod_;
    std::vector<Z> offset_;
    std::vector<U> dp_;
    U get(Z l,Z r) const { return l==r?0:dp_[offset_[l]+r-l-1]; }
    U add(U a,U b) const { return a>=mod_-b?a-(mod_-b):a+b; }
    U sub(U a,U b) const { return a>=b?a-b:mod_-(b-a); }

public:
    template<class Seq,class Less=std::less<>>
    explicit DistinctPalindromicSubsequences(const Seq& s,U mod=1000000007,Less less={})
        : n_(s.size()),mod_(mod) {
        if (!mod_) throw std::invalid_argument("zero palindrome count modulus");
        using Token=std::ranges::range_value_t<const Seq>;
        if (n_==std::numeric_limits<Z>::max()) throw std::length_error("palindrome interval count too large");
        offset_.reserve(n_+1);
        Z end=0;
        for (Z i=0;i<n_;++i) {
            offset_.push_back(end);
            if (n_-i>dp_.max_size()-end) throw std::length_error("palindrome interval count too large");
            end+=n_-i;
        }
        dp_.resize(end);
        std::vector<Z> next(n_,n_),prev(n_,n_);
        std::map<Token,Z,Less> last(less);
        for (Z j=0;j<n_;++j) {
            auto [it,inserted]=last.try_emplace(s[j],j);
            if (!inserted) {
                prev[j]=it->second;
                next[it->second]=j;
                it->second=j;
            }
        }
        const U one=1%mod_,two=add(one,one);
        for (Z i=n_;i--;) {
            dp_[offset_[i]]=one;
            for (Z j=i+1;j<n_;++j) {
                const auto inner=get(i+1,j);
                U count;
                if (less(s[i],s[j]) || less(s[j],s[i]))
                    count=sub(add(get(i,j),get(i+1,j+1)),inner);
                else {
                    const auto l=next[i],r=prev[j];
                    const auto doubled=add(inner,inner);
                    if (l>r) count=add(doubled,two);
                    else if (l==r) count=add(doubled,one);
                    else count=sub(doubled,get(l+1,r));
                }
                dp_[offset_[i]+j-i]=count;
            }
        }
    }

    std::uint64_t count(Z l,Z r) const {
        if (l>r || r>n_) throw std::out_of_range("invalid distinct palindrome interval");
        return get(l,r);
    }
    std::uint64_t count() const { return get(0,n_); }
};

} // namespace eez::daily
