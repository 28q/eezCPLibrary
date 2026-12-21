#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LcsSingleEditSensitivity.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LcsSingleEditSensitivity.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class LcsSingleEditSensitivity {
public:
    LcsSingleEditSensitivity(std::string_view source,std::string_view target)
        : n_(source.size()) {
        const Id m=target.size();
        if (n_==std::numeric_limits<Id>::max() || m==std::numeric_limits<Id>::max() ||
            std::min(n_,m)>=std::numeric_limits<V>::max())
            throw std::length_error("LCS single-edit sensitivity length");
        symbol_.fill(none);
        for (const unsigned char c:target) if (symbol_[c]==none) symbol_[c]=alphabet_++;
        if (!alphabet_) return;

        std::vector<V> pref;
        if (n_+1>pref.max_size()/(m+1) || n_+1>insert_.max_size()/alphabet_)
            throw std::length_error("LCS single-edit sensitivity storage");
        pref.resize((n_+1)*(m+1));
        const auto f=[&](Id i,Id j)->V& {return pref[i*(m+1)+j];};
        for (Id i=0;i<n_;++i)
            for (Id j=0;j<m;++j)
                f(i+1,j+1)=std::max({f(i,j+1),f(i+1,j),V(f(i,j)+(source[i]==target[j]))});
        baseline_=f(n_,m);
        insert_.resize((n_+1)*alphabet_);
        replace_.resize(n_*alphabet_);
        erase_.resize(n_);
        std::vector<V> suffix(m+1),cur(m+1);
        for (Id i=n_+1;i-- >0;) {
            if (i<n_) {
                auto& removed=erase_[i];
                removed=f(i,m);
                for (Id j=0;j<m;++j) {
                    removed=std::max(removed,V(f(i,j)+suffix[j]));
                    auto& cell=replace_[i*alphabet_+symbol_[static_cast<unsigned char>(target[j])]];
                    cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));
                }
                for (Id j=m;j-- >0;)
                    cur[j]=std::max({suffix[j],cur[j+1],V(suffix[j+1]+(source[i]==target[j]))});
                suffix.swap(cur);
            }
            for (Id j=0;j<m;++j) {
                auto& cell=insert_[i*alphabet_+symbol_[static_cast<unsigned char>(target[j])]];
                cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));
            }
        }
    }

    std::size_t source_size() const { return n_; }
    std::uint32_t baseline() const { return baseline_; }

    std::uint32_t after_insert(std::size_t i,unsigned char c) const {
        if (i>n_) throw std::out_of_range("LCS single-edit insertion position");
        const auto k=symbol_[c];
        return k==none ? baseline_ : std::max(baseline_,insert_[i*alphabet_+k]);
    }
    std::uint32_t after_erase(std::size_t i) const {
        if (i>=n_) throw std::out_of_range("LCS single-edit deletion position");
        return alphabet_ ? erase_[i] : 0;
    }
    std::uint32_t after_replace(std::size_t i,unsigned char c) const {
        const auto skipped=after_erase(i);
        const auto k=symbol_[c];
        return k==none ? skipped : std::max(skipped,replace_[i*alphabet_+k]);
    }

private:
    using Id=std::size_t;
    using V=std::uint32_t;
    static constexpr Id none=256;
    Id n_,alphabet_=0;
    V baseline_=0;
    std::array<Id,256> symbol_{};
    std::vector<V> insert_,replace_,erase_;
};

} // namespace eez::daily
