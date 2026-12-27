// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExtendedProcesses.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExtendedProcesses.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include "PermutationWeightedCounting.hpp"
#include <bit>
#include <map>
#include <set>
#include <string>

namespace eez::daily::arrangement {
// Repeatedly rotate the currently incorrect positions clockwise by one.
// Return first time each position becomes fixed.
inline std::vector<int> fixation_times_after_unfixed_rotations(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());FenwickTree<int> bit(std::size_t(n)*2);
    for(int s=0;s<n;++s)if(p[s]<s)bit.add(p[s],1);
    std::vector<int> answer(n);
    for(int s=0;s<n;++s){
        int target=p[s]+(p[s]<s?n:0);bit.add(target,1);
        if(target!=s)answer[p[s]]=bit.prefix_sum(target+1)-bit.prefix_sum(s+1);
    }
    return answer;
}

// Given a specified order of forward/backward complete bubble sweeps, count
// inversions before all sweeps and after each one. Values must be 0 or 1.
inline std::vector<std::uint64_t> binary_inversions_after_bubble_sweeps(const std::vector<int>& a,const std::string& sweeps){
    using U=std::uint64_t;std::vector<int> height;int ones=0;
    for(int x:a){if(x==1)++ones;else if(x==0)height.push_back(ones);else throw std::invalid_argument("binary sweep values");}
    std::vector<U> pref(height.size()+1);for(std::size_t i=0;i<height.size();++i)pref[i+1]=pref[i]+height[i];
    int r=int(height.size()),f=0,l=0;std::vector<U> out{pref.back()};
    for(char c:sweeps){
        if(c=='1'){if(f<ones)++f;}
        else if(c=='0'){if(r)--r;}
        else throw std::invalid_argument("binary sweep direction");
        while(l<r&&height[l]<=f)++l;
        out.push_back(l>=r?0:pref[r]-pref[l]-U(r-l)*f);
    }
    return out;
}

// 2^B entries. A query swaps every pair of positions differing in bit k;
// return max subarray sum, allowing empty, after persistent queries.
class GlobalXorSwapMaxSubarray {
    struct Node{std::int64_t sum=0,prefix=0,suffix=0,best=0;};
    static Node merge(Node a,Node b){return {a.sum+b.sum,std::max(a.prefix,a.sum+b.prefix),std::max(b.suffix,b.sum+a.suffix),std::max({a.best,b.best,a.suffix+b.prefix})};}
    std::vector<std::int64_t> answers_;unsigned bits_;std::size_t mask_=0;
public:
    explicit GlobalXorSwapMaxSubarray(const std::vector<int>& a,int bit_limit=18):bits_(std::bit_width(a.size())?std::bit_width(a.size())-1:0){
        if(a.empty()||!std::has_single_bit(a.size())||bit_limit<0||bits_>unsigned(bit_limit)||bits_>24)throw std::invalid_argument("xor max-subarray power-of-two size/limit");
        auto solve=[&](auto&&self,std::size_t l,std::size_t r)->std::vector<Node>{
            if(r-l==1){auto x=std::int64_t(a[l]),m=std::max(std::int64_t(0),x);return {{x,m,m,m}};}
            std::size_t m=(l+r)/2;auto left=self(self,l,m),right=self(self,m,r);std::vector<Node> out(r-l);
            for(std::size_t i=0;i<m-l;++i){out[i]=merge(left[i],right[i]);out[i+m-l]=merge(right[i],left[i]);}
            return out;
        };
        auto nodes=solve(solve,0,a.size());answers_.reserve(nodes.size());for(auto x:nodes)answers_.push_back(x.best);
    }
    std::int64_t maximum_sum()const{return answers_[mask_];}
    std::int64_t flip(int k){if(k<0||unsigned(k)>=bits_)throw std::out_of_range("xor swap bit");mask_^=std::size_t(1)<<k;return maximum_sum();}
    std::int64_t maximum_for_mask(std::size_t mask)const{return answers_.at(mask);}
};

struct WholeLabelEndMove {int label;bool to_front;};
// Move ALL occurrences of one chosen value to one end per operation.
inline std::vector<WholeLabelEndMove> minimum_whole_label_end_sort_plan(const std::vector<int>& a){
    std::map<int,Swap> span;
    for(int i=0;i<int(a.size());++i){auto [it,new_entry]=span.try_emplace(a[i],i,i);(void)new_entry;it->second.second=i;}
    if(span.empty())return {};
    std::vector<int> labels;int l=0,best_l=0,best_r=1,last=-1;
    for(auto [x,interval]:span){int i=int(labels.size());labels.push_back(x);if(interval.first<=last)l=i;
        if(i+1-l>best_r-best_l){best_l=l;best_r=i+1;}last=interval.second;}
    std::vector<WholeLabelEndMove> plan;for(int i=best_l-1;i>=0;--i)plan.push_back({labels[i],true});
    for(int i=best_r;i<int(labels.size());++i)plan.push_back({labels[i],false});
    return plan;
}

// Choose any nonincreasing binary subsequence and sort it as one move. A move
// must change the sequence. Return a winning first move, nullopt if losing.
inline std::optional<std::vector<int>> binary_descending_subsequence_sort_game(const std::vector<int>& a){
    int n=detail::size(a.size()),zeros=0;for(int x:a){if(x!=0&&x!=1)throw std::invalid_argument("binary game value");zeros+=x==0;}
    std::vector<int> move;for(int i=0;i<n;++i)if(a[i]!=(i>=zeros))move.push_back(i);
    if(move.empty())return std::nullopt;
    return move;
}
} // namespace eez::daily::arrangement
