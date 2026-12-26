#include "../daily/algorithm/PermutationStructuralOptimization.hpp"
#include "../daily/algorithm/PermutationWeightedCounting.hpp"
#include "../daily/algorithm/PermutationConstructiveProfiles.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;using M=std::uint32_t;
static U checks=0;
#define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<"check at "<<__LINE__<<" failed\n";std::abort();}}while(false)
V identity(int n){V a(n);std::iota(a.begin(),a.end(),0);return a;}
int roll(std::mt19937& r,int n){return int(r()%unsigned(n));}
V perm(std::mt19937& r,int n){auto a=identity(n);std::shuffle(a.begin(),a.end(),r);return a;}
U inv(const V& a,bool weighted=false){U ret=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)if(a[i]>a[j])ret+=weighted?j-i:1;return ret;}
int lis(const V& a){V d;for(int x:a){auto it=std::lower_bound(d.begin(),d.end(),x);if(it==d.end())d.push_back(x);else *it=x;}return int(d.size());}
int gap_lis(const V& a){V d;for(int i=1;i<int(a.size());++i)d.push_back(std::abs(a[i]-a[i-1]));return lis(d);}
int beauty(const V&a){V b=a;std::reverse(b.begin(),b.end());return std::min(lis(a),lis(b));}
V records(const V& a){int n=int(a.size());V out;for(int t=0;t<n;++t){int max=-1,c=0;for(int j=0;j<n;++j){int x=a[(n-t+j)%n];if(x>max){max=x;++c;}}out.push_back(c);}return out;}
int main(){
    std::mt19937 rng(218379);
    // Literal cut count of each source-index order (all possible final arrangements).
    for(int t=0;t<160;++t){
        int n=roll(rng,8),c=roll(rng,16);std::vector<I> a(n),b(n);
        for(auto& x:a)x=roll(rng,21)-10;
        for(auto& x:b)x=roll(rng,21)-10;
        V p=identity(n);I best=1000000;
        do{I cost=0;for(int i=0;i<n;++i){cost+=std::abs(a[p[i]]-b[i]);if(i>0&&p[i]!=p[i-1]+1)cost+=c;}best=std::min(best,cost);}while(std::next_permutation(p.begin(),p.end()));
        auto result=minimum_cut_reorder_edit_cost(a,b,c);CHECK(result.cost==best);
        V positions;for(auto [l,r]:result.block_order){CHECK(0<=l&&l<r&&r<=n);for(int i=l;i<r;++i)positions.push_back(i);}
        auto sorted=positions;std::sort(sorted.begin(),sorted.end());CHECK(sorted==identity(n));
        I witness=I(std::max(0,int(result.block_order.size())-1))*c;
        for(int i=0;i<n;++i)witness+=std::abs(a[positions[i]]-b[i]);
        CHECK(witness==best);
    }
    // Directed edges for rotating any interval by exactly one step, computed
    // across the entire permutation graph by reverse-direction Bellman-Ford.
    for(int n=1;n<=6;++n)for(int trial=0;trial<4;++trial){
        U ca=roll(rng,9),cb=roll(rng,9);std::map<V,U> dist;V p=identity(n);
        do{dist[p]=p==identity(n)?0:1000000;}while(std::next_permutation(p.begin(),p.end()));
        for(std::size_t rep=0;rep<dist.size();++rep){bool change=false;
            for(auto& [v,d]:dist)for(int l=0;l<n;++l)for(int r=l+2;r<=n;++r){
                V b=v;std::rotate(b.begin()+l,b.begin()+l+1,b.begin()+r);U next=dist[b]+ca;
                if(next<d){d=next;change=true;}
                b=v;std::rotate(b.begin()+l,b.begin()+r-1,b.begin()+r);next=dist[b]+cb;
                if(next<d){d=next;change=true;}
            }
            if(!change)break;
        }
        for(auto const& [v,d]:dist){auto result=minimum_directional_rotation_sort(v,ca,cb);CHECK(result.cost==d);
            CHECK(std::is_sorted(result.unmoved_values.begin(),result.unmoved_values.end()));}
    }
    for(int t=0;t<300;++t){
        int n=roll(rng,8);V p=perm(rng,n),q=perm(rng,n);std::vector<V> aa,bb;V x=identity(n);
        do{
            bool a=true,b=true;for(int i=0;i<n;++i){a&=x[i]==i||x[i]==p[i];b&=x[i]==i||x[i]==q[i];}if(a)aa.push_back(x);if(b)bb.push_back(x);
        }while(std::next_permutation(x.begin(),x.end()));
        int best=0;for(auto& a:aa)for(auto& b:bb){int c=0;for(int i=0;i<n;++i)c+=a[i]!=b[i];best=std::max(best,c);}
        auto out=maximum_cycle_choice_hamming_distance(p,q);CHECK(out.distance==best);
        CHECK(std::find(aa.begin(),aa.end(),out.first)!=aa.end());CHECK(std::find(bb.begin(),bb.end(),out.second)!=bb.end());
        int c=0;for(int i=0;i<n;++i)c+=out.first[i]!=out.second[i];CHECK(c==best);
    }
    for(int n=1;n<=7;++n){
        std::vector<std::pair<V,int>> goals;
        for(unsigned mask=0;mask<(1U<<(n-1));++mask){V a;for(int x=0;x<n-1;++x)if(mask>>x&1U)a.push_back(x);int peak=int(a.size());a.push_back(n-1);
            for(int x=n-2;x>=0;--x)if(!(mask>>x&1U))a.push_back(x);
            goals.emplace_back(a,peak);
        }
        V p=identity(n);
        do{
            std::vector<U> best(n,1000000);U min=1000000;
            for(auto& [a,k]:goals){V pos(n),relative(n);for(int i=0;i<n;++i)pos[a[i]]=i;for(int i=0;i<n;++i)relative[i]=pos[p[i]];
                U d=inv(relative);best[k]=std::min(best[k],d);min=std::min(min,d);}
            auto out=minimum_adjacent_mountain_swaps(p);CHECK(out.count==min);
            for(int k=0;k<n;++k){auto m=minimum_adjacent_mountain_swaps(p,k);CHECK(m.count==best[k]);
                V pos(n),relative(n);for(int i=0;i<n;++i)pos[m.mountain[i]]=i;for(int i=0;i<n;++i)relative[i]=pos[p[i]];CHECK(inv(relative)==m.count);
                CHECK(m.mountain[k]==n-1);
            }
        }while(std::next_permutation(p.begin(),p.end()));
    }
    for(int n=1;n<=7;++n){
        std::map<V,int> d;std::vector<V> q;
        for(int s=0;s<n;++s){auto p=identity(n);std::rotate(p.begin(),p.begin()+s,p.end());d[p]=0;q.push_back(p);}
        for(std::size_t h=0;h<q.size();++h)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto p=q[h];std::swap(p[i],p[j]);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}
        for(auto a:q){auto result=minimum_circular_arbitrary_sort(a);CHECK(result.swaps.size()==unsigned(d[a]));
            for(auto [i,j]:result.swaps){CHECK(i>=0&&i<n&&j>=0&&j<n&&i!=j);std::swap(a[i],a[j]);}
            for(int i=0;i<n;++i)CHECK(a[i]==(i+result.shift)%n);
        }
    }
    for(int n=1;n<=10;++n)for(int t=0;t<80;++t){
        V a(n);for(int& x:a)x=roll(rng,41)-20;int sum=std::accumulate(a.begin(),a.end(),0);
        bool feasible=false;
        for(int op=0;op<=1;++op)feasible|=(sum+op*n*(n+1)/2)%n==0;
        auto out=equalize_by_permutation_additions(a);CHECK(bool(out)==feasible);
        if(out){std::vector<I> b(a.begin(),a.end());for(auto p:*out){auto s=p;std::sort(s.begin(),s.end());auto goal=identity(n);for(int& x:goal)++x;CHECK(s==goal);for(int i=0;i<n;++i)b[i]+=p[i];}
            CHECK(std::all_of(b.begin(),b.end(),[&](I x){return x==b[0];}));}
    }
    for(int t=0;t<250;++t){
        int n=roll(rng,9);V a=perm(rng,n);for(int& x:a)if(roll(rng,2))x=-1;
        V p=identity(n);int best=n+1;
        do{bool ok=true;for(int i=0;i<n;++i)if(a[i]>=0&&a[i]!=p[i])ok=false;if(ok){int c=0;for(int i=1;i<n;++i)c+=(p[i]^p[i-1])&1;best=std::min(best,c);}}while(std::next_permutation(p.begin(),p.end()));
        auto out=minimum_parity_change_completion(a);CHECK(out&&out->changes==best);auto s=out->permutation;std::sort(s.begin(),s.end());CHECK(s==identity(n));
        int c=0;for(int i=0;i<n;++i){CHECK(a[i]<0||a[i]==out->permutation[i]);if(i)c+=(out->permutation[i]^out->permutation[i-1])&1;}CHECK(c==best);
    }
    // Explicitly enumerate every source, sweep once, and count compatible observations.
    for(int n=0;n<=8;++n){
        std::vector<V> after;V p=identity(n);
        do{V q=p;for(int i=1;i<n;++i)if(q[i]<q[i-1])std::swap(q[i],q[i-1]);after.push_back(q);}while(std::next_permutation(p.begin(),p.end()));
        for(int t=0;t<100;++t){V q=perm(rng,n);for(int& x:q)if(roll(rng,2))x=-1;U expected=0;
            for(auto& a:after){bool ok=true;for(int i=0;i<n;++i)ok&=q[i]==-1||q[i]==a[i];expected+=ok;}
            for(M mod:{1U,6U,998244353U,~0U})CHECK(count_partial_bubble_sweep_preimages(q,mod)==expected%mod);
        }
    }
    // Every completion produces a projected vector of pair minima; deduplicate explicitly.
    for(int n=0;n<=4;++n)for(int t=0;t<130;++t){
        V a=perm(rng,2*n),p=identity(2*n);for(int& x:a)if(roll(rng,3))x=-1;
        std::set<V> outputs;
        do{bool ok=true;for(int i=0;i<2*n;++i)ok&=a[i]<0||a[i]==p[i];if(ok){V b;for(int i=0;i<2*n;i+=2)b.push_back(std::min(p[i],p[i+1]));outputs.insert(b);}}while(std::next_permutation(p.begin(),p.end()));
        for(M mod:{6U,998244353U,1000000007U})CHECK(count_partial_pair_minimum_projections(a,mod)==outputs.size()%mod);
    }
    for(int n=0;n<=6;++n)for(int t=0;t<50;++t){
        V a=perm(rng,n);int steps=roll(rng,4);
        auto dfs=[&](auto&& self,V p,int k)->U{if(!k)return inv(p,true);U ans=0;
            for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){V q=p;std::reverse(q.begin()+l,q.begin()+r);ans+=self(self,q,k-1);}
            return ans;};
        U expected=dfs(dfs,a,steps);
        for(M mod:{1U,2U,6U,998244353U,~0U})CHECK(summed_distance_weighted_inversions_after_reversals(a,steps,mod)==expected%mod);
    }
    for(int t=0;t<350;++t){
        int n=roll(rng,8),k=1+roll(rng,4),steps=roll(rng,7);std::vector<U> a(n),b;
        int range=1;for(int j=0;j<k;++j)range*=10;
        for(auto& x:a)x=roll(rng,range);
        if(n>1&&roll(rng,3)==0)a[1]=a[0];
        b=a;std::shuffle(b.begin(),b.end(),rng);
        auto sort_digit=[](std::vector<U>& x,int d){U power=1;while(d--)power*=10;std::stable_sort(x.begin(),x.end(),[&](U a,U b){return a/power%10<b/power%10;});};
        if(t%2){b=a;for(int j=0;j<steps;++j)sort_digit(b,roll(rng,k));}
        auto dfs=[&](auto&& self,std::vector<U> p,int count)->U{
            if(!count)return p==b;
            U sum=0;for(int j=0;j<k;++j){auto q=p;sort_digit(q,j);sum+=self(self,q,count-1);}return sum;
        };
        U expected=dfs(dfs,a,steps);
        for(M mod:{2U,6U,998244353U,~0U})CHECK(count_stable_digit_sort_schedules(a,b,k,steps,mod)==expected%mod);
    }
    for(int n=0;n<=11;++n)for(int t=0;t<50;++t){
        V p=perm(rng,n);U expected=0;
        for(unsigned mask=0;mask<(1U<<n);++mask){V q=p,sub;for(int i=0;i<n;++i)if(mask>>i&1U)sub.push_back(p[i]);
            std::sort(sub.begin(),sub.end());int k=0;for(int i=0;i<n;++i)if(mask>>i&1U)q[i]=sub[k++];expected+=inv(q);}
        CHECK(summed_inversions_after_all_subsequence_sorts(p)==expected%998244353);
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,200);auto p=perm(rng,n);U expected=0;
        for(int i=0;i<n;++i)for(int j=i;j<n;++j)expected+=std::gcd(i+1,j+1)>1&&std::gcd(p[i]+1,p[j]+1)>1;
        CHECK(count_index_value_non_coprime_pairs(p)==expected);
    }
    for(int t=0;t<200;++t){
        int n=roll(rng,8);std::vector<U> a(n);for(U& x:a)x=roll(rng,100000);
        if(n&&t%4==0)a[0]=~U(0);
        V p=identity(n);U sum=0;constexpr U mod=998244353;
        do{U value=0;for(int i:p){auto s=std::to_string(a[i]);for(char c:s)value=(value*10+unsigned(c-'0'))%mod;}sum=(sum+value)%mod;}while(std::next_permutation(p.begin(),p.end()));
        CHECK(sum_decimal_concatenations_over_all_orders(a)==sum);
    }
    for(int t=0;t<200;++t){
        int n=roll(rng,8);std::vector<U> a(n);for(U& x:a)x=roll(rng,8);V p=identity(n);U count=0;
        do{bool ok=true;for(int i=1;i<n;++i){U l=~U(0),r=~U(0);for(int j=0;j<i;++j)l&=a[p[j]];for(int j=i;j<n;++j)r&=a[p[j]];ok&=l==r;}count+=ok;}while(std::next_permutation(p.begin(),p.end()));
        CHECK(count_balanced_and_split_reorders(a)==count);
    }
    for(int n=0;n<=8;++n){
        V p=identity(n);std::vector<int> best(n);
        do{
            if(n)best[p[0]]=std::max(best[p[0]],gap_lis(p));
            std::vector<U> sums(n);
            for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(p[j]<p[i])sums[i]+=p[j]+1;
            CHECK(permutation_from_smaller_predecessor_sums(sums)==p);
        }while(std::next_permutation(p.begin(),p.end()));
        for(int i=0;i<n;++i){auto a=maximize_gap_lis_permutation(n,i);CHECK(a.front()==i&&gap_lis(a)==best[i]);std::sort(a.begin(),a.end());CHECK(a==identity(n));}
    }
    for(int t=0;t<300;++t){
        int n=1+roll(rng,9);V a=perm(rng,n),b=perm(rng,n);for(int& x:a)x=2*x;for(int& x:b)x=2*x+1;U cost=1000000;
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(a[i]<b[j])cost=std::min(cost,U(i+j));
        auto actual=minimum_two_row_adjacent_swaps_for_lex_order(a,b);CHECK(actual&&actual->count==cost);CHECK(a[actual->first_index]<b[actual->second_index]);
    }
    for(int t=0;t<180;++t){
        int n=roll(rng,8);V a(n);for(int& x:a)x=1+roll(rng,16);auto b=a;std::sort(b.begin(),b.end());U best=0;int best_beauty=0;
        auto score=[](const V& a){U x=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)x+=std::gcd(a[i],2*a[j])>1;return x;};
        do{best=std::max(best,score(b));best_beauty=std::max(best_beauty,beauty(b));}while(std::next_permutation(b.begin(),b.end()));
        auto result=maximum_directed_gcd_pair_reorder(a);CHECK(result.score==best&&score(result.values)==best);
        auto m=maximum_balanced_lis_lds_reorder(a);CHECK(m.score==best_beauty&&beauty(m.values)==best_beauty);
        std::sort(m.values.begin(),m.values.end());std::sort(a.begin(),a.end());CHECK(m.values==a);
    }
    for(int t=0;t<300;++t){
        int n=roll(rng,12),k=1+roll(rng,80);auto p=perm(rng,n),q=perm(rng,n);V x=p,y=q;
        if(k==1)CHECK(inverse_compose_recurrence(p,q,k)==p);
        else{for(int s=2;s<k;++s){V z(n);for(int i=0;i<n;++i)z[x[i]]=y[i];x=y;y=z;}CHECK(inverse_compose_recurrence(p,q,k)==y);}
    }
    for(int t=0;t<250;++t){
        int n=1+roll(rng,8),q=roll(rng,8);V p=perm(rng,n);std::vector<ProbabilisticPrefixSort> steps;
        for(int j=0;j<q;++j)steps.push_back({roll(rng,n+1),roll(rng,5)/4.L});
        long double expected=0;
        for(unsigned mask=0;mask<(1U<<q);++mask){V a=p;long double prob=1;for(int i=0;i<q;++i)if(mask>>i&1U){prob*=steps[i].probability;std::sort(a.begin(),a.begin()+steps[i].length);}else prob*=1-steps[i].probability;
            if(std::is_sorted(a.begin(),a.end()))expected+=prob;}
        CHECK(std::abs(probability_sorted_after_prefix_sorts(p,steps)-expected)<1e-15L);
        I best=std::int64_t(p.back())-p.front();for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r)for(int k=0;k<r-l;++k){V a=p;std::rotate(a.begin()+l,a.begin()+l+k,a.begin()+r);best=std::max(best,I(a.back())-a.front());}
        auto out=maximum_endpoint_difference_after_rotation(p);CHECK(out.difference==best);auto [l,r]=out.interval;std::rotate(p.begin()+l,p.begin()+l+out.left_shift,p.begin()+r);CHECK(I(p.back())-p.front()==best);
        if(n>1){std::vector<Swap> pairs;for(int i=1;i<n;++i)pairs.emplace_back(p[i-1]-100,p[i]-100);
            std::shuffle(pairs.begin(),pairs.end(),rng);for(auto& e:pairs)if(roll(rng,2))std::swap(e.first,e.second);
            auto path=restore_distinct_path_from_adjacent_pairs(pairs);CHECK(bool(path));for(int& x:*path)x+=100;
            auto reverse=p;std::reverse(reverse.begin(),reverse.end());CHECK(*path==p||*path==reverse);}
    }
    for(int n=1;n<=6;++n){
        V p=identity(n);std::set<V> valid;do{valid.insert(records(p));}while(std::next_permutation(p.begin(),p.end()));
        V a(n,1);for(;;){auto out=permutation_from_cyclic_record_counts(a);CHECK(bool(out)==valid.contains(a));if(out){CHECK(records(*out)==a);auto s=*out;std::sort(s.begin(),s.end());CHECK(s==identity(n));}
            int i=0;while(i<n&&a[i]==n)a[i++]=1;if(i==n)break;++a[i];}
    }
    CHECK(!restore_distinct_path_from_adjacent_pairs({{1,2},{2,3},{3,1}}));
    CHECK(!permutation_from_smaller_predecessor_sums({1,0}));
    CHECK(!minimum_parity_change_completion({0,0}));
    std::cout<<"perm2_04 independent assertions: "<<checks<<"\n";
}
