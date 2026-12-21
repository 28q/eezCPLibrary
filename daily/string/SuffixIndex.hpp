#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html

#include <algorithm>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class SuffixIndex {
    static constexpr int block=64;
    std::vector<int> sa_,rank_,lcp_;
    std::vector<std::uint64_t> masks;
    std::vector<std::vector<int>> top;

    static int checked_size(std::size_t n) {
        if(n>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("suffix index too large");
        return int(n);
    }
    int partial(int l,int r) const {
        const auto mask=masks[r] & (~std::uint64_t(0) << (l%block));
        return lcp_[r-r%block+std::countr_zero(mask)];
    }
    int range_min(int l,int r) const {
        int a=l/block,b=r/block;
        if(a==b) return partial(l,r);
        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));
        if(a+1<b) {
            int k=std::bit_width(unsigned(b-a-1))-1;
            ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});
        }
        return ans;
    }
    void build(const std::vector<int>& symbols,int alphabet) {
        const int n=int(symbols.size());
        if(!n) return;
        sa_.resize(n);
        rank_.resize(n);
        {
            std::vector<int> tmp(n),new_rank(n),count(std::max(n,alphabet));
            auto sort_by=[&](const std::vector<int>& key,int classes) {
                std::fill_n(count.begin(),classes,0);
                for(int x:tmp) ++count[key[x]];
                int sum=0;
                for(int k=0;k<classes;++k) {
                    int x=count[k]; count[k]=sum; sum+=x;
                }
                for(int x:tmp) sa_[count[key[x]]++]=x;
            };
            std::iota(tmp.begin(),tmp.end(),0);
            sort_by(symbols,alphabet);
            int classes=1;
            rank_[sa_[0]]=0;
            for(int i=1;i<n;++i) {
                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];
                rank_[sa_[i]]=classes-1;
            }
            for(int len=1;len<n && classes<n;) {
                // Sort by the second half using the previous suffix order.
                int k=0;
                for(int x=n-len;x<n;++x) tmp[k++]=x;
                for(int x:sa_) if(x>=len) tmp[k++]=x-len;
                sort_by(rank_,classes);
                auto second=[&](int x){return x<n-len ? rank_[x+len] : -1;};
                classes=1;
                new_rank[sa_[0]]=0;
                for(int i=1;i<n;++i) {
                    int x=sa_[i],y=sa_[i-1];
                    classes+=rank_[x]!=rank_[y] || second(x)!=second(y);
                    new_rank[x]=classes-1;
                }
                rank_.swap(new_rank);
                if(len>=n-len) break;
                len*=2;
            }
        }
        lcp_.resize(n-1);
        for(int i=0,k=0;i<n;++i) {
            int r=rank_[i];
            if(!r) { k=0; continue; }
            int j=sa_[r-1];
            while(k<n-i && k<n-j && symbols[i+k]==symbols[j+k]) ++k;
            lcp_[r-1]=k;
            if(k) --k;
        }

        const int m=n-1;
        masks.resize(m);
        std::vector<int> bottom;
        for(int l=0;l<m;) {
            int end=l+std::min(block,m-l);
            std::uint64_t stack=0;
            for(int i=l;i<end;++i) {
                while(stack) {
                    int j=std::bit_width(stack)-1;
                    if(lcp_[l+j]<lcp_[i]) break;
                    stack^=std::uint64_t(1)<<j;
                }
                stack|=std::uint64_t(1)<<(i-l);
                masks[i]=stack;
            }
            bottom.push_back(partial(l,end-1));
            l=end;
        }
        if(bottom.empty()) return;
        int blocks=int(bottom.size());
        top.push_back(std::move(bottom));
        for(int h=1;h<=blocks/2;h*=2) {
            const auto& prev=top.back();
            std::vector<int> row(blocks-2*h+1);
            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);
            top.push_back(std::move(row));
        }
    }
    void check_pos(int x) const {
        if(x<0 || x>size()) throw std::out_of_range("invalid suffix position");
    }

public:
    explicit SuffixIndex(std::string_view s,bool descending=false) {
        const int n=checked_size(s.size());
        std::vector<int> key(n);
        for(int i=0;i<n;++i) {
            int x=static_cast<unsigned char>(s[i]);
            key[i]=descending?255-x:x;
        }
        build(key,256);
    }
    template<std::integral I,std::size_t E>
    explicit SuffixIndex(std::span<I,E> s,bool descending=false) {
        const int n=checked_size(s.size());
        std::vector<int> ids(n), key(n);
        std::iota(ids.begin(),ids.end(),0);
        std::sort(ids.begin(),ids.end(),[&](int a,int b) {
            return descending?s[b]<s[a]:s[a]<s[b];
        });
        int classes=0;
        for(int j=0;j<n;++j) {
            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;
            key[ids[j]]=classes-1;
        }
        build(key,classes);
    }

    int size() const { return int(sa_.size()); }
    std::span<const int> suffix_array() const { return sa_; }
    std::span<const int> inverse_ranks() const { return rank_; }
    // adjacent_lcp()[i] = LCP of suffix_array()[i] and suffix_array()[i+1].
    std::span<const int> adjacent_lcp() const { return lcp_; }

    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i]; }
    int lce(int x,int y) const {
        check_pos(x); check_pos(y);
        if(x==size() || y==size()) return 0;
        if(x==y) return size()-x;
        int a=rank_[x],b=rank_[y];
        if(a>b) std::swap(a,b);
        return range_min(a,b-1);
    }
    // Return -1, 0, +1 for lexicographic comparison of [l,r) and [a,b).
    int compare(int l,int r,int a,int b) const {
        check_pos(l); check_pos(r); check_pos(a); check_pos(b);
        if(l>r || a>b) throw std::out_of_range("inverted substring range");
        int x=r-l,y=b-a;
        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);
        return rank_[l]<rank_[a]?-1:1;
    }
};

} // namespace eez::daily
