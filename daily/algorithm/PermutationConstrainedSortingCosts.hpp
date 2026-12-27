// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedSortingCosts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedSortingCosts.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"

namespace eez::daily::arrangement {
// K markers may be inserted anywhere. Only items adjacent to a marker can
// be removed and reinserted anywhere. Return min moved items for K=1..N.
inline std::vector<int> minimum_marker_guarded_relocation_counts(const std::vector<int>& p,int limit=2000){
    detail::permutation(p);int n=int(p.size());if(n>limit||n>4000)throw std::length_error("marker relocation quadratic limit");
    if(!n)return {};
    // One max-Fenwick per number of moved runs. Insert end j only when j<=i-2.
    std::vector<int> bit(std::size_t(n+1)*(n+1)),before(n+1,-1),previous(n+1,-1),cur(n+1,-1),best(n+1,-1);
    auto update=[&](int g,int value,int length){for(int i=value+1;i<=n;i+=i&-i){auto& x=bit[std::size_t(g)*(n+1)+i];x=std::max(x,length);}};
    auto query=[&](int g,int value){int ans=0;for(int i=value;i>0;i-=i&-i)ans=std::max(ans,bit[std::size_t(g)*(n+1)+i]);return ans;};
    best[1]=0;
    for(int i=0;i<n;++i){
        if(i>=2)for(int g=0;g<=n;++g)if(before[g]>0)update(g,p[i-2],before[g]);
        std::fill(cur.begin(),cur.end(),-1);cur[i>0]=1;
        for(int g=0;g<=n;++g){
            if(i>0&&p[i-1]<p[i]&&previous[g]>0)cur[g]=std::max(cur[g],previous[g]+1);
            if(g>0){int x=query(g-1,p[i]);if(x)cur[g]=std::max(cur[g],x+1);}
            if(cur[g]>=0&&g+(i+1<n)<=n)best[g+(i+1<n)]=std::max(best[g+(i+1<n)],cur[g]);
        }
        before.swap(previous);previous.swap(cur);
    }
    for(int i=1;i<=n;++i)best[i]=std::max(best[i],best[i-1]);
    std::vector<int> out(n);for(int i=1;i<=n;++i)out[i-1]=n-best[i];return out;
}

struct WeightedPermutationSeparationResult{std::uint64_t cost;int cut,small_labels;};
// Initially split into nonempty left/right consecutive sections. Then move
// individual elements across the split at specified costs, minimizing cost
// of all left labels less than all right labels (either final side may be empty).
inline WeightedPermutationSeparationResult minimum_weighted_permutation_separation(const std::vector<int>& p,const std::vector<std::uint32_t>& weight){
    using I=std::int64_t;detail::permutation(p);int n=int(p.size());if(n<2||int(weight.size())!=n)throw std::invalid_argument("weighted separation dimensions");
    using Node=std::pair<I,int>;std::vector<Node> tree(std::size_t(n)*4);std::vector<I> lazy(tree.size());
    std::vector<I> prefix(n);for(int i=1;i<n;++i)prefix[i]=prefix[i-1]+weight[i-1];
    auto build=[&](auto&&self,int v,int l,int r)->void{if(r-l==1){tree[v]={prefix[l],l};return;}int m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);tree[v]=std::min(tree[2*v],tree[2*v+1]);};
    auto add=[&](auto&&self,int v,int l,int r,int a,int b,I d)->void{
        if(a>=r||b<=l)return;
        if(a<=l&&r<=b){tree[v].first+=d;lazy[v]+=d;return;}
        int m=(l+r)/2;self(self,2*v,l,m,a,b,d);self(self,2*v+1,m,r,a,b,d);tree[v]=std::min(tree[2*v],tree[2*v+1]);tree[v].first+=lazy[v];
    };
    build(build,1,1,n);WeightedPermutationSeparationResult out{std::uint64_t(tree[1].first),tree[1].second,0};
    auto pos=move_detail::inverse(p);for(int k=1;k<=n;++k){int i=pos[k-1];add(add,1,1,n,1,i+1,weight[i]);add(add,1,1,n,i+1,n,-I(weight[i]));
        if(std::uint64_t(tree[1].first)<out.cost)out={std::uint64_t(tree[1].first),tree[1].second,k};}
    return out;
}

struct QuadraticEndSortResult{std::uint64_t cost;int prefix_length,suffix_length;bool prefix_first;};
// At most one prefix sort and one suffix sort, chosen lengths may overlap.
// A length L sort costs L^2.
inline QuadraticEndSortResult minimum_quadratic_prefix_suffix_sort(const std::vector<int>& a){
    using U=std::uint64_t;int n=detail::size(a.size());std::vector<int> order(n),rank(n);std::iota(order.begin(),order.end(),0);
    std::stable_sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});for(int i=0;i<n;++i)rank[order[i]]=i;
    auto solve=[&](const std::vector<int>& p,bool prefix_first){
        std::vector<unsigned char> used(n);std::vector<int> next_wrong(n+1,n);for(int i=n-1;i>=0;--i)next_wrong[i]=p[i]==i?next_wrong[i+1]:i;
        int mex=0;QuadraticEndSortResult best{std::numeric_limits<U>::max(),0,0,prefix_first};
        for(int len=0;len<=n;++len){
            if(len){used[p[len-1]]=1;while(mex<n&&used[mex])++mex;}
            int s=mex==len?next_wrong[len]:mex,other=n-s;U cost=U(len)*len+U(other)*other;
            if(cost<best.cost){best.cost=cost;best.prefix_length=prefix_first?len:other;best.suffix_length=prefix_first?other:len;}
        }
        return best;
    };
    auto x=solve(rank,true);std::reverse(rank.begin(),rank.end());for(int& v:rank)v=n-1-v;auto y=solve(rank,false);return x.cost<=y.cost?x:y;
}
} // namespace eez::daily::arrangement
