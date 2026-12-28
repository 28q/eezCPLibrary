#include "../daily/algorithm/PermutationCycleColoringGame.hpp"
#include <bit>
#include "../daily/algorithm/PermutationConstraintCounting.hpp"
#include "../daily/algorithm/PermutationOrderQueries.hpp"
#include "../daily/algorithm/PermutationLocalOperationPlans.hpp"
#include "../daily/algorithm/SmallPermutationMoveDistances.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;
static U checks=0;
#define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<"check at "<<__LINE__<<" failed\n";std::abort();}}while(false)
V identity(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
U inv(const V& p,int len=-1){if(len<0)len=int(p.size());U s=0;for(int i=0;i<len;++i)for(int j=i+1;j<len;++j)s+=p[i]>p[j];return s;}
int roll(std::mt19937& rng,int n){return int(rng()%unsigned(n));}
V random_p(std::mt19937& rng,int n){V p=identity(n);std::shuffle(p.begin(),p.end(),rng);return p;}
V decode(int n,int code,int alphabet){V a(n);for(int& x:a){x=code%alphabet;code/=alphabet;}return a;}
int ipow(int a,int b){int x=1;while(b--)x*=a;return x;}
// Independent minimax on the actual colors of every vertex.
static bool coloring_oracle(const V& p,int k) {
    int n=int(p.size()),limit=1;V power(n);for(int i=0;i<n;++i){power[i]=limit;limit*=3;}
    std::vector<signed char> memo(2*limit,-1);
    auto solve=[&](auto&& self,int state,bool first)->bool{
        auto& cached=memo[2*state+first];if(cached>=0)return cached;
        V color(n);unsigned white=0;for(int i=0;i<n;++i){color[i]=state/power[i]%3;if(!color[i])white|=1U<<i;}
        if(!white){bool valid=true;for(int i=0;i<n;++i)valid&=color[i]==color[p[i]];cached=valid;return valid;}
        for(unsigned sub=white;sub;sub=(sub-1)&white)if(std::popcount(sub)<=k){
            int add=0;for(int i=0;i<n;++i)if(sub>>i&1)add+=power[i];
            for(int c=1;c<=2;++c)if(self(self,state+c*add,!first)==first){cached=first;return first;}
        }
        cached=!first;return !first;
    };return solve(solve,0,true);
}
int main(){
    std::mt19937 rng(938217);
    for(int t=0;t<220;++t) {
        int n=roll(rng,8);V p=identity(n);
        std::vector<PrefixThresholdBound> bounds;
        for(int z=roll(rng,8);z--;){int x=roll(rng,n+1),y=roll(rng,n+1),l=roll(rng,x+1),r=l+roll(rng,x-l+1);bounds.push_back({x,y,l,r});}
        V exact(n+1,-1);for(int z=roll(rng,n+1);z--;){int i=roll(rng,n+1);exact[i]=roll(rng,i*(i-1)/2+1);}
        V partial(n,-1);auto random=random_p(rng,n);for(int i=0;i<n;++i)if(roll(rng,3)==0)partial[i]=random[i];
        int d=roll(rng,n+2);U c1=0,c2=0,c3=0;
        do {
            bool ok=true;for(auto b:bounds){int c=0;for(int i=0;i<b.length;++i)c+=p[i]<b.below;ok&=b.minimum<=c&&c<=b.maximum;}c1+=ok;
            ok=true;for(int i=0;i<=n;++i)if(exact[i]>=0)ok&=inv(p,i)==U(exact[i]);c2+=ok;
            ok=true;for(int i=0;i<n;++i)ok&=(partial[i]<0||partial[i]==p[i])&&std::abs(p[i]-i)<=d;c3+=ok;
        }while(std::next_permutation(p.begin(),p.end()));
        CHECK(count_prefix_threshold_permutations_exact(n,bounds)==c1);
        for(unsigned mod:{1U,6U,998244353U,~0U}) {
            CHECK(count_prefix_threshold_permutations(n,bounds,mod)==c1%mod);
            CHECK(count_prefix_inversion_checkpoints(exact,mod)==c2%mod);
            CHECK(count_banded_partial_permutations(partial,d,mod)==c3%mod);
        }
    }
    for(int n=0;n<=8;++n){
        V p=identity(n);std::map<V,U> counts;std::map<std::pair<int,int>,U> rec;
        do {
            V flags(n);for(int k=1;k<=n;++k){int l=n,r=-1;
                for(int i=0;i<n;++i)if(p[i]<k){l=std::min(l,i);r=std::max(r,i);}
                flags[k-1]=r-l+1==k;
            }
            ++counts[flags];int l=0,r=0,x=-1;for(int v:p)if(v>x){x=v;++l;}x=-1;
            for(auto it=p.rbegin();it!=p.rend();++it)if(*it>x){x=*it;++r;}
            ++rec[{l,r}];
        }while(std::next_permutation(p.begin(),p.end()));
        for(int mask=0;mask<(1<<n);++mask){V f(n);for(int i=0;i<n;++i)f[i]=(mask>>i)&1;
            CHECK(count_contiguous_smallest_flags(f)==counts[f]);CHECK(count_contiguous_smallest_flags(f,6)==counts[f]%6);}
        for(int l=0;l<=n+1;++l)for(int r=0;r<=n+1;++r)CHECK(count_two_sided_record_maxima(n,l,r)==rec[{l,r}]);
    }
    for(int t=0;t<700;++t) {
        int n=roll(rng,10);auto p=random_p(rng,n),a=random_p(rng,n),cur=a,best=a;
        do {V next(n);for(int i=0;i<n;++i)next[i]=cur[p[i]];cur=next;best=std::min(best,cur);}while(cur!=a);
        auto orbit=minimum_fixed_permutation_orbit(p,a);CHECK(orbit.values==best);
        int m=1+roll(rng,9);std::vector<V> rows(m);for(auto& row:rows)row=random_p(rng,n);
        auto actual=maximum_identity_composition_prefixes(rows);
        for(int j=0;j<m;++j){int mx=0;for(auto& q:rows){int k=0;while(k<n&&q[rows[j][k]]==k)++k;mx=std::max(mx,k);}CHECK(actual[j]==mx);}
        V queries(roll(rng,40));for(int& x:queries)x=n?roll(rng,n):0;if(!n)queries.clear();
        auto mtf=move_to_front_query_ranks(n,queries);V order=identity(n);
        for(int i=0;i<int(queries.size());++i){auto it=std::find(order.begin(),order.end(),queries[i]);CHECK(mtf.previous_ranks[i]==it-order.begin());std::rotate(order.begin(),it,it+1);}CHECK(mtf.final_order==order);
        if(n) {
            int x=roll(rng,n);std::vector<RangeSortStep> steps;auto q=a;
            for(int z=roll(rng,35);z--;){int l=roll(rng,n+1),r=l+roll(rng,n-l+1);bool desc=roll(rng,2);steps.push_back({l,r,desc});std::sort(q.begin()+l,q.begin()+r);if(desc)std::reverse(q.begin()+l,q.begin()+r);}
            CHECK(track_value_after_range_sorts(a,x,steps)==std::find(q.begin(),q.end(),x)-q.begin());
        }
    }
    for(int n=1;n<=7;++n){V p=identity(n);do {
        V best;
        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r) {
            V q(p.begin()+r,p.end());for(int i=r;i>l;--i)q.push_back(p[i-1]);q.insert(q.end(),p.begin(),p.begin()+l);best=std::max(best,q);
        }
        auto out=largest_single_reversed_block_reorder(p);CHECK(out.values==best);
        auto [l,r]=out.reversed;CHECK(l>=0&&l<r&&r<=n);
    }while(std::next_permutation(p.begin(),p.end()));}
    for(int n=1;n<=6;++n)for(int c=0;c<ipow(n,n);++c){
        V a=decode(n,c,n);auto actual=permutation_sliding_minimum_profile(a);
        for(int k=1;k<=n;++k){V b;for(int l=0;l+k<=n;++l)b.push_back(*std::min_element(a.begin()+l,a.begin()+l+k));std::sort(b.begin(),b.end());CHECK(actual[k-1]==(b==identity(n-k+1)));}
    }
    for(int n=1;n<=100;++n)for(int target=0;target<2*n-1;++target) {
        auto p=construct_median_pyramid(n,target);CHECK(bool(p)==(n==1||(target>0&&target<2*n-2)));
        if(p){auto a=*p;auto q=a;std::sort(q.begin(),q.end());CHECK(q==identity(2*n-1));while(a.size()>1){V b;for(int i=0;i+2<int(a.size());++i){std::array<int,3> z={a[i],a[i+1],a[i+2]};std::sort(z.begin(),z.end());b.push_back(z[1]);}a=std::move(b);}CHECK(a.front()==target);}
    }
    for(int n=2;n<=7;++n)for(int t=0;t<25;++t) {
        V p=random_p(rng,n);int k=1+roll(rng,n);U sum=0,patterns=0,fac=1;
        for(int i=1;i<=k;++i)fac*=i;
        for(int l=0;l+k<=n;++l){auto q=p;std::sort(q.begin()+l,q.begin()+l+k);do{sum+=inv(q);++patterns;}while(std::next_permutation(q.begin()+l,q.begin()+l+k));}
        for(unsigned mod:{6U,101U,998244353U}) {
            auto x=inversion_expectation_after_window_shuffle(p,k,mod);
            CHECK(U(x.numerator)*fac%mod==(4*sum)%mod);CHECK(U(x.denominator)*fac%mod==(4*patterns)%mod);
        }
    }
    for(int n=2;n<=6;++n)for(int t=0;t<15;++t){
        V a=random_p(rng,n);
        for(unsigned mod:{1U,6U,101U,998244353U}) {
            SplitReversalInversionIndex idx(a,mod);V p=a;
            for(int q=0;q<8;++q){
                int x=roll(rng,n-1);idx.swap_adjacent(x);std::swap(p[x],p[x+1]);CHECK(idx.current()==p);
                for(int steps=0;steps<=4;++steps){
                    auto dfs=[&](auto&& self,V v,int count)->U{if(!count)return inv(v);U ret=0;
                        for(int i=1;i<n;++i){auto y=v;std::reverse(y.begin(),y.begin()+i);std::reverse(y.begin()+i,y.end());ret+=self(self,y,count-1);}return ret;};
                    CHECK(idx.total(steps)==dfs(dfs,p,steps)%mod);
                }
            }
        }
    }
    for(int n=1;n<=5;++n)for(int k=0;k<n;++k){
        V p=identity(n);std::map<V,U> counts;
        auto good=[&](const V& a){for(int i=0;i<n;++i){int c=0;for(int j=0;j<i;++j)c+=a[j]>a[i];if(c>k)return false;}return true;};
        do {
            std::set<V> seen{p};std::vector<V> layer{p};
            for(;;){
                bool found=false;for(auto& v:layer)if(good(v)){found=true;++counts[v];}
                if(found)break;
                std::vector<V> next;
                for(auto& v:layer)for(int i=0;i+1<n;++i){auto w=v;std::swap(w[i],w[i+1]);if(seen.insert(w).second)next.push_back(w);}
                layer=std::move(next);
            }
        }while(std::next_permutation(p.begin(),p.end()));
        do{CHECK(inversion_cap_sort_preimages(p,k)==counts[p]);}while(std::next_permutation(p.begin(),p.end()));
    }
    for(int n=0;n<=6;++n)for(int c=0;c<ipow(3,n);++c){
        V a=decode(n,c,3);RankedSingleSwapIndex index(a);std::vector<V> outcomes;
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto b=a;std::swap(b[i],b[j]);outcomes.push_back(b);}
        std::sort(outcomes.begin(),outcomes.end());
        CHECK(index.size()==outcomes.size());
        for(U k=0;k<outcomes.size();++k){auto move=index.kth(k);CHECK(bool(move));auto [i,j]=*move;CHECK(i>=0&&i<j&&j<n);auto b=a;std::swap(b[i],b[j]);CHECK(b==outcomes[k]);}
        CHECK(!index.kth(outcomes.size()));
    }
    for(int n=0;n<=7;++n)for(int trial=0;trial<120;++trial) {
        V a(n),b(n);for(int& x:a)x=roll(rng,12)-5;for(int& x:b)x=roll(rng,12)-5;
        if(n>=3&&trial%2)b.back()+=std::accumulate(a.begin(),a.end(),0)-std::accumulate(b.begin(),b.end(),0);
        bool possible=a==b||(n==2&&a[1]-1==b[0]&&a[0]+1==b[1])||
            (n>=3&&std::accumulate(a.begin(),a.end(),0)==std::accumulate(b.begin(),b.end(),0));
        auto plan=error_drift_arbitrary_swap_plan(a,b);CHECK(bool(plan)==possible);
        if(plan){std::vector<std::int64_t> x(a.begin(),a.end());for(auto [i,j]:*plan){CHECK(i>=0&&i<j&&j<n);auto l=x[i],r=x[j];x[i]=r-1;x[j]=l+1;}CHECK(std::equal(x.begin(),x.end(),b.begin()));}
    }
    for(int n=0;n<=7;++n){
        std::set<V> groups;for(int c=0;c<ipow(4,n);++c){auto a=decode(n,c,4);std::sort(a.begin(),a.end());groups.insert(a);}
        for(const auto& goal:groups) {
            std::map<V,int> arbitrary;std::vector<V> q{goal};arbitrary[goal]=0;
            for(std::size_t h=0;h<q.size();++h)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto next=q[h];std::swap(next[i],next[j]);if(arbitrary.try_emplace(next,arbitrary[q[h]]+1).second)q.push_back(next);}
            std::set<V> rotation_seen{goal};std::vector<V> rqueue{goal};
            for(std::size_t h=0;h<rqueue.size();++h)for(int i=0;i+2<n;++i){auto next=rqueue[h];std::rotate(next.begin()+i,next.begin()+i+2,next.begin()+i+3);if(rotation_seen.insert(next).second)rqueue.push_back(next);}
            using State=std::pair<V,int>;std::map<State,int> parity;std::vector<State> pq{State{goal,0}};parity[pq.front()]=0;
            for(std::size_t h=0;h<pq.size();++h)for(int i=0;i+1<n;++i){auto next=pq[h];std::swap(next.first[i],next.first[i+1]);next.second^=1;if(parity.try_emplace(next,parity[pq[h]]+1).second)pq.push_back(next);}
            for(auto& a:q) {
                auto plan=four_symbol_minimum_swap_plan(a,goal);CHECK(plan&&plan->size()==unsigned(arbitrary[a]));
                auto b=a;for(auto [i,j]:*plan){CHECK(i>=0&&i<n&&j>=0&&j<n&&i!=j);std::swap(b[i],b[j]);}CHECK(b==goal);
                auto rot=adjacent_triple_right_rotation_sort(a);CHECK(bool(rot)==rotation_seen.contains(a));
                if(rot){b=a;for(int l:*rot){CHECK(l>=0&&l+2<n);std::rotate(b.begin()+l,b.begin()+l+2,b.begin()+l+3);}CHECK(b==goal);}
                for(U k=1;k<=9;++k){
                    std::optional<U> expected;
                    if(a==goal)expected=0;
                    else for(U packs=1;packs<100;++packs){
                        auto it=parity.find({a,int(packs*k%2)});
                        if(it!=parity.end()&&U(it->second)<=packs*k){expected=packs;break;}
                    }
                    CHECK(minimum_exact_k_adjacent_swap_packages(a,goal,k)==expected);
                }
            }
        }
    }
    for(int n=0;n<=6;++n){
        V goal=identity(n);std::map<V,int> parallel;std::vector<V> q{goal};parallel[goal]=0;
        for(std::size_t h=0;h<q.size();++h){
            auto gen=[&](auto&& self,V x,int i)->void{
                if(i+1>=n){if(parallel.try_emplace(x,parallel[q[h]]+1).second)q.push_back(x);return;}
                self(self,x,i+1);std::swap(x[i],x[i+1]);self(self,x,i+2);
            };gen(gen,q[h],0);
        }
        std::map<V,int> free_distance;std::deque<V> deque;free_distance[goal]=0;deque.push_back(goal);
        while(!deque.empty()){V p=deque.front();deque.pop_front();for(int i=0;i<n;++i)for(int d=1;d<=2&&i+d<n;++d){
            auto b=p;std::swap(b[i],b[i+d]);int nd=free_distance[p]+(d==1);
            if(!free_distance.contains(b)||nd<free_distance[b]){free_distance[b]=nd;if(d==1)deque.push_back(b);else deque.push_front(b);}
        }}
        for(auto const& a:q){
            auto rounds=minimum_parallel_adjacent_swap_rounds(a,goal);CHECK(rounds.size()==unsigned(parallel[a]));
            V b=a;for(auto& r:rounds){int last=-2;for(int i:r){CHECK(i>=0&&i+1<n&&i>=last+2);last=i;std::swap(b[i],b[i+1]);}}CHECK(b==goal);
            CHECK(minimum_paid_adjacent_swaps_with_free_distance_two(a,goal)==free_distance[a]);
        }
        for(int k=1;k<=n;++k) {
            std::map<V,int> d;std::vector<V> queue{goal};d[goal]=0;
            for(std::size_t h=0;h<queue.size();++h)for(int l=0;l+k<=n;++l){auto b=queue[h];std::reverse(b.begin()+l,b.begin()+l+k);if(d.try_emplace(b,d[queue[h]]+1).second)queue.push_back(b);}
            for(auto& p:q){auto plan=minimum_fixed_width_reversals(p,goal,k);CHECK(bool(plan)==d.contains(p));if(plan){CHECK(plan->size()==unsigned(d[p]));auto b=p;for(int l:*plan){CHECK(l>=0&&l+k<=n);std::reverse(b.begin()+l,b.begin()+l+k);}CHECK(b==goal);}}
        }
    }
    for(int n=1;n<=5;++n)for(int t=0;t<25;++t) {
        V goal=random_p(rng,n),a=random_p(rng,n);std::vector<unsigned> price(n-1);for(auto& x:price)x=unsigned(roll(rng,10));
        // Independent repeated Bellman-Ford relaxations over every permutation state.
        std::map<V,U> cost;V p=identity(n);do{cost[p]=(p==goal)?0:1000000000;}while(std::next_permutation(p.begin(),p.end()));
        for(unsigned iter=0;iter<cost.size();++iter){bool changed=false;for(auto& [v,d]:cost)for(int i=0;i+1<n;++i){auto b=v;std::swap(b[i],b[i+1]);U cand=d+price[i];if(cand<cost[b]){cost[b]=cand;changed=true;}}if(!changed)break;}
        auto plan=weighted_boundary_adjacent_swap_distance(a,goal,price);CHECK(plan.cost==cost[a]);U c=0;
        for(int i:plan.swaps){CHECK(i>=0&&i+1<n);std::swap(a[i],a[i+1]);c+=price[i];}CHECK(a==goal&&c==plan.cost);
    }
    // Reverse all legal erasures by prepending any constant run. No assumption about
    // disjoint swaps; explicit BFS includes arbitrary interleavings and repeats.
    std::map<V,int> erase_distance;std::vector<V> queue(1);erase_distance[{}]=0;
    for(std::size_t h=0;h<queue.size();++h){
        V a=queue[h];int d=erase_distance[a],n=int(a.size());
        for(int i=0;i+1<n;++i){auto b=a;std::swap(b[i],b[i+1]);if(erase_distance.try_emplace(b,d+1).second)queue.push_back(b);}
        for(int k=1;k+n<=7;++k)for(int value=0;value<3;++value){V b(k,value);b.insert(b.end(),a.begin(),a.end());if(erase_distance.try_emplace(b,d+1).second)queue.push_back(b);}
    }
    for(auto const& [a,d]:erase_distance){auto plan=minimum_adjacent_swaps_and_equal_prefix_erasures(a);CHECK(plan.count()==d);V b=a;
        for(int i:plan.swaps){CHECK(i>=0&&i+1<int(b.size()));std::swap(b[i],b[i+1]);}
        for(int len:plan.erased_lengths){CHECK(len>0&&len<=int(b.size()));CHECK(std::all_of(b.begin(),b.begin()+len,[&](int x){return x==b.front();}));b.erase(b.begin(),b.begin()+len);}CHECK(b.empty());
    }
    CHECK(!error_drift_arbitrary_swap_plan({0,0,0},{1,1,1}));
    CHECK(count_banded_partial_permutations({0,0},1)==0);
    CHECK(!minimum_exact_k_adjacent_swap_packages({0,1},{1,0},2));
    for(int n=1;n<=8;++n){
        V parts;
        auto rec=[&](auto&& self,int left,int low)->void{
            if(!left){V p;int start=0;for(int len:parts){for(int j=0;j<len;++j)p.push_back(start+(j+1)%len);start+=len;}
                for(int k=1;k<=n;++k)CHECK(permutation_cycle_coloring_game_first_wins(p,k)==coloring_oracle(p,k));
                return;
            }
            for(int x=low;x<=left;++x){parts.push_back(x);self(self,left-x,x);parts.pop_back();}
        };rec(rec,n,1);
    }
    std::cout<<"perm2_03 independent assertions: "<<checks<<"\n";
}
