#include "../daily/algorithm/PermutationAdvancedProcessQueries.hpp"
#include "../daily/algorithm/PermutationRankAndMergePlans.hpp"
#include "../daily/algorithm/PermutationLocalRearrangementQueries.hpp"
#include <algorithm>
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
V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}
int roll(std::mt19937&r,int n){return int(r()%unsigned(n));}
V perm(std::mt19937& r,int n){V p=id(n);std::shuffle(p.begin(),p.end(),r);return p;}
U inv(const V&a){U v=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)v+=a[i]>a[j];return v;}
int main(){
    std::mt19937 rng(489372);
    for(int n=1;n<=7;++n)for(int m=1;m<=n;++m){
        V p=id(n);std::vector<V> states;do{states.push_back(p);}while(std::next_permutation(p.begin(),p.end()));
        for(int step=0;step<=2*n+1;++step){
            std::map<V,unsigned> counts;for(auto& x:states)++counts[x];
            do{CHECK(count_cyclic_window_sort_preimages(p,m,step)==counts[p]);}while(std::next_permutation(p.begin(),p.end()));
            for(auto& x:states){V w;for(int j=0;j<m;++j)w.push_back(x[(step+j)%n]);std::sort(w.begin(),w.end());for(int j=0;j<m;++j)x[(step+j)%n]=w[j];}
        }
    }
    for(int n=1;n<=7;++n)for(int t=0;t<8;++t){
        ComparatorSortingInputCounter counter(n);V p=id(n);std::vector<V> states;
        do{states.push_back(p);}while(std::next_permutation(p.begin(),p.end()));
        CHECK(counter.count()==1);
        for(int q=0;q<80&&n>=2;++q){int l=roll(rng,n-1),r=l+1+roll(rng,n-l-1);U expected=0;
            for(auto& x:states){if(x[l]>x[r])std::swap(x[l],x[r]);expected+=std::is_sorted(x.begin(),x.end());}
            CHECK(counter.compare_exchange(l,r)==expected);
        }
    }
    for(int n=0;n<=6;++n){
        V goal=id(n);std::map<V,U> d,dw;std::vector<V> q{goal};d[goal]=0;
        using State=std::pair<U,V>;std::priority_queue<State,std::vector<State>,std::greater<State>> pq;pq.emplace(0,goal);dw[goal]=0;
        auto legal=[](const V& v,int l,int r){for(int i=l+1;i<r;++i)if(v[i]!=i)return false;return true;};
        for(std::size_t h=0;h<q.size();++h)for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(legal(q[h],l,r)){
            auto v=q[h];std::swap(v[l],v[r]);if(d.try_emplace(v,d[q[h]]+1).second)q.push_back(v);
        }
        while(!pq.empty()){auto [cost,v]=pq.top();pq.pop();if(dw[v]!=cost)continue;
            for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(legal(v,l,r)){auto x=v;std::swap(x[l],x[r]);U c=cost+r-l;
                if(!dw.contains(x)||c<dw[x]){dw[x]=c;pq.emplace(c,x);}}
        }
        for(auto a:q){auto costs=minimum_fixed_gap_swap_costs(a);CHECK(costs.count==d[a]&&costs.distance_cost==dw[a]);
            auto moves=minimum_fixed_gap_sort(a);CHECK(moves.size()==costs.count);U price=0;
            for(auto [l,r]:moves){CHECK(legal(a,l,r));price+=r-l;std::swap(a[l],a[r]);}CHECK(a==goal&&price==costs.distance_cost);}
    }
    for(int n=1;n<=7;++n){
        V p=id(n);do{
            std::vector<V> best(n+1);
            for(unsigned mask=0;mask<(1U<<(n-1));++mask){
                std::vector<Interval> blocks;int l=0;for(int i=1;i<=n;++i)if(i==n||(mask>>(i-1)&1U)){blocks.emplace_back(l,i);l=i;}
                std::sort(blocks.begin(),blocks.end(),[&](auto a,auto b){return p[a.first]>p[b.first];});V values;
                for(auto [l,r]:blocks)values.insert(values.end(),p.begin()+l,p.begin()+r);
                int k=int(blocks.size());if(best[k].empty()||values<best[k])best[k]=values;
            }
            for(int k=1;k<=n;++k){auto x=minimum_worst_block_reorder(p,k);CHECK(x.values==best[k]);CHECK(x.block_starts.size()==unsigned(k)&&x.block_starts.front()==0);}
        }while(std::next_permutation(p.begin(),p.end()));
    }
    for(int n=2;n<=6;++n) {
        V init(n);for(int i=0;i<n;++i)init[i]=1<<i;std::set<V> states{init};
        for(int len=n;len>1;--len){
            std::set<V> next;for(auto p:states)do{V x;for(int i=1;i<len;++i)x.push_back(p[i]^p[i-1]);std::sort(x.begin(),x.end());next.insert(x);}while(std::next_permutation(p.begin(),p.end()));
            states=std::move(next);
        }
        for(int t=0;t<200;++t){std::vector<U> a(n);for(U& x:a)x=rng();U expected=0;
            for(auto& state:states){U x=0;for(int i=0;i<n;++i)if(state[0]>>i&1)x^=a[i];expected=std::max(expected,x);}CHECK(maximum_rearranged_adjacent_xor_pyramid(a)==expected);}
    }
    for(int t=0;t<350;++t){
        int n=roll(rng,8);std::vector<ArbitraryPairMaximumConstraint> edges;auto p=perm(rng,n);
        if(n>=2)for(int j=roll(rng,12);j--;){int l=roll(rng,n-1),r=l+1+roll(rng,n-l-1),v=t%2?std::max(p[l],p[r]):roll(rng,n);edges.push_back({l,r,v});}
        V q=id(n);U expected=0;auto good=[&](const V& a){for(auto [i,j,m]:edges)if(std::max(a[i],a[j])!=m)return false;return true;};
        do{expected+=good(q);}while(std::next_permutation(q.begin(),q.end()));
        for(unsigned mod:{1U,6U,998244353U}){auto out=count_arbitrary_pair_maximum_permutations(n,edges,mod);CHECK(bool(out)==(expected!=0));if(out){CHECK(out->count==expected%mod&&good(out->permutation));auto a=out->permutation;std::sort(a.begin(),a.end());CHECK(a==id(n));}}
    }
    for(int t=0;t<350;++t){
        int n=roll(rng,10),q=roll(rng,20);V a(n);for(int& x:a)x=roll(rng,6)-3;
        std::vector<RangeThresholdShuffleQuery> queries;for(int i=0;i<q;++i){int l=roll(rng,n+1),r=l+roll(rng,n-l+1);queries.push_back({l,r,roll(rng,10)-5});}
        auto answer=range_threshold_shuffle_counts(a,queries);
        for(int i=0;i<q;++i){auto [l,r,x]=queries[i];V b;for(int j=l;j<r;++j)if(a[j]<x)b.push_back(a[j]);std::sort(b.begin(),b.end());U c=0;do{++c;}while(std::next_permutation(b.begin(),b.end()));CHECK(answer[i]==c);}
    }
    for(int t=0;t<600;++t){
        int n=1+roll(rng,9),m=1+roll(rng,9);V a=perm(rng,12),b=perm(rng,12);a.resize(n);b.resize(m);
        int period=std::lcm(n,m),k=1+roll(rng,100);V miss;for(int i=0;i<period;++i)if(a[i%n]!=b[i%m])miss.push_back(i+1);
        auto got=kth_periodic_word_mismatch(a,b,k);CHECK(bool(got)==!miss.empty());if(got)CHECK(*got==U((k-1)/int(miss.size())*period+miss[(k-1)%miss.size()]));
    }
    for(int n=1;n<=8;++n){
        std::map<std::pair<int,int>,U> counts;V p=id(n);
        do{
            for(int x=0;x<n;++x){int l=0,r=n;
                while(l<r){int mid=l+(r-l)/2;if(p[mid]<=x)l=mid+1;else r=mid;}
                if(l>0&&p[l-1]==x)++counts[{x,int(std::find(p.begin(),p.end(),x)-p.begin())}];}
        }while(std::next_permutation(p.begin(),p.end()));
        for(int x=0;x<n;++x)for(int i=0;i<n;++i)CHECK(count_binary_search_success_permutations(n,x,i)==counts[{x,i}]);
        U rank=0;do{bool ok=true;for(int i=1;i<n;++i)ok&=p[i]>=p[i-1]-1;if(ok){++rank;CHECK(kth_layered_almost_sorted_permutation(n,rank)==p);}}while(std::next_permutation(p.begin(),p.end()));
        CHECK(!kth_layered_almost_sorted_permutation(n,rank+1));
    }
    for(int n=2;n<=7;++n){
        V sorted=id(n);std::map<V,int> d;std::vector<V> q;
        for(int i=0;i<n-1;++i){auto p=sorted;std::swap(p[i],p[i+1]);q.push_back(p);d[p]=0;}
        for(std::size_t h=0;h<q.size();++h)for(int l=0;l<n;++l)for(int r=l+1;r<n;++r){auto p=q[h];std::swap(p[l],p[r]);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}
        for(auto p:q){auto result=minimum_arbitrary_swaps_to_one_inversion(p);CHECK(result&&result->swaps.size()==unsigned(d[p]));
            for(auto [l,r]:result->swaps)std::swap(p[l],p[r]);
            CHECK(inv(p)==1);}
    }
    for(int n=1;n<=1000;++n){
        V a=square_index_sum_permutation(n),b=maximize_distinct_circular_gcds(n),sorted=a;std::sort(sorted.begin(),sorted.end());CHECK(sorted==id(n));
        for(int i=0;i<n;++i){int sum=i+a[i],root=int(std::sqrt(double(sum)));CHECK(root*root==sum);}
        std::set<int> gcd;for(int i=0;i<n;++i)gcd.insert(std::gcd(b[i],b[(i+1)%n]));CHECK(gcd.size()==unsigned(std::max(1,n/2)));
        std::sort(b.begin(),b.end());for(int i=0;i<n;++i)CHECK(b[i]==i+1);
    }
    for(int n=0;n<=8;++n){
        V p=id(n);U mirror_total=0;int best=0;
        auto reset=[](const V& a){int x=0;for(int p:a)x=x<p?x+p:0;return x;};
        do{
            auto schedule=increasing_suffix_add_sort_schedule(p);V a=p;
            for(int t=0;t<n;++t){CHECK(schedule[t]>=0&&schedule[t]<n);for(int i=schedule[t];i<n;++i)a[i]+=t+1;}
            CHECK(std::is_sorted(a.begin(),a.end()));
            if(n){V a=p;for(int&x:a)++x;best=std::max(best,reset(a));}
            a=p;a.insert(a.end(),p.rbegin(),p.rend());mirror_total+=inv(a);
        }while(std::next_permutation(p.begin(),p.end()));
        if(n)CHECK(reset(maximize_resetting_accumulator(n))==best);
        for(unsigned mod:{1U,6U,1000000007U})CHECK(sum_reversed_concatenation_inversions(n,mod)==mirror_total%mod);
    }
    for(int t=0;t<200;++t){
        int n=roll(rng,8);V a(n);for(int& x:a)x=roll(rng,5);std::set<V> middle{V{}};
        for(int i=n-1;i>=0;--i){std::set<V> next;for(auto& v:middle){
            int l=int(v.size()/2),r=int((v.size()+1)/2);for(int j=l;j<=r;++j){auto w=v;w.insert(w.begin()+j,a[i]);next.insert(w);}}
            middle=std::move(next);}
        std::set<V> outputs;
        for(auto b:middle){auto dfs=[&](auto&& self,V v,V prefix)->void{
            if(v.empty()){outputs.insert(prefix);return;}
            int l=int((v.size()-1)/2),r=int(v.size()/2);for(int i=l;i<=r;++i){V q=v,p=prefix;p.push_back(q[i]);q.erase(q.begin()+i);self(self,q,p);}};
            dfs(dfs,b,{});
        }
        CHECK(least_middle_insert_extract_order(a)==*outputs.begin());
        for(auto& p:outputs)CHECK(middle_insert_extract_reachable(a,p));
        auto b=a;std::shuffle(b.begin(),b.end(),rng);CHECK(middle_insert_extract_reachable(a,b)==outputs.contains(b));
    }
    for(int t=0;t<220;++t){
        int n=roll(rng,8);std::vector<Swap> a(n);for(auto& [x,y]:a){x=roll(rng,3);y=roll(rng,4);}V p=id(n);U expect=0;
        do{bool first=true,second=true;for(int i=1;i<n;++i){first&=a[p[i-1]].first<=a[p[i]].first;second&=a[p[i-1]].second<=a[p[i]].second;}expect+=!first&&!second;}while(std::next_permutation(p.begin(),p.end()));
        CHECK(count_orders_unsorted_in_both_coordinates(a)==expect);
    }
    for(int n=0;n<=8;++n)for(int t=0;t<100;++t){
        V p=perm(rng,n);int k=roll(rng,n+1);bool possible=false;
        auto merge=[](const V& a,const V& b){V out;std::size_t i=0,j=0;while(i<a.size()||j<b.size()){if(j==b.size()||(i<a.size()&&a[i]<b[j]))out.push_back(a[i++]);else out.push_back(b[j++]);}return out;};
        for(unsigned mask=0;mask<(1U<<n);++mask)if(std::popcount(mask)==k){V a,b;for(int i=0;i<n;++i)((mask>>i&1U)?a:b).push_back(p[i]);possible|=merge(a,b)==p;}
        auto answer=unmerge_by_smaller_head(p,k);CHECK(bool(answer)==possible);if(answer){CHECK(answer->first.size()==unsigned(k)&&merge(answer->first,answer->second)==p);}
    }
    for(int t=0;t<250;++t){
        int n=2+roll(rng,5),m=2+roll(rng,n-1),d=1+roll(rng,n);auto p=perm(rng,n),a=perm(rng,n);a.resize(m);
        auto bad=[&](const V& v){for(int i=1;i<m;++i){int l=int(std::find(v.begin(),v.end(),a[i-1])-v.begin()),r=int(std::find(v.begin(),v.end(),a[i])-v.begin());if(l>=r||r-l>d)return true;}return false;};
        std::map<V,int> dist;std::vector<V> q{p};dist[p]=0;int goal=-1;
        for(std::size_t h=0;h<q.size();++h){auto v=q[h];if(bad(v)){goal=dist[v];break;}for(int i=0;i<n-1;++i){auto z=v;std::swap(z[i],z[i+1]);if(dist.try_emplace(z,dist[v]+1).second)q.push_back(z);}}
        auto path=minimum_adjacent_swaps_to_break_bounded_subsequence(p,a,d);CHECK(path&&path->size()==unsigned(goal));
        for(int i:*path)std::swap(p[i],p[i+1]);
        CHECK(bad(p));
    }
    for(int t=0;t<220;++t){
        int n=roll(rng,8);auto p=perm(rng,n);V flags(n),q=id(n);for(int& x:flags)x=roll(rng,2);
        auto score=[&](const V& q){int s=0;
            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(flags[i]>flags[j]&&q[i]<q[j])return 1000000;
            for(int i=0;i<n;++i)s+=std::abs(q[i]-p[i]);
            return s;};
        int best=1000000;do{best=std::min(best,score(q));}while(std::next_permutation(q.begin(),q.end()));
        auto got=minimum_l1_priority_reranking(p,flags);CHECK(score(got)==best);
    }
    for(int t=0;t<800;++t){
        int n=roll(rng,13);V a(n);for(int& x:a)x=1+roll(rng,20);auto alive=id(n);V out;std::size_t current=0;std::optional<int> prev;int nochange=0;
        while(!alive.empty()&&nochange<=int(alive.size())){
            int i=alive[current],value=a[i];if(prev&&std::gcd(*prev,value)==1){out.push_back(i);alive.erase(alive.begin()+std::ptrdiff_t(current));if(alive.empty())break;current%=alive.size();prev.reset();nochange=0;}
            else{prev=value;current=(current+1)%alive.size();++nochange;}
        }
        CHECK(circular_coprime_erasure_order(a)==out);
    }
    for(int n=0;n<=10;++n){
        std::set<V> valid;
        for(int mask=0;mask<(1<<n);++mask){V a(n),s(n);for(int i=0;i<n;++i)a[i]=(mask>>i)&1;
            for(int k=1;k<=n;++k){V b=a;std::sort(b.begin(),b.begin()+k);for(int i=0;i<n;++i)s[i]+=b[i];}
            valid.insert(s);CHECK(binary_array_from_prefix_sort_sums(s)==a);
        }
        for(int t=0;t<60;++t){V s(n);for(int& x:s)x=roll(rng,n+1);CHECK(bool(binary_array_from_prefix_sort_sums(s))==valid.contains(s));}
    }
    for(int n=1;n<=8;++n){
        V goal=id(2*n);std::map<V,int> d;std::vector<V> q{goal};d[goal]=0;
        auto move=[&](V p,int t){if(t==0){for(int i=0;i<2*n;i+=2)std::swap(p[i],p[i+1]);}else for(int i=0;i<n;++i)std::swap(p[i],p[n+i]);return p;};
        for(std::size_t h=0;h<q.size();++h)for(int t=0;t<2;++t){auto p=move(q[h],t);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}
        for(int t=0;t<200;++t){V p=t%2?perm(rng,2*n):q[roll(rng,int(q.size()))];auto out=minimum_global_pair_half_swap_sort(p);CHECK(bool(out)==d.contains(p));
            if(out){CHECK(out->size()==unsigned(d[p]));for(int k:*out)p=move(p,k);CHECK(p==goal);}}
    }
    for(int t=0;t<250;++t){
        int n=roll(rng,9);V a(n);for(int& x:a)x=roll(rng,20)-10;std::sort(a.begin(),a.end());
        auto cost=[](const V& x){U ans=0;int l=100000000,r=-100000000;for(int v:x){l=std::min(l,v);r=std::max(r,v);ans+=r-l;}return ans;};
        U best=100000000;auto b=a;do{best=std::min(best,cost(b));}while(std::next_permutation(b.begin(),b.end()));
        auto out=minimum_prefix_span_sum_reorder(a);CHECK(out.cost==best&&cost(out.values)==best);std::sort(out.values.begin(),out.values.end());CHECK(out.values==a);
    }
    std::cout<<"perm2_05 independent assertions: "<<checks<<"\n";
}
