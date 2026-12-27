#include "../daily/algorithm/PermutationInversionProfiles.hpp"
#include "../daily/algorithm/PermutationConstrainedConstructs.hpp"
#include "../daily/algorithm/PermutationOrbitCounting.hpp"
#include "../daily/algorithm/PermutationAdversarialPaths.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <random>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static U checks=0;
#define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<"check at "<<__LINE__<<" failed\n";std::abort();}}while(false)
V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
int roll(std::mt19937&r,int n){return int(r()%unsigned(n));}
V perm(std::mt19937& r,int n){V p=id(n);std::shuffle(p.begin(),p.end(),r);return p;}
U inv(const V&a){U v=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)v+=a[i]>a[j];return v;}
int lis(const V& a){V d(a.size(),1);int result=0;for(int i=0;i<int(a.size());++i){for(int j=0;j<i;++j)if(a[j]<a[i])d[i]=std::max(d[i],d[j]+1);result=std::max(result,d[i]);}return result;}
int main(){
    std::mt19937 rng(958516);
    for(int t=0;t<1500;++t){int n=roll(rng,25),m=roll(rng,12)+1;V a(n);for(int& x:a)x=roll(rng,m);
        auto r=inversion_profile_by_value_shifts(a,m);for(int i=0;i<m;++i){CHECK(r[i]==inv(a));for(int& x:a)x=(x+1)%m;}}
    for(int n=1;n<=8;++n){V p=id(n);do{for(int k=1;k<=n;++k){
        std::set<V> result;for(int i=0;i+k<=n;++i){auto q=p;std::sort(q.begin()+i,q.begin()+i+k);result.insert(q);}
        CHECK(count_distinct_fixed_window_sorts(p,k)==int(result.size()));}}while(std::next_permutation(p.begin(),p.end()));}
    for(int t=0;t<1000;++t){
        int n=roll(rng,8)+1,q=roll(rng,9);V a(n);for(int& x:a)x=roll(rng,5);
        std::vector<Swap> sw(q);for(auto&[i,j]:sw){i=roll(rng,n);j=roll(rng,n);}
        U expected=0;for(int mask=0;mask<(1<<q);++mask){V b=a;for(int i=0;i<q;++i)if(mask>>i&1){auto [l,r]=sw[i];std::swap(b[l],b[r]);}expected+=inv(b);}
        CHECK(summed_inversions_after_optional_swaps(a,sw)==expected);
    }
    for(int n=1;n<=7;++n)for(int t=0;t<400;++t){
        V a(n),p=id(n);for(int& x:a)x=roll(rng,n)+1;U expected=0;
        do{bool ok=true;for(int i=0;i<n;++i)ok&=p[i]+1<=a[i];if(ok)expected+=inv(p);}while(std::next_permutation(p.begin(),p.end()));
        CHECK(summed_inversions_under_upper_bounds(a)==expected);
    }
    for(int n=2;n<=6;++n)for(int gap=1;gap<n;++gap){
        V p=id(n);std::vector<Swap> edges;for(int i=0;i<n;++i)for(int j=i+gap;j<n;++j)edges.emplace_back(i,j);
        std::map<std::pair<V,unsigned>,int> memo;
        auto solve=[&](auto&& self,const V& a,unsigned used)->int{
            auto key=std::make_pair(a,used);auto it=memo.find(key);if(it!=memo.end())return it->second;int ans=0;
            for(unsigned k=0;k<edges.size();++k)if(!(used>>k&1U)){auto [i,j]=edges[k];if(a[i]>a[j]){V q=a;std::swap(q[i],q[j]);ans=std::max(ans,1+self(self,q,used|(1U<<k)));}}
            return memo[key]=ans;
        };
        do{if(n==6&&roll(rng,10))continue;auto plan=maximum_single_use_distant_inversion_swaps(p,gap);CHECK(plan.size()==unsigned(solve(solve,p,0)));
            V q=p;std::set<Swap> used;for(auto [i,j]:plan){CHECK(j-i>=gap&&q[i]>q[j]&&used.insert({i,j}).second);std::swap(q[i],q[j]);}}while(std::next_permutation(p.begin(),p.end()));
    }
    for(int n=1;n<=7;++n){
        std::map<V,int> distance;V p=id(n);std::vector<V> queue{p};distance[p]=0;
        for(std::size_t h=0;h<queue.size();++h)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){V q=queue[h];std::swap(q[i],q[j]);if(distance.try_emplace(q,distance[queue[h]]+1).second)queue.push_back(q);}
        for(const V&a:queue){U count=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){V q=a;std::swap(q[i],q[j]);count+=distance[q]+1==distance[a];}CHECK(count_optimal_first_arbitrary_swaps(a)==count);}
    }
    for(int n=1;n<=7;++n)for(int mask=0;mask<(1<<n);++mask){
        V forbidden,p=id(n);for(int i=0;i<n;++i)if(mask>>i&1)forbidden.push_back(i+1);
        std::optional<V> expected;
        do{bool ok=true;for(int k:forbidden){int lo=n,hi=-1;for(int i=0;i<n;++i)if(p[i]<k){lo=std::min(lo,i);hi=std::max(hi,i);}ok&=hi-lo+1!=k;}
            if(ok){expected=p;break;}}while(std::next_permutation(p.begin(),p.end()));
        CHECK(least_permutation_avoiding_contiguous_low_sets(n,forbidden)==expected);
    }
    for(int t=0;t<1400;++t){
        int n=roll(rng,8)+1,k=roll(rng,8)+1;V a(n);for(int& x:a)x=roll(rng,30)-15;
        auto result=one_sided_add_neighbor_sort(a,k);bool ok=n!=2||a[0]<=a[1]||I(a[1])+k<=a[0];CHECK(bool(result)==ok);
        if(result){std::vector<I> q(a.begin(),a.end());U sum=0;for(auto [i,r]:result->runs){CHECK(i>=0&&i+1<n);sum+=r;for(U j=0;j<r;++j){I x=q[i];q[i]=q[i+1]+k;q[i+1]=x;}}CHECK(sum==result->count&&std::is_sorted(q.begin(),q.end()));}
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,7)+1;V p=perm(rng,n),color(n);for(int& x:color)x=roll(rng,n)+1;
        auto good=[&](V c){for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(c[i]==c[j]&&p[i]>p[j])return false;return true;};
        U expected=std::numeric_limits<U>::max();for(int mask=0;mask<(1<<n);++mask){V c=color;U cost=0;for(int i=0;i<n;++i)if(mask>>i&1){cost+=c[i];c[i]=n+1+i;}if(good(c))expected=std::min(expected,cost);}
        auto r=minimum_recolor_cost_for_adjacent_sort(p,color);CHECK(r.cost==expected&&good(r.recolored));U actual=0;for(int i=0;i<n;++i){CHECK(r.recolored[i]>=1&&r.recolored[i]<=n);actual+=r.recolored[i]!=color[i]?color[i]:0;}CHECK(actual==expected);
    }
    for(int n=1;n<=8;++n){
        auto previous=[&](const V& p){V a(n,-1);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(p[j]<p[i])a[i]=j;return a;};
        std::map<V,int> count;V p=id(n);do{++count[previous(p)];}while(std::next_permutation(p.begin(),p.end()));
        V a(n,-1);while(true){auto r=count_permutations_from_previous_smaller(a);auto it=count.find(a);CHECK(bool(r)==(it!=count.end()));if(r){CHECK(r->count==unsigned(it->second)&&previous(r->permutation)==a);detail::permutation(r->permutation);}
            int i=0;for(;i<n&&a[i]==i-1;++i)a[i]=-1;if(i==n)break;++a[i];}
    }
    for(int n=1;n<=7;++n){
        auto records=[&](V p){V a(n);int lo=n,hi=-1;for(int i=0;i<n;++i){if(p[i]<lo||p[i]>hi)a[i]=1;lo=std::min(lo,p[i]);hi=std::max(hi,p[i]);}return a;};
        std::map<V,std::vector<V>> reverse;V p=id(n);
        do{auto good=records(p);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(good[i]&&good[j]){V q=p;std::swap(q[i],q[j]);reverse[q].push_back(p);}}while(std::next_permutation(p.begin(),p.end()));
        std::set<V> seen{p};std::vector<V> queue{p};for(std::size_t h=0;h<queue.size();++h)for(auto q:reverse[queue[h]])if(seen.insert(q).second)queue.push_back(q);
        do{auto r=prefix_extrema_swap_sort(p);CHECK(bool(r)==seen.contains(p));if(r){V q=p;CHECK(r->size()<=unsigned(n*n));for(auto [i,j]:*r){auto good=records(q);CHECK(good[i]&&good[j]);std::swap(q[i],q[j]);}CHECK(std::is_sorted(q.begin(),q.end()));}}while(std::next_permutation(p.begin(),p.end()));
    }
    for(int n:{0,2,4,6,8}){
        using Key=std::pair<V,V>;std::map<Key,std::string> valid;
        for(int mask=0;mask<(1<<n);++mask)if(std::popcount(unsigned(mask))*2==n){
            std::string s(n,')');for(int i=0;i<n;++i)if(mask>>i&1)s[i]='(';
            V p=id(n),lo,hi;bool seen=false;do{int b=0;bool good=true;for(int x:p){b+=s[x]=='('?1:-1;good&=b>=0;}if(good){if(!seen)lo=p;hi=p;seen=true;}}while(std::next_permutation(p.begin(),p.end()));
            CHECK(seen);valid[{lo,hi}]=s;CHECK(brackets_from_extreme_reading_orders(lo,hi)==s);
        }
        for(int t=0;t<400;++t){V lo=perm(rng,n),hi=perm(rng,n);auto r=brackets_from_extreme_reading_orders(lo,hi);CHECK(bool(r)==valid.contains({lo,hi}));if(r)CHECK(*r==valid[{lo,hi}]);}
    }
    for(int n=2;n<=5;++n)for(int m=1;m<n;++m){
        std::map<V,int> d;std::vector<V> queue;V p=id(n);do{d[p]=0;queue.push_back(p);}while(std::next_permutation(p.begin(),p.end()));
        for(std::size_t h=0;h<queue.size();++h)for(int mask=0;mask<(1<<n);++mask)if(std::popcount(unsigned(mask))==m){V q=queue[h];for(int i=0;i<n;++i)if(mask>>i&1)q[i]=(q[i]+n-1)%n;if(d.try_emplace(q,d[queue[h]]+1).second)queue.push_back(q);}
        V a(n);while(true){auto r=minimum_modular_increments_to_permutation(a,m);auto it=d.find(a);CHECK(bool(r)==(it!=d.end()));if(r){CHECK(r->rounds==unsigned(it->second));U sum=0;std::set<U> residues;for(int i=0;i<n;++i){CHECK(r->increments[i]<=r->rounds);sum+=r->increments[i];residues.insert((a[i]+r->increments[i])%n);}CHECK(sum==r->rounds*m&&residues.size()==unsigned(n));}
            int i=0;for(;i<n&&a[i]==n-1;++i)a[i]=0;if(i==n)break;++a[i];}
    }
    for(int t=0;t<700;++t){
        int n=roll(rng,8),k=roll(rng,6)+1;V a(n);for(int& x:a)x=roll(rng,7)-3;
        std::set<V> seen{a};std::vector<V> queue{a};
        for(std::size_t h=0;h<queue.size();++h)for(int j=1;j<n;++j)if((queue[h][j-1]+queue[h][j])%k==0){V q=queue[h];std::swap(q[j-1],q[j]);if(seen.insert(q).second)queue.push_back(q);}
        CHECK(count_divisible_sum_neighbor_swap_results(a,k)==seen.size());
    }
    for(int n=0;n<=8;++n){
        V p=id(n);std::array<U,4> answer{};do{V a=id(n);U k=0;do{++k;for(int& x:a)x=p[x];}while(!std::is_sorted(a.begin(),a.end()));U power=1;for(int i=0;i<4;++i){answer[i]+=power;power*=k;}}while(std::next_permutation(p.begin(),p.end()));
        for(int k=0;k<4;++k)CHECK(sum_permutation_order_powers(n,k)==answer[k]%998244353);
    }
    for(int t=0;t<280;++t){
        int n=roll(rng,7)+1;V a(n);for(int& x:a)x=roll(rng,6);std::vector<Swap> edges;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(roll(rng,3)==0)edges.emplace_back(i,j);
        using S=std::pair<V,bool>;std::set<S> seen{S{a,false}};std::vector<S> queue{S{a,false}};
        for(std::size_t h=0;h<queue.size();++h)for(auto [i,j]:edges){S q=queue[h];std::swap(q.first[i],q.first[j]);q.second=!q.second;if(seen.insert(q).second)queue.push_back(q);}
        U count=0;for(auto& q:seen)count+=!q.second;CHECK(count_saturated_even_edge_swap_orbit(a,edges)==(edges.empty()?0:count));
    }
    for(int n=1;n<=8;++n)for(int k=1;k<=n+1;++k){
        V p=id(n);std::vector<std::uint32_t> expected(n);do{int count=0;for(int i=1;i<n;++i)count+=std::abs(p[i]-p[i-1])==k;++expected[count];}while(std::next_permutation(p.begin(),p.end()));
        CHECK(count_neighbor_difference_histogram(n,k)==expected);
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,7);V upper(n);for(int& x:upper)x=roll(rng,5)+1;std::sort(upper.begin(),upper.end());
        V a(n,1);U count=0;while(true){count+=inv(a)%2;int i=0;for(;i<n&&a[i]==upper[i];++i)a[i]=1;if(i==n)break;++a[i];}
        CHECK(count_odd_inversion_arrays(upper)==count);
    }
    for(int t=0;t<450;++t){int n=roll(rng,9);V a(n);for(int& x:a)x=roll(rng,3);
        for(bool adjacent:{false,true}){
            std::map<V,int> dist{{a,0}};std::vector<V> queue{a};
            for(std::size_t h=0;h<queue.size();++h)for(int i=0;i<n;++i)for(int j=i+1;j<n&&(!adjacent||j==i+1);++j){V q=queue[h];std::swap(q[i],q[j]);if(dist.try_emplace(q,dist[queue[h]]+1).second)queue.push_back(q);}
            for(int k=0;k<=9;++k){U c=0;for(auto& [q,d]:dist){(void)q;c+=d<=k;}CHECK((adjacent?count_three_label_adjacent_swap_ball(a,k):count_three_label_arbitrary_swap_ball(a,k))==c);}
        }
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,8)+1;std::vector<Swap> edges;for(int i=1;i<n;++i)edges.emplace_back(i,roll(rng,i));
        V p=id(n);std::set<V> result;
        auto enumerate=[&](auto&&self,V q,unsigned used)->void{result.insert(q);for(unsigned i=0;i<edges.size();++i)if(!(used>>i&1U)){auto [l,r]=edges[i];std::swap(q[l],q[r]);self(self,q,used|(1U<<i));std::swap(q[l],q[r]);}};
        enumerate(enumerate,p,0);CHECK(count_single_use_tree_edge_swaps(n,edges)==result.size());
    }
    for(int t=0;t<300;++t){
        int n=roll(rng,10),len=roll(rng,6)+1;std::vector<V> p(n);std::vector<std::uint32_t> rewards(n);for(int i=0;i<n;++i){p[i]=perm(rng,len);rewards[i]=roll(rng,9);}
        std::map<V,U> dp{{id(len),0}};for(int i=0;i<n;++i){std::map<V,U> next;for(auto [q,cost]:dp){next[q]=std::max(next[q],cost+(q==p[i]?rewards[i]:0));for(int j=1;j<len;++j){V v=q;std::swap(v[j-1],v[j]);next[v]=std::max(next[v],cost+(v==p[i]?rewards[i]:0));}}dp.swap(next);}
        U expected=0;for(auto&[q,value]:dp){(void)q;expected=std::max(expected,value);}
        auto r=maximum_timed_permutation_rewards(p,rewards,len);CHECK(r.reward==expected);U sum=0;V prior=id(len);int last=-1;for(int i:r.event_indices){V q=prior;auto pos=move_detail::inverse(p[i]);for(int& x:q)x=pos[x];CHECK(inv(q)<=U(i-last));last=i;prior=p[i];sum+=rewards[i];}CHECK(sum==expected);
    }
    for(int t=0;t<260;++t){
        int n=roll(rng,8);V a(n);for(int& x:a)x=roll(rng,10)+1;std::sort(a.begin(),a.end());V p=a;std::set<V> seen;std::optional<V> expected;
        do{if(seen.contains(p))continue;std::vector<V> q{p};seen.insert(p);V largest=p;for(std::size_t h=0;h<q.size();++h){largest=std::max(largest,q[h]);for(int i=1;i<n;++i)if(std::gcd(q[h][i-1],q[h][i])==1){V v=q[h];std::swap(v[i-1],v[i]);if(seen.insert(v).second)q.push_back(v);}}
            if(!expected||largest<*expected)expected=largest;}while(std::next_permutation(p.begin(),p.end()));
        CHECK(minimax_coprime_neighbor_swap_order(a)==*expected);
    }
    for(int t=0;t<3000;++t){
        int n=roll(rng,12);V a(n);for(int& x:a)x=roll(rng,15)-7;
        std::set<Swap> visited;auto solve=[&](auto&&self,int l,int r,int lo,int hi)->int{
            if(!visited.insert({l,r}).second)return 0;
            int ans=n-r+l;if(l>=r)return ans;
            if(a[l]<lo||a[l]>hi)ans=std::max(ans,self(self,l+1,r,std::min(lo,a[l]),std::max(hi,a[l])));
            if(a[r-1]<lo||a[r-1]>hi)ans=std::max(ans,self(self,l,r-1,std::min(lo,a[r-1]),std::max(hi,a[r-1])));
            return ans;
        };
        int expected=0;if(n){expected=solve(solve,1,n,a[0],a[0]);expected=std::max(expected,solve(solve,0,n-1,a[n-1],a[n-1]));}
        CHECK(max_increasing_two_deque_transfers(a)==expected);
    }
    for(int n=1;n<=7;++n){V threshold(n);
        while(true){V p=id(n),expected(n,n);do{int cost=0;for(int i=0;i<n;++i){int c=0;for(int j=0;j<i;++j)c+=p[j]>p[i];cost+=c<threshold[i];}for(int k=0;k<lis(p);++k)expected[k]=std::min(expected[k],cost);}while(std::next_permutation(p.begin(),p.end()));
            CHECK(minimum_lis_cost_with_inversion_thresholds(threshold)==expected);
            if(n==7)break;
            int i=0;for(;i<n&&threshold[i]==i;++i)threshold[i]=0;if(i==n)break;++threshold[i];}
    }
    for(int t=0;t<350;++t){int n=roll(rng,7)+1;V a(n),p=id(n),expected(n,n);for(int i=0;i<n;++i)a[i]=roll(rng,i+1);
        do{int cost=0;for(int i=0;i<n;++i){int c=0;for(int j=0;j<i;++j)c+=p[j]>p[i];cost+=c<a[i];}for(int k=0;k<lis(p);++k)expected[k]=std::min(expected[k],cost);}while(std::next_permutation(p.begin(),p.end()));CHECK(minimum_lis_cost_with_inversion_thresholds(a)==expected);}
    std::cout<<"perm2_06 independent assertions: "<<checks<<"\n";
}
