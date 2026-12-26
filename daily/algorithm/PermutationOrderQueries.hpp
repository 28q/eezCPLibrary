// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderQueries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderQueries.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "../data-structure/WaveletMatrix.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {
struct FixedPermutationOrbitMinimum {
    std::vector<int> values;
    std::vector<std::pair<int,int>> shift_by_cycle_minimum; // (minimum index, exponent modulo cycle length)
};

// Repeatedly replace values[i] by values[p[i]], with a single exponent for all cycles.
inline FixedPermutationOrbitMinimum minimum_fixed_permutation_orbit(const std::vector<int>& p,
        const std::vector<int>& values) {
    detail::permutation(p);detail::permutation(values);
    int n=int(p.size());if(int(values.size())!=n)throw std::invalid_argument("orbit size mismatch");
    std::vector<int> spf(n+1),power(n+1,1),residue(n+1);
    for(int i=2;i<=n;++i)if(!spf[i])
        for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;
    FixedPermutationOrbitMinimum result{values,{}};std::vector<unsigned char> visited(n);
    for(int start=0;start<n;++start)if(!visited[start]) {
        std::vector<int> cycle;
        for(int i=start;!visited[i];i=p[i]){visited[i]=1;cycle.push_back(i);}
        int len=int(cycle.size()),left=len;std::vector<std::pair<int,int>> primes;
        while(left>1){int prime=spf[left],q=1;do{q*=prime;left/=prime;}while(left%prime==0);primes.emplace_back(prime,q);}
        int chosen=-1;
        for(int s=0;s<len;++s) {
            if(chosen>=0&&values[cycle[s]]>=values[cycle[chosen]])continue;
            bool ok=true;
            for(auto [prime,q]:primes) {
                int common=std::min(q,power[prime]);
                if(s%common!=residue[prime]%common){ok=false;break;}
            }
            if(ok)chosen=s;
        }
        if(chosen<0)throw std::logic_error("inconsistent cycle residues");
        for(auto [prime,q]:primes)if(q>power[prime]){power[prime]=q;residue[prime]=chosen%q;}
        for(int i=0;i<len;++i)result.values[cycle[i]]=values[cycle[(i+chosen)%len]];
        result.shift_by_cycle_minimum.emplace_back(start,chosen);
    }
    return result;
}

// Among all supplied Q, maximize the prefix with Q[P[i]]=i for each P.
inline std::vector<int> maximum_identity_composition_prefixes(const std::vector<std::vector<int>>& perms) {
    int m=detail::size(perms.size());if(!m)return {};
    int n=detail::size(perms.front().size());
    if(std::uint64_t(m)*n>100000000)throw std::length_error("composition trie entry limit");
    std::vector<std::map<int,int>> trie(1);
    for(const auto& p:perms) {
        detail::permutation(p);if(int(p.size())!=n)throw std::invalid_argument("different permutation sizes");
        std::vector<int> q(n);for(int i=0;i<n;++i)q[p[i]]=i;
        int v=0;
        // A query P must match the inverse of some input Q.
        for(int x:q) {
            auto [it,fresh]=trie[v].try_emplace(x,int(trie.size()));
            int next=it->second;
            if(fresh)trie.emplace_back();
            v=next;
        }
    }
    std::vector<int> ans(m);
    for(int i=0;i<m;++i){
        int v=0;
        for(int x:perms[i]) {auto it=trie[v].find(x);if(it==trie[v].end())break;v=it->second;++ans[i];}
    }
    return ans;
}

struct ReverseBlockReorderResult {std::vector<int> values;Interval reversed;}; // [l,r)
// Choose nonempty [l,r), concatenate suffix, reversed selected block, prefix.
inline ReverseBlockReorderResult largest_single_reversed_block_reorder(const std::vector<int>& p) {
    detail::permutation(p);int n=int(p.size());if(!n)throw std::invalid_argument("nonempty block required");
    if(n==1)return {p,{0,1}};
    int at=int(std::max_element(p.begin()+1,p.end())-p.begin());
    auto candidate=[&](int r) {
        int l=r-1;
        while(l>0&&p[l-1]>p.front())--l;
        ReverseBlockReorderResult out;out.reversed={l,r};out.values.reserve(n);
        out.values.insert(out.values.end(),p.begin()+r,p.end());
        for(int i=r;i>l;--i)out.values.push_back(p[i-1]);
        out.values.insert(out.values.end(),p.begin(),p.begin()+l);
        return out;
    };
    auto ans=candidate(at);
    if(at==n-1) {auto alt=candidate(n);if(ans.values<alt.values)ans=std::move(alt);}
    return ans;
}

// Input length N, values in [0,N). Return answer for all K=1,...,N:
// the length-(N-K+1) sliding window minima form a permutation of [0,N-K+1).
inline std::vector<bool> permutation_sliding_minimum_profile(const std::vector<int>& a) {
    int n=detail::size(a.size());std::vector<int> count(n);
    for(int x:a){if(x<0||x>=n)throw std::invalid_argument("sliding minima label range");++count[x];}
    std::vector<bool> ans(n);if(!n)return ans;
    ans[0]=std::all_of(count.begin(),count.end(),[](int x){return x==1;});
    int l=0,r=n,minimum=0;
    for(int m=1;m<n;++m) {
        while(minimum<n&&count[minimum]==0)++minimum;
        if(minimum!=m-1)break;
        ans[n-m]=true;
        if(count[minimum]!=1)break;
        if(a[l]==minimum)++l;
        else if(a[r-1]==minimum)--r;
        else break;
        --count[minimum];
    }
    return ans;
}

struct MoveToFrontRanks {std::vector<int> previous_ranks,final_order;};
inline MoveToFrontRanks move_to_front_query_ranks(int n,const std::vector<int>& queries) {
    int q=detail::size(queries.size());if(n<0||n>100000000)throw std::invalid_argument("initial length");
    FenwickTree<int> bit(std::size_t(n)+q);std::vector<int> pos(n);
    for(int i=0;i<n;++i){pos[i]=q+i;bit.add(pos[i],1);}
    MoveToFrontRanks out;out.previous_ranks.reserve(q);
    for(int x:queries) {
        if(x<0||x>=n)throw std::invalid_argument("front query label");
        out.previous_ranks.push_back(bit.prefix_sum(pos[x]));bit.add(pos[x],-1);pos[x]=--q;bit.add(pos[x],1);
    }
    out.final_order.resize(n);for(int i=0;i<n;++i)out.final_order[bit.prefix_sum(pos[i])]=i;
    return out;
}

// Every operation swaps a pair i<j exactly once. Multiplicity of equal results
// is retained in the lexicographic rank; kth returns any pair realizing it.
class RankedSingleSwapIndex {
    using U=std::uint64_t;
    std::vector<int> a_;
    WaveletMatrix<int> wm_;
    std::vector<U> improving_,worsening_;
    std::map<int,std::vector<int>> where_;
    std::optional<Swap> equal_pair_;
    U equal_=0;
public:
    explicit RankedSingleSwapIndex(std::vector<int> a):a_(std::move(a)),wm_(a_) {
        int n=detail::size(a_.size());improving_.assign(n+1,0);worsening_.assign(n+1,0);
        for(int i=0;i<n;++i) {
            where_[a_[i]].push_back(i);
            if(!equal_pair_&&where_[a_[i]].size()>1)equal_pair_=Swap{where_[a_[i]].front(),i};
            U low=wm_.count_less(i+1,n,a_[i]),eq=wm_.count(i+1,n,a_[i]);
            improving_[i+1]=improving_[i]+low;equal_+=eq;
            worsening_[i+1]=worsening_[i]+U(n-i-1)-low-eq;
        }
    }
    U size() const{return improving_.back()+equal_+worsening_.back();}
    std::optional<Swap> kth(U k) const {
        if(k>=size())return std::nullopt;
        int n=int(a_.size()),i;bool down=k<improving_.back();
        if(down)i=int(std::upper_bound(improving_.begin(),improving_.end(),k)-improving_.begin())-1;
        else {
            k-=improving_.back();if(k<equal_)return equal_pair_;
            k-=equal_; U from_end=worsening_.back()-1-k;
            i=int(std::upper_bound(worsening_.begin(),worsening_.end(),from_end)-worsening_.begin())-1;
            k-=worsening_.back()-worsening_[i+1];
        }
        if(down)k-=improving_[i];
        else k+=wm_.count_less(i+1,n,a_[i])+wm_.count(i+1,n,a_[i]);
        int v=wm_.kth(i+1,n,std::size_t(k));auto const& occ=where_.at(v);
        U offset=k-wm_.count_less(i+1,n,v);
        auto first=std::upper_bound(occ.begin(),occ.end(),i);
        int j=down?*(occ.end()-1-std::ptrdiff_t(offset)):*(first+std::ptrdiff_t(offset));
        return Swap{i,j};
    }
};

struct RangeSortStep {int l,r;bool descending;};
inline int track_value_after_range_sorts(const std::vector<int>& p,int x,const std::vector<RangeSortStep>& steps) {
    detail::permutation(p);int n=int(p.size());if(x<0||x>=n)throw std::invalid_argument("target label");
    std::map<int,int> runs;
    for(int i=0;i<n;++i) {
        int kind=(p[i]>x)?2:(p[i]==x?1:0);
        if(!i||runs.rbegin()->second!=kind)runs[i]=kind;
    }
    runs[n]=-1;
    auto split=[&](int i){auto it=runs.lower_bound(i);if(it!=runs.end()&&it->first==i)return it;
        return runs.emplace_hint(it,i,std::prev(it)->second);};
    for(auto [l,r,descending]:steps) {
        if(l<0||l>r||r>n)throw std::out_of_range("range sort");
        if(l==r)continue;
        auto right=split(r),left=split(l);std::array<int,3> count{};
        for(auto it=left;it!=right;++it)count[it->second]+=std::next(it)->first-it->first;
        runs.erase(left,right);int at=l;
        for(int j=0;j<3;++j){int kind=descending?2-j:j;if(count[kind]){runs[at]=kind;at+=count[kind];}}
    }
    for(auto [i,kind]:runs)if(kind==1)return i;
    throw std::logic_error("range sort lost target");
}

// Choose a permutation of [0,2*n-1) whose repeated simultaneous overlapping
// median-of-three reduction has the requested final singleton.
inline std::optional<std::vector<int>> construct_median_pyramid(int n,int target) {
    if(n<1||n>50000000)throw std::invalid_argument("median pyramid half-size");
    int len=2*n-1;if(target<0||target>=len)throw std::invalid_argument("median top");
    if(n==1)return std::vector<int>{0};
    if(target==0||target==len-1)return std::nullopt;
    if(n==2)return std::vector<int>{0,1,2};
    std::vector<int> p(len,-1);std::array<int,4> core;
    if(target>=2)core={target-1,target,target+1,target-2};
    else core={target+1,target,target-1,target+2};
    std::vector<unsigned char> used(len);
    for(int i=0;i<4;++i){p[n-3+i]=core[i];used[core[i]]=1;}
    int v=0;for(int& x:p)if(x<0){while(used[v])++v;x=v;used[v++]=1;}
    return p;
}
} // namespace eez::daily::arrangement
