// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedOrderOptimization.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedOrderOptimization.hpp
#pragma once
#include "PermutationOrderExpectation.hpp"
#include <bit>
#include <cmath>
namespace eez::daily::arrangement {
inline std::uint32_t count_derangement_completions(const std::vector<int>& a){
    using namespace counting_detail;constexpr M p=1000000007;int n=detail::size(a.size());if(n>3000000)throw std::length_error("derangement size");
    std::vector<char> seen(n);int k=0,c=0;for(int i=0;i<n;++i)if(a[i]==-1)++k;else{int x=a[i];if(x<0||x>=n||seen[x]||x==i)return 0;seen[x]=1;}
    for(int i=0;i<n;++i)if(a[i]==-1&&!seen[i])++c;
    expectation_detail::PrimeBinomial b(k,p);M ans=0;for(int j=0;j<=c;++j){M z=mul(b.choose(c,j),b.fac[k-j],p);ans=j&1?sub(ans,z,p):add(ans,z,p);}return ans;
}
inline std::vector<int> longest_common_subsequence_many_permutations(const std::vector<std::vector<int>>& p){
    if(p.empty())return {};
    int n=detail::size(p[0].size());if(n>6000)throw std::length_error("multiple permutations quadratic limit");
    std::vector<std::vector<int>> pos;
    for(auto& a:p){detail::permutation(a);if(a.size()!=p[0].size())throw std::invalid_argument("common permutation size");pos.emplace_back(n);for(int i=0;i<n;++i)pos.back()[a[i]]=i;}
    std::vector<int> dp(n,1),prev(n,-1);int best=-1;
    for(int i=0;i<n;++i){int x=p[0][i];for(int j=0;j<i;++j){int y=p[0][j];if(dp[j]+1<=dp[i])continue;bool ok=true;for(auto& a:pos)if(a[y]>a[x]){ok=false;break;}if(ok){dp[i]=dp[j]+1;prev[i]=j;}}if(best<0||dp[i]>dp[best])best=i;}
    std::vector<int> out;for(int i=best;i>=0;i=prev[i])out.push_back(p[0][i]);std::reverse(out.begin(),out.end());return out;
}
// Uniform independent nonempty interval reversals. Uses a certified
// uniform-limit bound only when absolute error is <1e-12.
inline long double expected_inversions_after_random_interval_reversals(const std::vector<int>& p,std::uint64_t steps,
        std::uint64_t work_limit=200000000){
    detail::permutation(p);int n=int(p.size());if(n>100)throw std::invalid_argument("reversal expectation size");
    int m=n*(n-1)/2,T=n*(n+1)/2;
    if(!m)return 0;
    if(steps&&std::log(static_cast<long double>(m)/2)-2*static_cast<long double>(steps)/T < std::log(1e-12L))return static_cast<long double>(m)/2;
    if(steps&&std::uint64_t(m)*T>work_limit/steps)throw std::length_error("reversal expectation work limit");
    std::vector<std::pair<int,int>> pairs;std::vector<std::vector<int>> id(n,std::vector<int>(n));
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){id[i][j]=int(pairs.size());pairs.emplace_back(i,j);}
    std::vector<std::vector<std::pair<int,int>>> edges(m);std::vector<long double>d(m),next(m);
    for(int k=0;k<m;++k){auto[i,j]=pairs[k];d[k]=p[i]>p[j]?1:-1;std::vector<int> count(m);
        for(int l=0;l<n;++l)for(int r=l;r<n;++r){int x=i,y=j;if(l<=i&&i<=r)x=l+r-i;if(l<=j&&j<=r)y=l+r-j;if(x<y)++count[id[x][y]];else --count[id[y][x]];}
        for(int i=0;i<m;++i)if(count[i])edges[k].emplace_back(i,count[i]);
    }
    for(std::uint64_t t=0;t<steps;++t){for(int i=0;i<m;++i){long double x=0;for(auto[j,c]:edges[i])x+=c*d[j];next[i]=x/T;}d.swap(next);}
    return (m+std::accumulate(d.begin(),d.end(),0.0L))/2;
}
// Shortest path between positions 0 and N-1 using jumps whose ends are
// the maximum and minimum of their inclusive span.
inline std::vector<int> endpoint_extrema_jump_path(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(!n)return {};
    int size=int(std::bit_ceil(unsigned(n)));std::vector<std::pair<int,int>> tree(2*size,{n,-1});
    auto merge=[](auto a,auto b){return std::pair(std::min(a.first,b.first),std::max(a.second,b.second));};
    std::vector<int> pos(n);for(int i=0;i<n;++i){tree[size+i]={p[i],p[i]};pos[p[i]]=i;}for(int i=size-1;i>0;--i)tree[i]=merge(tree[2*i],tree[2*i+1]);
    auto prod=[&](int l,int r){std::pair<int,int> out{n,-1};for(l+=size,r+=size;l<r;l/=2,r/=2){if(l&1)out=merge(out,tree[l++]);if(r&1)out=merge(out,tree[--r]);}return out;};
    std::vector<std::array<int,3>> todo{ {0,0,n-1} };std::vector<int> path{0};
    while(!todo.empty()){auto [type,l,r]=todo.back();todo.pop_back();if(type){path.push_back(r);continue;}if(l==r)continue;
        auto [mn,mx]=prod(l,r+1);int a=pos[mn],b=pos[mx];if(a>b)std::swap(a,b);
        todo.push_back({0,b,r});todo.push_back({1,a,b});todo.push_back({0,l,a});
    }
    return path;
}
struct BoundedDropGlobalOrder {int swaps{};std::vector<int> indices;};
// Reorder p by q; all earlier values <= all later values + k.
inline BoundedDropGlobalOrder minimum_inversions_for_globally_bounded_drops(const std::vector<int>& p,int k){
    detail::permutation(p);int n=int(p.size());if(k<0||k>15||n>10000)throw std::invalid_argument("bounded-drop state limit");
    if(!n)return {};
    if(k>=n-1){std::vector<int> q(n);std::iota(q.begin(),q.end(),0);return {0,q};}
    int W=1<<(k+1);if(std::uint64_t(n+1)*W>20000000)throw std::length_error("bounded-drop DP limit");
    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;
    std::vector<int> best((n+1)*W,std::numeric_limits<int>::max()/2),parent(best.size(),-1),choice(best.size(),-1);best[0]=0;
    eez::daily::FenwickTree<int> bit(n);std::vector<int> cost(k+1),before(k+1);
    for(int x=0;x<n;++x){int limit=std::min(k+1,n-x);
        for(int r=0;r<limit;++r){cost[r]=pos[x+r]-bit.prefix_sum(pos[x+r]);before[r]=0;for(int j=0;j<limit;++j)if(pos[x+j]<pos[x+r])before[r]|=1<<j;}
        for(int mask=0;mask<(1<<limit);mask+=2){int from=x*W+mask;if(best[from]>=std::numeric_limits<int>::max()/2)continue;
            for(int r=0;r<limit;++r)if(!(mask>>r&1)){
                int t=mask|(1<<r),shift=std::countr_one(unsigned(t)),to=(x+shift)*W+(t>>shift);
                int val=best[from]+cost[r]-std::popcount(unsigned(mask&before[r]));if(val<best[to]){best[to]=val;parent[to]=from;choice[to]=pos[x+r];}
            }
        }
        bit.add(pos[x],1);
    }
    BoundedDropGlobalOrder ans;int i=n*W;ans.swaps=best[i];while(i){ans.indices.push_back(choice[i]);i=parent[i];}std::reverse(ans.indices.begin(),ans.indices.end());return ans;
}
struct CyclicRelativeWeightPlan {std::int64_t weight{};std::vector<int> order;};
// minimize sum |q_i - p[q_(i+1)]| over all cyclic orders.
inline CyclicRelativeWeightPlan minimum_cyclic_relative_permutation_weight(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(!n)return {};
    std::vector<int> parent(n),pos(n),a=p;std::iota(parent.begin(),parent.end(),0);
    auto find=[&](int x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return x;};
    for(int i=0;i<n;++i){parent[find(i)]=find(p[i]);pos[p[i]]=i;}
    CyclicRelativeWeightPlan r;
    for(int x=0;x+1<n;++x){int u=find(x),v=find(x+1);if(u!=v){parent[u]=v;std::swap(a[pos[x]],a[pos[x+1]]);std::swap(pos[x],pos[x+1]);}}
    for(int i=0;i<n;++i)r.weight+=std::abs(a[i]-p[i]);
    int x=0;for(int i=0;i<n;++i){r.order.push_back(x);x=pos[x];}return r;
}
inline std::uint32_t expected_inversions_after_depth_limited_mergesort(int n,int depth,std::uint32_t prime){
    using namespace counting_detail;M p=prime;require_mod(p);
    if(n<1||n>1000000||depth<0||p<=2*U(n))throw std::invalid_argument("merge expectation needs prime >2N");
    int parts=1;while(depth--&&parts<n)parts=std::min(n,parts*2);
    if(parts==n)return 0;
    int a=n/parts,c=n%parts,b=a+1,d=parts-c;M inv2=(p+1)/2,inv4=mul(inv2,inv2,p);
    std::vector<M> inv(2*b+1);inv[1]=1;for(int i=2;i<=2*b;++i)inv[i]=M(p-mul(p/i,inv[p%i],p));
    auto cross=[&](int x,int y){M ans=mul(U(x)*y,inv2,p);for(int s=2;s<=x+y;++s){int count=std::max(0,std::min(x,s-1)-std::max(1,s-y)+1);ans=sub(ans,mul(count,inv[s],p),p);}return ans;};
    M ans=mul(add(mul(U(a)*(a-1),d,p),mul(U(b)*(b-1),c,p),p),inv4,p);
    ans=add(ans,mul(U(d)*(d-1)/2,cross(a,a),p),p);
    ans=add(ans,mul(U(c)*(c?c-1:0)/2,cross(b,b),p),p);
    ans=add(ans,mul(U(c)*d,cross(a,b),p),p);
    return ans;
}
}
