#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicSubsequenceCount.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DynamicSubsequenceCount.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

class DynamicSubsequenceCount {
public:
    static constexpr std::size_t max_pattern_size = 64;

    DynamicSubsequenceCount(std::string_view text,std::string_view pattern,std::uint32_t mod)
        : n_(text.size()), mod_(mod) {
        if (!mod_) throw std::invalid_argument("dynamic subsequence count modulus is zero");
        if (pattern.size()>max_pattern_size) throw std::length_error("dynamic subsequence pattern too long");
        pattern_=pattern;
        if (!n_ || pattern_.empty() || mod_==1) return;
        for (Id i=0;i<pattern_.size();++i) {
            offset_[i]=cells_;
            cells_+=pattern_.size()-i;
        }
        while (base_<n_) {
            if (base_>std::numeric_limits<Id>::max()/2)
                throw std::length_error("dynamic subsequence count text too long");
            base_*=2;
        }
        if (cells_>tree_.max_size()/2/base_)
            throw std::length_error("dynamic subsequence count matrix storage too large");
        tree_.resize(2*base_*cells_);
        for (Id i=0;i<n_;++i) set_leaf(i,text[i]);
        for (Id v=base_; v-- > 1;) rebuild(v);
    }

    std::size_t size() const { return n_; }
    std::size_t pattern_size() const { return pattern_.size(); }

    void set(std::size_t pos,char symbol) {
        if (pos>=n_) throw std::out_of_range("dynamic subsequence text update");
        if (tree_.empty()) return;
        set_leaf(pos,symbol);
        for (Id v=(base_+pos)/2;v;v/=2) rebuild(v);
    }

    std::uint32_t count(std::size_t l,std::size_t r) const { return count(l,r,0,pattern_size()); }
    std::uint32_t count(std::size_t l,std::size_t r,std::size_t pl,std::size_t pr) const {
        if (l>r || r>n_ || pl>pr || pr>pattern_size())
            throw std::out_of_range("dynamic subsequence count range");
        if (pl==pr) return 1U%mod_;
        if (l==r || tree_.empty() || r-l<pr-pl) return 0;
        if (!l && r==n_) return value(1,pl,pr);
        // Apply only one row to each segment, in left-to-right order.
        std::array<V,max_pattern_size+1> dp{};
        dp[0]=1;
        const auto apply=[&](Id v) {
            for (Id j=pr;j>pl;--j) {
                V sum=dp[j-pl];
                for (Id i=pl;i<j;++i) sum=add_product(sum,dp[i-pl],value(v,i,j));
                dp[j-pl]=sum;
            }
        };
        std::array<Id,std::numeric_limits<Id>::digits> right;
        Id used=0;
        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {
            if (l&1) apply(l++);
            if (r&1) right[used++]=--r;
        }
        while (used) apply(right[--used]);
        return dp[pr-pl];
    }

private:
    using Id=std::size_t;
    using V=std::uint32_t;
    Id n_,base_=1,cells_=0;
    V mod_;
    std::string pattern_;
    std::array<Id,max_pattern_size> offset_{};
    std::vector<V> tree_;

    Id index(Id v,Id i,Id j) const { return v*cells_+offset_[i]+(j-i-1); }
    V value(Id v,Id i,Id j) const { return tree_[index(v,i,j)]; }
    V add_product(V x,V a,V b) const { return (std::uint64_t(a)*b+x)%mod_; }

    void set_leaf(Id pos,char symbol) {
        const Id v=base_+pos;
        std::fill_n(tree_.data()+v*cells_,cells_,V(0));
        for (Id i=0;i<pattern_.size();++i)
            if (pattern_[i]==symbol) tree_[index(v,i,i+1)]=1;
    }
    void rebuild(Id v) {
        for (Id i=0;i<pattern_.size();++i)
            for (Id j=i+1;j<=pattern_.size();++j) {
                V sum=(std::uint64_t(value(2*v,i,j))+value(2*v+1,i,j))%mod_;
                for (Id k=i+1;k<j;++k) sum=add_product(sum,value(2*v,i,k),value(2*v+1,k,j));
                tree_[index(v,i,j)]=sum;
            }
    }
};

} // namespace eez::daily
