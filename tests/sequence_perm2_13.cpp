#include "../daily/algorithm/PermutationRoundAndWeightedTransforms.hpp"
#include "../daily/algorithm/PermutationArithmeticConstructions.hpp"
#include "../daily/algorithm/PermutationRestrictedRankStatistics.hpp"
#include <bit>
#include <cmath>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static U checks=0;
#define CHECK(x) do{++checks;if(!(x)){std::cerr<<"failed line "<<__LINE__<<": "<<#x<<'\n';std::abort();}}while(false)
static V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
static U inv(const V&p){U z=0;for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j)z+=p[i]>p[j];return z;}
static I var(const V&a){I z=0;for(int i=1;i<int(a.size());++i)z+=std::llabs(I(a[i])-a[i-1]);return z;}
static I var_brute(V a,int i){if(i>=int(a.size()))return var(a);I z=var_brute(a,i+1);if(i+1<int(a.size())){std::swap(a[i],a[i+1]);z=std::min(z,var_brute(a,i+2));}return z;}
static bool prime(int p){if(p<2)return false;for(int i=2;i<=p/i;++i)if(p%i==0)return false;return true;}
static int window_len(const V&a){int n=int(a.size()),l=0,r=n;while(l<n&&a[l]==l)++l;while(r>l&&a[r-1]==r-1)--r;return r-l;}
static V stalin(V a,int l,int r){V b;for(int i=0;i<int(a.size());++i){if(i<=l||i>=r||a[i]>=b.back())b.push_back(a[i]);}return b;}
static bool vulnerable(const V&a,std::map<V,bool>& memo){
    auto it=memo.find(a);if(it!=memo.end())return it->second;
    if(std::is_sorted(a.rbegin(),a.rend()))return memo[a]=true;
    for(int l=0;l<int(a.size());++l)for(int r=l+2;r<=int(a.size());++r){auto b=stalin(a,l,r);if(b.size()<a.size()&&vulnerable(b,memo))return memo[a]=true;}
    return memo[a]=false;
}
static std::optional<int> queue_oracle(V a){std::set<V> seen;for(int t=0;;++t){if(std::is_sorted(a.begin(),a.end()))return t;if(!seen.insert(a).second)return std::nullopt;
    std::rotate(a.begin(),a.begin()+1,a.end());for(int i=int(a.size())-1;i>0&&a[i]<=a[i-1];--i)std::swap(a[i],a[i-1]);}}
static U ucost(const V&a,const V&b){U z=0;for(int i=0;i<int(a.size());++i)z+=std::lcm(U(i+1),U(b[i]));return z;}
static U minima(const V&p,int k){U z=0;for(int l=0;l+k<=int(p.size());++l)z+=*std::min_element(p.begin()+l,p.begin()+l+k);return z;}
static U extrema(const V&p,int k){U z=0;for(int l=0;l+k<=int(p.size());++l){auto[x,y]=std::minmax_element(p.begin()+l,p.begin()+l+k);z=std::max(z,U(*x)+*y);}return z;}
static int std_intervals(const V&p){int z=0;for(int l=0;l<int(p.size());++l){int mx=-1;for(int r=l;r<int(p.size());++r){mx=std::max(mx,p[r]);z+=mx==r-l;}}return z;}
static V move_batch(V p,int k,unsigned mask){V a,b;for(int j=0;j<int(p.size());++j)((mask>>j&1)?b:a).push_back(p[j]);CHECK(int(b.size())==k);std::sort(b.begin(),b.end());a.insert(a.end(),b.begin(),b.end());return a;}
static void reversal_oracle(const V&p,int l,int budget,V out,std::set<V>& results){
    if(l==int(p.size())){results.insert(out);return;}
    for(int len=1;l+len<=int(p.size())&&len<=budget+1;++len){auto q=out;for(int j=l+len-1;j>=l;--j)q.push_back(p[j]);reversal_oracle(p,l+len,budget-len+1,std::move(q),results);}
}
int main(){
    std::mt19937 rng(282713);
    for(int tr=0;tr<3000;++tr){int n=rng()%13;V a(n);for(int&x:a)x=int(rng()%21)-10;auto r=minimize_variation_one_adjacent_round(a);CHECK(r.cost==var_brute(a,0));V used(n);
        for(auto[i,j]:r.swaps){CHECK(j==i+1&&!used[i]&&!used[j]);used[i]=used[j]=1;std::swap(a[i],a[j]);}CHECK(var(a)==r.cost);}
    for(int n=1;n<=5;++n){V p=id(n);std::set<V> reach{p};std::queue<V> q;q.push(p);
        while(!q.empty()){auto a=q.front();q.pop();for(int i=0;i+1<n;++i)for(int d=0;d<2;++d){auto b=a;b[i+d]=b[i+1-d];if(reach.insert(b).second)q.push(b);}}
        V a(n);auto dfs=[&](auto&&self,int i)->void{if(i==n){CHECK(permutation_can_generate_by_bilateral_neighbor_copy(p,a)==reach.count(a));return;}for(int x=0;x<n;++x){a[i]=x;self(self,i+1);}};dfs(dfs,0);}
    for(int tr=0;tr<2000;++tr){int n=rng()%9;V p=id(n);std::shuffle(p.begin(),p.end(),rng);V miss,slots;for(int i=0;i<n;++i)if(rng()%2){miss.push_back(p[i]);p[i]=-1;slots.push_back(i);}
        auto r=maximize_sort_window_by_completion(p);int best=0;std::sort(miss.begin(),miss.end());do{auto v=p;for(int j=0;j<int(slots.size());++j)v[slots[j]]=miss[j];best=std::max(best,window_len(v));}while(std::next_permutation(miss.begin(),miss.end()));
        CHECK(r.window.second-r.window.first==best);CHECK(window_len(r.permutation)==best);detail::permutation(r.permutation);for(int i=0;i<n;++i)if(p[i]!=-1)CHECK(r.permutation[i]==p[i]);}
    std::map<V,bool> memo;
    for(int tr=0;tr<1500;++tr){int n=rng()%9;V a(n);for(int&x:a)x=rng()%4;int best=n;for(unsigned mask=0;mask<(1U<<n);++mask){V b;for(int i=0;i<n;++i)if(mask>>i&1)b.push_back(a[i]);if(vulnerable(b,memo))best=std::min(best,n-int(b.size()));}
        auto r=minimum_deletion_before_descending_stalin(a);CHECK(int(r.deleted.size())==best);V b;for(int i=0;i<n;++i)if(!std::binary_search(r.deleted.begin(),r.deleted.end(),i))b.push_back(a[i]);CHECK(vulnerable(b,memo));CHECK(queue_front_reinsert_sort_rounds(a)==queue_oracle(a));}
    for(int n=0;n<=6;++n){V a=id(n),b=a;do{auto r=minimize_total_inversions_of_two_permutations(a,b);V t=id(n);U best=~U(0);
        do{V x,y;for(int i:t){x.push_back(a[i]);y.push_back(b[i]);}best=std::min(best,inv(x)+inv(y));}while(std::next_permutation(t.begin(),t.end()));CHECK(r.inversions==best);V x,y;for(int i:r.source_order){x.push_back(a[i]);y.push_back(b[i]);}CHECK(inv(x)+inv(y)==best);
        }while(std::next_permutation(b.begin(),b.end()));}
    for(int n=1;n<=7;++n){std::map<V,int> ids;std::vector<V> ps;V p=id(n);do{ids[p]=int(ps.size());ps.push_back(p);}while(std::next_permutation(p.begin(),p.end()));
        for(int k=1;k<=n;++k){std::vector<V> edges(ps.size());for(int i=0;i<int(ps.size());++i)for(unsigned mask=1;mask<(1U<<n);++mask)if(std::popcount(mask)==k)edges[ids[move_batch(ps[i],k,mask)]].push_back(i);
            V dist(ps.size(),-1);dist[0]=0;std::queue<int> q;q.push(0);while(!q.empty()){int x=q.front();q.pop();for(int i:edges[x])if(dist[i]<0){dist[i]=dist[x]+1;q.push(i);}}
            for(int i=0;i<int(ps.size());++i){auto steps=batched_sorted_move_to_end_plan(ps[i],k);CHECK(int(steps.size())==dist[i]);auto x=ps[i];for(auto& s:steps){unsigned mask=0;for(int j=0;j<n;++j)if(std::binary_search(s.begin(),s.end(),x[j]))mask|=1U<<j;x=move_batch(x,k,mask);}CHECK(x==id(n));}}
    }
    for(int n=1;n<=600;++n){
        auto p=permutation_many_prime_prefix_averages(n);I sum=0;int good=0;for(int i=0;i<n;++i){sum+=p[i];good+=prime(int((sum+i)/(i+1)));}CHECK(good>=n/3-1);for(int&x:p)--x;detail::permutation(p);
        auto a=permutation_composite_neighbor_sums(n);CHECK(bool(a)==(n==1||n>=5));if(a){for(int i=1;i<n;++i)CHECK(!prime((*a)[i]+(*a)[i-1]));for(int&x:*a)--x;detail::permutation(*a);}
        auto ty=permutation_equal_directional_typewriter_resets(n);CHECK(bool(ty)==bool(n%2));if(ty){detail::permutation(*ty);V pos(n);for(int i=0;i<n;++i)pos[(*ty)[i]]=i;int d=0;for(int i=1;i<n;++i)d+=pos[i]<pos[i-1];CHECK(2*d==n-1);}
        auto sh=divisor_swap_shuffle(n);V q(n);std::iota(q.begin(),q.end(),1);for(int i=2;i<=n;++i){int d=i-1;while(i%d)--d;std::swap(q[d-1],q[i-1]);}CHECK(sh==q);CHECK(sh[divisor_swap_position_of_one(n)-1]==1);
        auto anti=divisibility_antichain_neighbor_permutation(n);for(int i=0;i+1<n;++i)for(int j=0;j+1<n;++j)if(i!=j)CHECK(anti[j]%anti[i]||anti[j+1]%anti[i+1]);
    }
    for(int n=1;n<=8;++n){
        V p=id(n);for(int&x:p)++x;U lcm_best=0;V minbest(n+1,0),dummy;std::vector<U> mn(n+1,~U(0)),ex(n+1,~U(0));
        do{lcm_best=std::max(lcm_best,ucost(p,p));for(int k=1;k<=n;++k){mn[k]=std::min(mn[k],minima(p,k));ex[k]=std::min(ex[k],extrema(p,k));}}while(std::next_permutation(p.begin(),p.end()));
        auto r=maximize_index_value_lcm_sum(n);CHECK(r.cost==lcm_best&&ucost(p,r.permutation)==r.cost);
        for(int k=1;k<=n;++k){auto a=minimum_fixed_window_minima_sum(n,k),b=minimize_maximum_fixed_window_extrema_sum(n,k);CHECK(a.cost==mn[k]&&minima(a.permutation,k)==a.cost);CHECK(b.cost==ex[k]&&extrema(b.permutation,k)==b.cost);}
        p=id(n);do{auto[i,j]=minimum_standard_permutation_subarrays_one_swap(p);auto v=p;std::swap(v[i],v[j]);CHECK(std_intervals(v)==std::min(n,2));}while(std::next_permutation(p.begin(),p.end()));
    }
    for(int tr=0;tr<1000;++tr){int n=1+rng()%9;V p=id(n);std::shuffle(p.begin(),p.end(),rng);V history{int(rng()%n)};for(int i=0;i<20;++i)history.push_back((history.back()+p[history.back()]+1)%n);if(rng()%2)history[rng()%history.size()]=rng()%n;
        auto got=circular_leader_walk_step_permutation(n,history);bool ok=false;V q(n);std::iota(q.begin(),q.end(),1);do{bool good=true;for(int i=1;i<int(history.size());++i)good&=(history[i-1]+q[history[i-1]])%n==history[i];if(good){ok=true;break;}}while(std::next_permutation(q.begin(),q.end()));CHECK(bool(got)==ok);
        if(got){auto v=*got;for(int i=1;i<int(history.size());++i)CHECK((history[i-1]+v[history[i-1]])%n==history[i]);for(int&x:v)--x;detail::permutation(v);}
        V a(n);for(int&x:a)x=int(rng()%11)-5;auto r=assign_permutation_for_distinct_differences(a);std::set<int> ds;for(int i=0;i<n;++i)ds.insert(a[i]-r[i]);CHECK(int(ds.size())==n);}
    for(int tr=0;tr<500;++tr){int n=1+rng()%8;V a(n);for(int&x:a)x=rng()%4;V p=id(n);U z=0;do{++z;for(int i=1;i<n;++i)z+=a[p[i]]!=a[p[i-1]];}while(std::next_permutation(p.begin(),p.end()));CHECK(sum_run_counts_over_index_permutations(a)==z%998244353);}
    for(int n=1;n<=8;++n){V divs;for(int d=1;d<=n;++d)if(n%d==0)divs.push_back(d);
        for(int tr=0;tr<50;++tr){GcdRestrictedPermutationInversionSum idx(n);V order=id(n),spec(n);std::shuffle(order.begin(),order.end(),rng);
            for(int i:order){spec[i]=divs[rng()%divs.size()];auto value=idx.specify(i,spec[i]);V p=id(n);U ways=0,sum=0;do{bool good=true;for(int j=0;j<n;++j)if(spec[j]&&std::gcd(p[j]+1,n)!=spec[j])good=false;if(good){++ways;sum+=inv(p);}}while(std::next_permutation(p.begin(),p.end()));CHECK(idx.ways()==ways);CHECK(value==sum%998244353);}
        }}
    SmallInversionDescentPermutationIndex small;
    for(int n=0;n<=9;++n){std::array<std::array<U,12>,12> count{};V p=id(n);do{U k=inv(p);int d=0;for(int i=1;i<n;++i)d+=p[i]<p[i-1];if(k<=11)++count[k][d];}while(std::next_permutation(p.begin(),p.end()));for(int k=0;k<=11;++k)for(int d=0;d<=11;++d)CHECK(small.count(n,k,d)==count[k][d]);}
    CHECK(small.count(998244352,1,1)==998244351);
    for(int tr=0;tr<800;++tr){int n=rng()%13,b=rng()%5;V p=id(n);std::shuffle(p.begin(),p.end(),rng);DisjointReversalRankIndex index(p,b);std::set<V> want;reversal_oracle(p,0,b,{},want);CHECK(index.count()==want.size());U r=0;
        for(auto& q:want){auto p2=p;auto plan=index.unrank(r);CHECK(bool(plan));for(auto[l,u]:*plan)std::reverse(p2.begin()+l,p2.begin()+u);CHECK(p2==q);for(int pos=0;pos<n;++pos)CHECK(index.at(r,pos)==q[pos]);++r;}CHECK(!index.unrank(r));}
    for(int n=2;n<=9;++n){
        V p=id(n);for(int&x:p)++x;auto gap=[](const V&a){int z=int(a.size());for(int i=1;i<int(a.size());++i)z=std::min(z,std::abs(a[i]-a[i-1]));return z;};
        int best=0;do{best=std::max(best,gap(p));}while(std::next_permutation(p.begin(),p.end()));
        auto r=maximize_minimum_neighbor_gap(n);CHECK(r.cost==U(best));CHECK(gap(r.permutation)==best);for(int&x:r.permutation)--x;detail::permutation(r.permutation);
    }
    for(int n=1;n<=70;++n)for(int k=1;k<=n;++k)for(int d=1;d<=k;++d){V p=id(n);for(int i=0;i+k<=n;++i){V q;for(int r=0;r<d;++r)for(int x=r;x<k;x+=d)q.push_back(p[i+x]);std::copy(q.begin(),q.end(),p.begin()+i);}CHECK(rolling_residue_window_shuffle_indices(n,k,d)==p);}
    std::cout<<checks<<" independent comparisons passed\n";
}
