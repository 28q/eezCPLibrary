#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangeLIS.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangeLIS.hpp.html
#include "../algorithm/LongestIncreasingSubsequence.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Fixed sequence of ranks, point replacements, range LIS length.
// Each block stores an upper-triangular max-plus transition matrix.
class SmallAlphabetRangeLIS {
    static constexpr int max_symbols=32;
    using State=std::array<int,max_symbols+1>;
    int sigma_;
    LisOrder order_;
    std::size_t block_,base_,cells_;
    std::vector<int> values_,matrix_;
    std::array<std::size_t,max_symbols+1> row_{};

    static int alphabet_size(int sigma) {
        if (sigma<0 || sigma>max_symbols) throw std::invalid_argument("range LIS alphabet limit");
        return sigma;
    }
    static std::size_t block_size(std::size_t block) {
        if (!block) throw std::invalid_argument("range LIS block length");
        return block;
    }
    static std::size_t number_of_blocks(std::size_t n,std::size_t block) {
        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error("range LIS length");
        return n/block+(n%block!=0);
    }
    int rank(int x) const {
        if (x<0 || x>=sigma_) throw std::out_of_range("range LIS symbol");
        return x+1; // state 0 means no preceding element
    }
    int preceding(std::optional<int> x) const { return x?rank(*x):0; }
    int allowed(int x) const { return order_==LisOrder::strict?x-1:x; }
    int* matrix(std::size_t p) { return matrix_.data()+p*cells_; }
    const int* matrix(std::size_t p) const { return matrix_.data()+p*cells_; }
    void unit(int* m) const {
        std::fill(m,m+cells_,-1);
        for (int i=0;i<=sigma_;++i) m[row_[i]]=0;
    }
    void leaf(std::size_t b) {
        auto* m=matrix(base_+b);
        unit(m);
        const auto l=b*block_,r=l+std::min(block_,size()-l);
        for (auto k=l;k<r;++k) {
            const int x=values_[k],hi=allowed(x);
            for (int i=0;i<=hi;++i) {
                auto* row=m+row_[i];
                const int best=*std::max_element(row,row+(hi-i+1));
                if (best>=0) row[x-i]=std::max(row[x-i],best+1);
            }
        }
    }
    void pull(std::size_t p) {
        auto* out=matrix(p);
        const auto* a=matrix(2*p);
        const auto* b=matrix(2*p+1);
        std::fill(out,out+cells_,-1);
        for (int i=0;i<=sigma_;++i) {
            auto* dst=out+row_[i];
            for (int j=i;j<=sigma_;++j) {
                const int x=a[row_[i]+j-i];
                if (x<0) continue;
                const auto* src=b+row_[j];
                for (int k=j;k<=sigma_;++k) {
                    const int y=src[k-j];
                    if (y>=0) dst[k-i]=std::max(dst[k-i],x+y);
                }
            }
        }
    }
    void one(State& dp,int x) const {
        const int best=*std::max_element(dp.begin(),dp.begin()+allowed(x)+1);
        if (best>=0) dp[x]=std::max(dp[x],best+1);
    }
    void apply(State& dp,std::size_t p) const {
        State next;
        next.fill(-1);
        const auto* m=matrix(p);
        for (int i=0;i<=sigma_;++i) {
            if (dp[i]<0) continue;
            const auto* row=m+row_[i];
            for (int j=i;j<=sigma_;++j)
                if (row[j-i]>=0) next[j]=std::max(next[j],dp[i]+row[j-i]);
        }
        dp=next;
    }
public:
    SmallAlphabetRangeLIS(std::span<const int> values,int alphabet,
                          LisOrder order=LisOrder::strict,std::size_t block=32)
        :sigma_(alphabet_size(alphabet)),order_(order),block_(block_size(block)),
         base_(std::bit_ceil(std::max<std::size_t>(1,number_of_blocks(values.size(),block_)))),
         cells_(static_cast<std::size_t>((sigma_+1)*(sigma_+2)/2)),
         values_(values.begin(),values.end()) {
        if (base_>matrix_.max_size()/cells_/2) throw std::length_error("range LIS matrix storage");
        matrix_.resize(2*base_*cells_);
        for (int i=1;i<=sigma_;++i) row_[i]=row_[i-1]+sigma_-i+2;
        for (auto& v:values_) v=rank(v);
        const auto n=number_of_blocks(size(),block_);
        for (std::size_t b=0;b<n;++b) leaf(b);
        for (auto p=base_+n;p<2*base_;++p) unit(matrix(p));
        for (auto p=base_;--p;) pull(p);
    }
    std::size_t size() const { return values_.size(); }
    std::size_t matrix_entries() const { return matrix_.size(); }
    int get(std::size_t i) const { return values_.at(i)-1; }
    void set(std::size_t i,int x) {
        auto& v=values_.at(i);
        const int y=rank(x);
        if (v==y) return;
        v=y;
        const auto b=i/block_;
        leaf(b);
        for (auto p=(base_+b)/2;p;p/=2) pull(p);
    }
    int all(std::optional<int> previous=std::nullopt) const {
        const int i=preceding(previous);
        const auto* begin=matrix(1)+row_[i];
        return *std::max_element(begin,begin+(sigma_-i+1));
    }
    int query(std::size_t l,std::size_t r,std::optional<int> previous=std::nullopt) const {
        if (l>r || r>size()) throw std::out_of_range("range LIS interval");
        const int i=preceding(previous);
        State dp;
        dp.fill(-1);
        dp[i]=0;
        for (;l<r && l%block_;++l) one(dp,values_[l]);
        if (l==r) return *std::max_element(dp.begin(),dp.begin()+sigma_+1);
        auto a=base_+l/block_,b=base_+r/block_;
        std::array<std::size_t,std::numeric_limits<std::size_t>::digits> right;
        std::size_t n=0;
        for (;a<b;a/=2,b/=2) {
            if (a%2) apply(dp,a++);
            if (b%2) right[n++]=--b;
        }
        while (n) apply(dp,right[--n]);
        for (auto p=(r/block_)*block_;p<r;++p) one(dp,values_[p]);
        return *std::max_element(dp.begin(),dp.begin()+sigma_+1);
    }
};

} // namespace eez::daily
