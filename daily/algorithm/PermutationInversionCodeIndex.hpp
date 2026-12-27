// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionCodeIndex.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionCodeIndex.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include <array>
#include <map>
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
namespace eez::daily::arrangement {
// code[i] = # greater values before position i. Dynamic point changes.
class OnlineInversionCodePermutation {
    int n_,b_;std::vector<int> code_,bit_;std::vector<std::vector<int>> skip_;
    void add(int p,int d){for(;p<=n_;p+=p&-p)bit_[p]+=d;}
    int kth_available(int k)const{
        int i=0;
        for(unsigned s=std::bit_floor(unsigned(n_));s;s>>=1){
            int j=i+int(s);if(j<=n_&&int(s)-bit_[j]<k){k-=int(s)-bit_[j];i=j;}
        }
        return i+1;
    }
    void rebuild(int t){
        auto& v=skip_[t];v.clear();int l=t*b_,r=std::min(n_,l+b_);
        for(int j=r-1;j>=l;--j){int rank=j+1-code_[j];int h=kth_available(rank);v.push_back(h);add(h,1);}
        for(int h:v)add(h,-1);
        std::sort(v.begin(),v.end());for(int i=0;i<int(v.size());++i)v[i]-=i;
    }
public:
    explicit OnlineInversionCodePermutation(std::vector<int> code,int block_size=0)
        :n_(detail::size(code.size())),b_(block_size?block_size:std::max(1,int(std::sqrt(n_)))),code_(std::move(code)),bit_(n_+1){
        if(b_<1||b_>std::max(n_,1))throw std::invalid_argument("inversion code block size");
        for(int i=0;i<n_;++i)if(code_[i]<0||code_[i]>i)throw std::invalid_argument("inversion code digit");
        skip_.resize((n_+b_-1)/b_);for(int t=0;t<int(skip_.size());++t)rebuild(t);
    }
    void set(int i,int x){if(i<0||i>=n_||x<0||x>i)throw std::out_of_range("inversion code edit");code_[i]=x;rebuild(i/b_);}
    int at(int i)const{
        if(i<0||i>=n_)throw std::out_of_range("inversion code index");
        int rank=i+1-code_[i],t=i/b_,r=std::min(n_,(t+1)*b_);
        for(int j=i+1;j<r;++j)if(j+1-code_[j]<=rank)++rank;
        for(++t;t<int(skip_.size());++t)rank+=int(std::upper_bound(skip_[t].begin(),skip_[t].end(),rank)-skip_[t].begin());
        return rank-1;
    }
};
// Positive array. Count subarrays consisting exactly of 1..length.
inline std::uint64_t count_standard_permutation_subarrays(const std::vector<int>& a){
    int n=detail::size(a.size());std::vector<int> last(n+1,-1),distinct(n),mx(n);int l=0;
    for(int i=0;i<n;++i){
        if(a[i]<=0)throw std::invalid_argument("positive standard permutation values");
        if(a[i]<=n){l=std::max(l,last[a[i]]+1);last[a[i]]=i;}else l=i+1;
        distinct[i]=l;
    }
    auto solve=[&](auto&& self,int lo,int hi)->std::uint64_t {
        if(hi-lo<=1)return hi>lo&&a[lo]==1;
        int mid=(lo+hi)/2;
        auto ans=self(self,lo,mid)+self(self,mid,hi);
        mx[mid-1]=a[mid-1];for(int i=mid-2;i>=lo;--i)mx[i]=std::max(mx[i+1],a[i]);
        mx[mid]=a[mid];for(int i=mid+1;i<hi;++i)mx[i]=std::max(mx[i-1],a[i]);
        for(int i=lo;i<mid;++i){auto j=std::int64_t(i)+mx[i]-1;if(j>=mid&&j<hi&&mx[j]<=mx[i]&&distinct[j]<=i)++ans;}
        for(int j=mid;j<hi;++j){auto i=std::int64_t(j)-mx[j]+1;if(i>=lo&&i<mid&&mx[i]<mx[j]&&distinct[j]<=i)++ans;}
        return ans;
    };
    return solve(solve,0,n);
}
// Value 1..N endpoint sum equals segment maximum; input is a 0-based permutation.
inline std::uint64_t count_endpoint_sum_maximum_segments(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());std::vector<int> pos(n),left(n,-1),right(n,-1),stack;
    for(int i=0;i<n;++i){pos[p[i]]=i;int prev=-1;while(!stack.empty()&&p[stack.back()]<p[i]){prev=stack.back();stack.pop_back();}
        if(!stack.empty())right[stack.back()]=i;
        left[i]=prev;stack.push_back(i);
    }
    if(!n)return 0;
    std::vector<std::array<int,3>> todo{ {stack.front(),0,n} };std::uint64_t ans=0;
    while(!todo.empty()){auto [root,l,r]=todo.back();todo.pop_back();
        if(root-l<r-1-root){for(int i=l;i<root;++i){int x=p[root]-p[i]-1;if(x>=0&&pos[x]>root&&pos[x]<r)++ans;}}
        else{for(int i=root+1;i<r;++i){int x=p[root]-p[i]-1;if(x>=0&&pos[x]>=l&&pos[x]<root)++ans;}}
        if(left[root]>=0)todo.push_back({left[root],l,root});
        if(right[root]>=0)todo.push_back({right[root],root+1,r});
    }
    return ans;
}
// Swap every inversion position-pair of the original input exactly once.
inline std::vector<Swap> sort_by_all_original_inversion_swaps(const std::vector<int>& a,
        std::uint64_t max_output=10000000){
    int n=detail::size(a.size());std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
    std::stable_sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});
    std::set<int> used;std::vector<Swap> out;
    for(int i:order){auto end=used.upper_bound(i);for(auto it=used.end();it!=end;){
        --it;if(out.size()>=max_output)throw std::length_error("inversion swap output cap");out.emplace_back(i,*it);
    }used.insert(i);}
    return out;
}
inline std::uint64_t minimum_different_color_adjacent_sort_cost(const std::vector<int>& value,const std::vector<int>& color){
    if(value.size()!=color.size())throw std::invalid_argument("color size mismatch");
    std::map<int,std::vector<int>> group;for(std::size_t i=0;i<value.size();++i)group[color[i]].push_back(value[i]);
    auto ans=eez::daily::inversion_count(value);for(auto& [c,v]:group){(void)c;ans-=eez::daily::inversion_count(v);}return ans;
}
}
