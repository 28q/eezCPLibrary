// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalReconstructions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalReconstructions.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include <map>
#include <set>

namespace eez::daily::arrangement {
// Restore a permutation of 0..2M-1 from extrema of disjoint adjacent pairs.
// minimum=true for prescribed minima, false for prescribed maxima.
inline std::optional<std::vector<int>> least_permutation_from_disjoint_pair_extrema(const std::vector<int>& b,bool minimum){
    int m=detail::size(b.size());if(m>50000000)throw std::length_error("pair extrema length");int n=2*m;
    std::vector<unsigned char> used(n);for(int x:b){if(x<0||x>=n||used[x])return std::nullopt;used[x]=1;}
    std::set<int> free;for(int i=0;i<n;++i)if(!used[i])free.insert(i);
    std::vector<int> p(n);
    for(int t=0;t<m;++t){int i=minimum?t:m-1-t,x=b[i];if(minimum){auto it=free.upper_bound(x);if(it==free.end())return std::nullopt;p[2*i]=x;p[2*i+1]=*it;free.erase(it);}
        else {auto it=free.lower_bound(x);if(it==free.begin())return std::nullopt;--it;p[2*i]=*it;p[2*i+1]=x;free.erase(it);}}
    return p;
}

// All adjacent absolute differences in [2,4].
inline std::optional<std::vector<int>> permutation_with_neighbor_gaps_two_to_four(int n){
    if(n<=0||n>100000000)throw std::invalid_argument("neighbor gap length");
    if(n==1)return std::vector<int>{0};
    if(n<4)return std::nullopt;
    if(n==4)return std::vector<int>{1,3,0,2};
    std::vector<int> p;for(int i=n-(n&1);i>=2;i-=2)p.push_back(i-1);
    p.insert(p.end(),{4,0,2});for(int i=7;i<=n;i+=2)p.push_back(i-1);return p;
}

// All split positions giving a nonempty 0..L-1 and a nonempty 0..R-1 permutation.
inline std::vector<int> split_into_two_standard_permutations(const std::vector<int>& a){
    int n=detail::size(a.size());std::vector<unsigned char> good(n+1),used(n);int maximum=-1;
    for(int i=0;i<n;++i){int x=a[i];if(x<0||x>=n||used[x])break;used[x]=1;maximum=std::max(maximum,x);good[i+1]=maximum==i;}
    std::fill(used.begin(),used.end(),0);maximum=-1;std::vector<int> out;
    for(int i=n-1;i>=1;--i){int x=a[i];if(x<0||x>=n||used[x])break;used[x]=1;maximum=std::max(maximum,x);if(good[i]&&maximum==n-i-1)out.push_back(i);}
    std::reverse(out.begin(),out.end());return out;
}

struct OppositeThresholdPointerResult{int threshold;std::vector<int> permutation;};
// Labels 1..N. For each x, parent[x-1] is the last preceding label on
// the opposite side of x<=threshold. Sentinel 0 means no earlier low;
// sentinel N+1 means no earlier high.
inline std::optional<OppositeThresholdPointerResult> permutation_from_last_opposite_pointers(const std::vector<int>& parent){
    int n=detail::size(parent.size()),lo=0,hi=n;std::vector<std::vector<int>> children(n+2);
    for(int x=1;x<=n;++x){int y=parent[x-1];if(y<0||y>n+1||x==y)return std::nullopt;lo=std::max(lo,std::min(x,y));hi=std::min(hi,std::max(x,y)-1);children[y].push_back(x);}
    if(lo>hi||(!children[0].empty()&&!children[n+1].empty()))return std::nullopt;
    OppositeThresholdPointerResult out{lo,{}};int v=children[0].empty()?n+1:0;
    for(int steps=0;steps<=n&&!children[v].empty();++steps){
        int tail=-1;
        for(int x:children[v])if(!children[x].empty()){if(tail>=0)return std::nullopt;tail=x;}else out.permutation.push_back(x);
        if(tail<0)break;
        out.permutation.push_back(tail);v=tail;
        if(out.permutation.size()>unsigned(n))return std::nullopt;
    }
    if(int(out.permutation.size())!=n)return std::nullopt;
    int last_low=0,last_high=n+1;for(int x:out.permutation){if(x<=out.threshold){if(parent[x-1]!=last_high)return std::nullopt;last_low=x;}else {if(parent[x-1]!=last_low)return std::nullopt;last_high=x;}}
    return out;
}

// Construct permutation of 0..N-1 with exactly K contiguous subarrays
// containing at least one inversion. N small (default 100).
inline std::optional<std::vector<int>> permutation_with_inverted_subarray_count(int n,int k,int limit=100){
    if(n<0||n>limit||n>300||k<0)throw std::invalid_argument("inverted-subarray construction bounds");
    int total=n*(n-1)/2;if(k>total)return std::nullopt;int target=total-k;
    std::vector<int> dp(target+1,n+1),chosen(target+1);dp[0]=0;
    for(int s=1;s<=target;++s)for(int len=2;len<=n&&len*(len-1)/2<=s;++len){
        int t=len*(len-1)/2;if(dp[s-t]+len<dp[s]){dp[s]=dp[s-t]+len;chosen[s]=len;}}
    if(dp[target]>n)return std::nullopt;
    std::vector<int> lengths;for(int s=target;s;){int len=chosen[s];lengths.push_back(len);s-=len*(len-1)/2;}
    lengths.resize(lengths.size()+n-dp[target],1);
    std::vector<int> p;int high=n;for(int len:lengths){for(int x=high-len;x<high;++x)p.push_back(x);high-=len;}
    return p;
}

// Start with one unknown permutation and repeatedly split one segment into
// two consecutive nonempty segments, recording the two maxima. Count distinct
// original permutations consistent with a specified split record.
inline std::uint32_t count_permutations_from_split_maxima_history(int n,const std::vector<Swap>& splits){
    using namespace counting_detail;constexpr M mod=998244353;
    if(n<0||n>100000000)throw std::invalid_argument("split maxima length");
    if(!n)return splits.empty()?1:0;
    std::vector<unsigned char> used(n);std::vector<int> prev(n,-1),next(n,-1);used[n-1]=1;int head=n-1;
    for(auto [l,r]:splits){
        if(l<0||l>=n||r<0||r>=n||l==r)return 0;
        int old=std::max(l,r),fresh=std::min(l,r);
        if(!used[old]||used[fresh])return 0;
        used[fresh]=1;
        if(l==old){int v=next[old];prev[fresh]=old;next[fresh]=v;next[old]=fresh;if(v>=0)prev[v]=fresh;}
        else{int v=prev[old];prev[fresh]=v;next[fresh]=old;prev[old]=fresh;if(v>=0)next[v]=fresh;else head=fresh;}
    }
    std::vector<int> gaps(n);++gaps[head];
    for(int i=head;i>=0;i=next[i]){if(next[i]>=0)++gaps[std::max(i,next[i])];else ++gaps[i];}
    int slots=0;M count=1;
    for(int x=n-1;x>=0;--x){if(!used[x]){count=mul(count,slots,mod);++slots;}slots+=gaps[x];}
    return count;
}

// Height permutation p[0..N) (0-based); every row has p[i]+1 identical
// colors. Gravity preserves each column's top-to-bottom order. Count all
// pairs of height permutation and row colors giving exactly the same columns.
inline std::uint32_t count_colored_gravity_preimages(const std::vector<int>& p,const std::vector<int>& color){
    using namespace counting_detail;constexpr M mod=998244353;detail::permutation(p);int n=int(p.size());if(int(color.size())!=n)throw std::invalid_argument("gravity colors length");
    struct Run {int count=0,prefix=0,suffix=0,first=0,last=0;};
    auto merge=[](Run a,Run b){
        if(!a.count)return b;
        if(!b.count)return a;
        Run r{a.count+b.count,a.prefix,b.suffix,a.first,b.last};
        if(a.last==b.first){
            if(a.prefix==a.count)r.prefix+=b.prefix;
            if(b.suffix==b.count)r.suffix+=a.suffix;
        }
        return r;
    };
    std::size_t base=std::bit_ceil(std::max(std::size_t(1),p.size()));
    std::vector<Run> tree(base*2);
    auto query=[&](std::size_t l,std::size_t r){
        Run a,b;for(l+=base,r+=base;l<r;l/=2,r/=2){if(l&1)a=merge(a,tree[l++]);if(r&1)b=merge(tree[--r],b);}return merge(a,b);
    };
    auto pos=move_detail::inverse(p);M ans=1;
    for(int h=n-1;h>=0;--h){
        int i=pos[h],c=color[i];auto a=query(0,i),b=query(i+1,n);
        int ways=1+(a.count&&a.last==c?a.suffix:0)+(b.count&&b.first==c?b.prefix:0);
        ans=mul(ans,ways,mod);std::size_t v=base+i;tree[v]={1,1,1,c,c};
        for(v/=2;v;v/=2)tree[v]=merge(tree[2*v],tree[2*v+1]);
    }
    return ans;
}
} // namespace eez::daily::arrangement
