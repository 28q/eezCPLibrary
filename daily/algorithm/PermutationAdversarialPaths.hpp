// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdversarialPaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdversarialPaths.hpp
#pragma once
#include "PermutationAdvancedProcessQueries.hpp"
#include <queue>

namespace eez::daily::arrangement {
struct TimedPermutationRewardResult {std::uint64_t reward;std::vector<int> event_indices;};
// Start at identity, at most one adjacent swap per time. A reward is gained
// when the specified permutation of that time is visited.
inline TimedPermutationRewardResult maximum_timed_permutation_rewards(
        const std::vector<std::vector<int>>& targets,const std::vector<std::uint32_t>& rewards,int length){
    using U=std::uint64_t;
    int n=detail::size(targets.size());if(int(rewards.size())!=n||length<0||length>30)throw std::invalid_argument("timed permutation dimensions");
    std::vector<std::vector<int>> inverse(n);
    for(int i=0;i<n;++i){if(int(targets[i].size())!=length)throw std::invalid_argument("timed target length");detail::permutation(targets[i]);inverse[i]=move_detail::inverse(targets[i]);}
    int diameter=length*(length-1)/2;std::vector<int> identity(length);std::iota(identity.begin(),identity.end(),0);
    auto distance=[&](int i,int j){
        int d=0;const auto& a=i<0?identity:targets[i];const auto& b=inverse[j];
        for(int l=0;l<length;++l)for(int r=l+1;r<length;++r)d+=b[a[l]]>b[a[r]];
        return d;
    };
    std::vector<U> dp(n);std::vector<int> parent(n,-2);int old=-1,best=-1;
    auto maximize=[&](int& i,int j){if(j>=0&&parent[j]!=-2&&(i<0||dp[j]>dp[i]))i=j;};
    int horizon=std::max(1,diameter);
    for(int i=0;i<n;++i){
        maximize(old,i-horizon);int p=old;
        for(int j=std::max(0,i-horizon+1);j<i;++j)if(parent[j]!=-2&&distance(j,i)<=i-j)maximize(p,j);
        if(p>=0){dp[i]=dp[p]+rewards[i];parent[i]=p;}
        else if(distance(-1,i)<=i+1){dp[i]=rewards[i];parent[i]=-1;}
        maximize(best,i);
    }
    TimedPermutationRewardResult out{best<0?U(0):dp[best],{}};
    for(int i=best;i>=0;i=parent[i])out.event_indices.push_back(i);
    std::reverse(out.event_indices.begin(),out.event_indices.end());return out;
}

// First player chooses any arrangement, second swaps coprime adjacent items
// freely to lexicographically maximize. Return the minimax final order.
inline std::vector<int> minimax_coprime_neighbor_swap_order(std::vector<int> a,int limit=2000){
    int n=detail::size(a.size());if(n>limit)throw std::length_error("coprime minimax quadratic limit");
    for(int x:a)if(x<=0)throw std::invalid_argument("positive coprime labels");
    std::sort(a.begin(),a.end());std::vector<std::vector<int>> graph(n);
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(std::gcd(a[i],a[j])!=1){graph[i].push_back(j);graph[j].push_back(i);}
    std::vector<int> rank(n,-1);int time=0;std::vector<Swap> stack;
    for(int i=0;i<n;++i)if(rank[i]<0){rank[i]=time++;stack.emplace_back(i,0);
        while(!stack.empty()){auto& [u,next]=stack.back();if(next==int(graph[u].size())){stack.pop_back();continue;}
            int v=graph[u][next++];if(rank[v]<0){rank[v]=time++;stack.emplace_back(v,0);}}
    }
    std::vector<int> indeg(n);for(int u=0;u<n;++u)for(int v:graph[u])indeg[u]+=rank[v]<rank[u];
    std::priority_queue<int> ready;for(int i=0;i<n;++i)if(!indeg[i])ready.push(i);
    std::vector<int> out;while(!ready.empty()){int u=ready.top();ready.pop();out.push_back(a[u]);for(int v:graph[u])if(rank[u]<rank[v]&&!--indeg[v])ready.push(v);}
    return out;
}

// Pop either end of A and insert at either end of B. Maximize the length of a
// strictly increasing B starting empty; A may contain repeat values.
inline int max_increasing_two_deque_transfers(const std::vector<int>& a){
    int n=detail::size(a.size());if(!n)return 0;
    std::vector<int> y(a.rbegin(),a.rend()),ymin{y[0]},ymax{y[0]};
    int p=1;for(;p<n;++p){if(y[p]>=ymin.back()&&y[p]<=ymax.back())break;ymin.push_back(std::min(ymin.back(),y[p]));ymax.push_back(std::max(ymax.back(),y[p]));}
    // y[0..p) can be emitted on its own. Each later term is a new min or max.
    std::vector<int> nextlo(p+1,p),nexthi(p+1,p);
    for(int i=p-1;i>=1;--i){nextlo[i]=y[i]<y[0]?i:nextlo[i+1];nexthi[i]=y[i]>y[0]?i:nexthi[i+1];}
    auto count_smaller=[&](int x){return int(std::lower_bound(ymax.begin(),ymax.end(),x)-ymax.begin());};
    auto count_greater=[&](int x){return int(std::lower_bound(ymin.begin(),ymin.end(),x,std::greater<int>())-ymin.begin());};
    int b=p,best=b,lo=0,hi=0;
    for(int i=0;i<n;++i){
        int x=a[i],s=0,target=std::min(b,n-i-1);
        if(!i){s=std::min(target,std::max(count_smaller(x),count_greater(x)));lo=hi=x;}
        else if(x<lo){s=std::min(target,count_greater(x));lo=x;}
        else if(x>hi){s=std::min(target,count_smaller(x));hi=x;}
        else break;
        b=s;
        if(!b&&target&&(y[0]<lo||y[0]>hi))b=1;
        if(b){
            int minv=std::min(lo,ymin[b-1]),maxv=std::max(hi,ymax[b-1]);
            int r=target,l=nextlo[b],h=nexthi[b];
            if(l<p&&y[l]>=minv)r=std::min(r,l);
            if(h<p&&y[h]<=maxv)r=std::min(r,h);
            b=r;
        }
        best=std::max(best,i+1+b);
    }
    return best;
}

// For k=1..N minimize the count of violated conditions:
// # prior values larger than P[i] >= threshold[i], with LIS(P)>=k.
inline std::vector<int> minimum_lis_cost_with_inversion_thresholds(std::vector<int> threshold){
    int n=detail::size(threshold.size());int cost=0;
    for(int i=0;i<n;++i){if(threshold[i]<0||threshold[i]>i)throw std::invalid_argument("inversion threshold bound");cost+=threshold[i]>0;}
    std::vector<int> ans(n+1,n);std::set<int> remaining;for(int i=1;i<=n;++i)remaining.insert(i);
    ans[n]=cost;std::sort(threshold.begin(),threshold.end());
    for(int a:threshold)if(a>0){--cost;auto it=remaining.upper_bound(a);if(it!=remaining.begin())remaining.erase(std::prev(it));ans[remaining.size()]=std::min(ans[remaining.size()],cost);}
    for(int i=n-1;i>=1;--i)ans[i]=std::min(ans[i],ans[i+1]);
    return {ans.begin()+1,ans.end()};
}
} // namespace eez::daily::arrangement
