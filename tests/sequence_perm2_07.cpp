#include "../daily/algorithm/PermutationDynamicSortability.hpp"
#include "../daily/algorithm/PermutationConstraintCompletion.hpp"
#include "../daily/algorithm/PermutationStatisticalCounts.hpp"
#include "../daily/algorithm/PermutationEndpointObjectives.hpp"
#include <array>
#include <deque>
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
V perm(std::mt19937&r,int n){auto p=id(n);std::shuffle(p.begin(),p.end(),r);return p;}
U inv(const V&a){U z=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}
template<class T>std::set<T> orbit(T p,const auto& next){std::set<T> seen{p};std::vector<T> q{p};for(std::size_t h=0;h<q.size();++h)for(auto a:next(q[h]))if(seen.insert(a).second)q.push_back(std::move(a));return seen;}
int main(){
    std::mt19937 rng(2934812);
    for(int t=0;t<200;++t){int n=roll(rng,7);V p(n);for(int& x:p)x=roll(rng,9)-4;
        auto seen=orbit(p,[&](V a){std::vector<V> out;for(int i=1;i<n;++i){std::swap(a[i-1],a[i]);a[i-1]*=-1;a[i]*=-1;out.push_back(a);std::swap(a[i-1],a[i]);a[i-1]*=-1;a[i]*=-1;}return out;});
        I best=std::numeric_limits<I>::min();for(auto& a:seen)best=std::max(best,std::accumulate(a.begin(),a.end(),I(0)));
        auto r=maximum_sum_negating_neighbor_swaps(p);CHECK(r.sum==best&&std::accumulate(r.values.begin(),r.values.end(),I(0))==best);CHECK(seen.contains(V(r.values.begin(),r.values.end())));
    }
    for(int n=1;n<=8;++n){
        V p=id(n);std::map<V,unsigned> counts;
        do{V a;for(int i=1;i<n;++i)a.push_back(std::min(*std::max_element(p.begin(),p.begin()+i),*std::max_element(p.begin()+i,p.end())));++counts[a];}while(std::next_permutation(p.begin(),p.end()));
        for(auto&[a,c]:counts)CHECK(count_permutations_from_cut_maxima(a)==c);
        for(int t=0;t<1500;++t){V a(n-1);for(int& x:a)x=roll(rng,n);CHECK(count_permutations_from_cut_maxima(a)==counts[a]);}
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,17)+1;V a(n);for(int& x:a)x=roll(rng,8)-4;
        DynamicXorIndexSortThreshold index(a);
        auto oracle=[&](){V sorted=a;std::sort(sorted.begin(),sorted.end());for(int k=0;k<2*n;++k){
            V parent=id(n);auto root=[&](int x){while(parent[x]!=x)x=parent[x];return x;};
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if((i^j)<=k)parent[root(i)]=root(j);
            std::map<std::pair<int,int>,int> diff;for(int i=0;i<n;++i){++diff[{root(i),a[i]}];--diff[{root(i),sorted[i]}];}
            bool ok=true;for(auto&[x,c]:diff){(void)x;ok&=c==0;}if(ok)return unsigned(k);
        }return unsigned(2*n);};
        CHECK(index.minimum_threshold()==oracle());for(int q=0;q<30;++q){int i=roll(rng,n),x=roll(rng,9)-4;a[i]=x;CHECK(index.assign(i,x)==oracle());}
    }
    for(int n=1;n<=7;++n)for(int t=0;t<80;++t){
        V p=perm(rng,n),b=perm(rng,n);for(int& x:b)if(roll(rng,2))x=-1;
        V q=id(n);std::optional<V> expected;
        do{bool ok=true;for(int i=0;i<n;++i)ok&=(b[i]==-1||b[i]==q[i])&&p[q[i]]==q[p[i]];if(ok){expected=q;break;}}while(std::next_permutation(q.begin(),q.end()));
        CHECK(complete_commuting_permutation(p,b)==expected);
    }
    for(int t=0;t<500;++t){
        int n=roll(rng,9);V a(n);for(int& x:a)x=roll(rng,10)-4;
        V b=a;std::sort(b.begin(),b.end());std::optional<U> expected;
        if(a!=b){for(int k=0;k<12;++k){V parent=id(n);auto root=[&](int x){while(parent[x]!=x)x=parent[x];return x;};
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(std::abs(a[i]-a[j])>=k)parent[root(i)]=root(j);
            std::map<Swap,int> diff;for(int i=0;i<n;++i){++diff[{root(i),a[i]}];--diff[{root(i),b[i]}];}bool good=true;for(auto&[key,v]:diff){(void)key;good&=!v;}if(good)expected=k;
        }}
        CHECK(maximum_value_gap_sort_threshold(a)==expected);
    }
    std::vector<std::map<V,std::array<int,2>>> shortcut(8);
    for(int n=0;n<=7;++n){
        using State=std::pair<V,int>;std::map<State,int> dist;std::vector<State> q{{id(n),0}};dist[q[0]]=0;
        for(std::size_t h=0;h<q.size();++h){auto [p,used]=q[h];
            for(int i=0;i<n;++i)for(int d:{1,2})if(i+d<n&&(d==1||!used)){State a{p,used+(d==2)};std::swap(a.first[i],a.first[i+d]);if(dist.try_emplace(a,dist[q[h]]+1).second)q.push_back(a);}
        }
        for(auto& [s,d]:dist)shortcut[n][s.first][s.second]=d;
        V p=id(n);do{DistanceTwoSortShortcutIndex idx(p);for(int l=0;l<=n;++l)for(int r=l;r<=n;++r){
            V a(p.begin()+l,p.begin()+r),b=a;std::sort(b.begin(),b.end());for(int& x:a)x=int(std::lower_bound(b.begin(),b.end(),x)-b.begin());
            auto it=dist.end();(void)it;auto &d=shortcut[r-l][a];bool expected=r-l>=3&&d[1]<d[0];CHECK(idx.shortcut_improves(l,r)==expected);
        }}while(std::next_permutation(p.begin(),p.end()));
    }
    for(int t=0;t<300;++t){
        int n=roll(rng,6),m=roll(rng,7)+1;V a(n);for(int& x:a)x=roll(rng,m);
        DynamicModularAdditionSortability index(a,m);
        auto check=[&](int k){
            auto possible=[&](auto&&self,int i,int last)->bool{if(i==n)return true;int x=a[i];do{if(x>=last&&self(self,i+1,x))return true;x=(x+k)%m;}while(x!=a[i]);return false;};
            CHECK(index.sortable(k)==possible(possible,0,0));
        };
        for(int k=0;k<=m;++k)check(k);
        for(int q=0;q<7&&n;++q){int i=roll(rng,n),x=roll(rng,m);a[i]=x;index.assign(i,x);for(int k=0;k<=m;++k)check(k);}
    }
    for(int n=1;n<=8;++n){V p=id(n);std::set<V> seen;
        do{if(seen.contains(p))continue;auto all=orbit(p,[&](V a){std::vector<V> out;for(int i=0;i+3<n;++i){std::swap(a[i],a[i+2]);std::swap(a[i+1],a[i+3]);out.push_back(a);std::swap(a[i],a[i+2]);std::swap(a[i+1],a[i+3]);}return out;});
            for(auto& a:all){seen.insert(a);CHECK(least_quartet_swap_permutation(a)==*all.begin());}
        }while(std::next_permutation(p.begin(),p.end()));
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,9)+1;V p=perm(rng,n),order=perm(rng,n);auto r=repair_counts_for_permutation_erasures(p,order);
        V a=p;for(int i=0;i<n;++i){a[order[i]]=-1;int best=n;
            for(int mask=0;mask<(1<<n);++mask){auto q=a;for(int j=0;j<n;++j)if(mask>>j&1)q[j]=j;std::sort(q.begin(),q.end());if(q==id(n))best=std::min(best,int(std::popcount(unsigned(mask))));}
            CHECK(r[i]==best);}
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,5);V p=perm(rng,2*n);std::vector<int> a(p.begin(),p.begin()+n),b(p.begin()+n,p.end());
        auto sorted=[&](const V& p){return std::is_sorted(p.begin(),p.begin()+n)&&std::is_sorted(p.begin()+n,p.end());};
        auto seen=orbit(p,[&](V p){std::vector<V> out;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){V q=p;std::swap(q[i],q[n+j]);std::swap(q[j],q[n+i]);out.push_back(q);}return out;});
        bool yes=std::any_of(seen.begin(),seen.end(),sorted);auto r=sort_two_rows_by_crossed_column_swaps(a,b);CHECK(bool(r)==yes);
        if(r){V q=r->first;q.insert(q.end(),r->second.begin(),r->second.end());CHECK(sorted(q)&&seen.contains(q));}
    }
    for(int n=1;n<=8;++n){V p=id(n);U best=0;std::vector<V> result;
        do{U score=0;for(int l=0;l<n;++l){int m=n;for(int r=l;r<n;++r){m=std::min(m,p[r]);score+=m;}}if(score>best){best=score;result.clear();}if(score==best)result.push_back(p);}while(std::next_permutation(p.begin(),p.end()));
        for(std::size_t i=0;i<result.size();++i)CHECK(kth_max_subarray_minima_permutation(n,i+1)==result[i]);
        CHECK(!kth_max_subarray_minima_permutation(n,result.size()+1));
    }
    for(int n=1;n<=8;++n){V p=id(n);U fac=1;for(int i=1;i<=n;++i)fac*=i;
        std::set<int> feasible;
        if(n<=3){std::vector<V> all;do{all.push_back(p);}while(std::next_permutation(p.begin(),p.end()));for(unsigned mask=1;mask<(1U<<all.size());++mask){V sum(n);for(unsigned j=0;j<all.size();++j)if(mask>>j&1U)for(int k=0;k<n;++k)sum[k]+=all[j][k];if(sum.front()==sum.back()&&std::all_of(sum.begin(),sum.end(),[&](int x){return x==sum.front();}))feasible.insert(std::popcount(mask));}}
        for(int k=1;U(k)<=std::min(U(50),fac+2);++k){
            auto r=harmonious_distinct_permutations(n,k);
            if(n<=3){CHECK(bool(r)==feasible.contains(k));}
            else CHECK(bool(r)==(U(k)<=fac&&(!(k&1)||((n&1)&&k!=1&&U(k)+1!=fac))));
            if(r){std::set<V> seen;V sums(n);CHECK(int(r->size())==k);for(auto q:*r){CHECK(seen.insert(q).second);V sorted=q;std::sort(sorted.begin(),sorted.end());for(int i=0;i<n;++i){CHECK(sorted[i]==i+1);sums[i]+=q[i];}}CHECK(std::all_of(sums.begin(),sums.end(),[&](int x){return x==sums[0];}));}
        }
    }
    for(int t=0;t<350;++t){
        int n=roll(rng,7);V p=perm(rng,n);std::string s(n,'L');for(char& c:s)c=roll(rng,2)?'L':'R';
        DynamicDirectionalNeighborSortability index(p,s);
        auto yes=[&](){auto states=orbit(p,[&](V p){std::vector<V> out;for(int i=0;i+1<n;++i)if(s[i]=='R'||s[i+1]=='L'){V q=p;std::swap(q[i],q[i+1]);out.push_back(q);}return out;});return states.contains(id(n));};
        CHECK(index.sortable()==yes());for(int q=0;q<20&&n;++q){int i=roll(rng,n);s[i]=s[i]=='L'?'R':'L';CHECK(index.flip(i)==yes());}
    }
    auto rounds=[&](V p){int k=0;while(p.size()>1){V q;for(int i=0;i<int(p.size());++i)if((!i||p[i-1]<p[i])&&(i+1==int(p.size())||p[i+1]<p[i]))q.push_back(p[i]);p.swap(q);++k;}return k;};
    for(int n=1;n<=8;++n){V p=id(n);std::set<int> possible;do{possible.insert(rounds(p));}while(std::next_permutation(p.begin(),p.end()));
        for(int k=0;k<=n;++k){auto r=permutation_for_exact_peak_erosion_rounds(n,k);CHECK(bool(r)==possible.contains(k));if(r){detail::permutation(*r);CHECK(rounds(*r)==k);}}}
    for(int t=0;t<250;++t){
        int n=roll(rng,8);V p=perm(rng,n),q=id(n);std::set<U> possible;
        do{V a(n);for(int i=0;i<n;++i)a[i]=q[p[i]];possible.insert(inv(q)+inv(a));}while(std::next_permutation(q.begin(),q.end()));
        for(U k=0;k<=U(n*n);++k){auto r=permutation_for_composite_inversion_sum(p,k);CHECK(bool(r)==possible.contains(k));if(r){detail::permutation(*r);V a(n);for(int i=0;i<n;++i)a[i]=(*r)[p[i]];CHECK(inv(*r)+inv(a)==k);}}
    }
    auto prefix_good=[](V p){int n=int(p.size()),sum=0;std::set<int> seen;for(int x:p){sum=(sum+x)%n;if(!seen.insert(sum).second)return false;}return true;};
    for(int n=1;n<=9;++n){V p=id(n);for(int& x:p)++x;bool exists=false;do{if(prefix_good(p)){exists=true;break;}}while(std::next_permutation(p.begin(),p.end()));
        auto r=permutation_with_distinct_prefix_residues(n);CHECK(bool(r)==exists);if(r)CHECK(prefix_good(*r));}
    for(int t=0;t<120;++t){
        int n=roll(rng,7);V p=perm(rng,n);std::map<V,int> d{{p,0}};std::vector<V> q{p};
        auto move=[](V a,int x,int y){a.erase(std::find(a.begin(),a.end(),x));a.erase(std::find(a.begin(),a.end(),y));a.insert(a.begin(),std::min(x,y));a.push_back(std::max(x,y));return a;};
        for(std::size_t h=0;h<q.size()&&!d.contains(id(n));++h){V a=q[h];for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto b=move(a,i,j);if(d.try_emplace(b,d[a]+1).second)q.push_back(b);}}
        auto r=minimum_pair_to_ends_sort_plan(p);CHECK(r.size()==unsigned(d[id(n)]));for(auto [x,y]:r)p=move(p,x,y);CHECK(p==id(n));
    }
    for(int n=1;n<=2;++n){V p=id(3*n);U sum=0;do{
        std::set<V> states{p};int k=0;while(!states.contains(id(3*n))){std::set<V> next;for(auto a:states){auto b=a;std::sort(a.begin(),a.begin()+2*n);std::sort(b.begin()+n,b.end());next.insert(a);next.insert(b);}states.swap(next);++k;}sum+=k;
        }while(std::next_permutation(p.begin(),p.end()));for(unsigned mod:{101U,998244353U,1000000007U})CHECK(sum_shortest_equal_prefix_suffix_sorts(n,mod)==sum%mod);
    }
    for(int n=3;n<=8;++n){
        V p=id(n);std::map<std::array<int,4>,unsigned> c;
        do{int peak=int(std::max_element(p.begin(),p.end())-p.begin());if(peak&&peak<n-1&&std::is_sorted(p.begin(),p.begin()+peak+1)&&std::is_sorted(p.rbegin(),p.rend()-peak))
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)++c[{i,j,p[i],p[j]}];
        }while(std::next_permutation(p.begin(),p.end()));
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)for(int x=0;x<n;++x)for(int y=0;y<n;++y)if(x!=y)CHECK(count_bitonic_permutations_with_two_entries(n,i,j,x,y)==c[{i,j,x,y}]);
    }
    for(int n=1;n<=9;++n){
        using namespace weighted_count_detail;std::map<V,M> memo;
        auto expected=[&](auto&&self,V a)->M{if(std::is_sorted(a.begin(),a.end()))return 0;auto it=memo.find(a);if(it!=memo.end())return it->second;
            M z=M(n*(n-1)/2);int choices=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(a[i]>a[j]){std::swap(a[i],a[j]);z=add(z,self(self,a));std::swap(a[i],a[j]);++choices;}return memo[a]=mul(z,power(choices,prime-2));};
        for(int mask=0;mask<(1<<n);++mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;CHECK(expected_random_binary_sort_attempts(a)==expected(expected,a));}
    }
    for(int n=0;n<=8;++n){
        auto r=count_exact_transposition_outcomes(n,8);std::set<V> states{id(n)};
        for(int k=0;k<=8;++k){CHECK(r[k]==states.size());std::set<V> next;for(auto p:states)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){std::swap(p[i],p[j]);next.insert(p);std::swap(p[i],p[j]);}states.swap(next);}
    }
    for(int t=0;t<2000;++t){int n=roll(rng,14);V a(n),b(n);for(int& x:a)x=roll(rng,40)-20;for(int& x:b)x=roll(rng,40)-20;
        auto cost=[&](const V& b){U s=0;for(int i=0;i<n;++i)s+=std::abs(a[i]-b[i]);return s;};
        U expected=cost(b);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){std::swap(b[i],b[j]);expected=std::min(expected,cost(b));std::swap(b[i],b[j]);}
        auto r=minimum_l1_after_one_b_swap(a,b);if(r.exchange){auto [i,j]=*r.exchange;std::swap(b[i],b[j]);}CHECK(r.cost==expected&&cost(b)==expected);
    }
    for(int t=0;t<400;++t){
        int n=roll(rng,10)+1;V p=perm(rng,n);
        for(int k=1;k<=n;++k){U best=0,count=0;for(unsigned mask=0;mask<(1U<<(n-1));++mask)if(std::popcount(mask)==k-1){U val=0;int start=0;for(int j=0;j<n;++j)if(j==n-1||(mask>>j&1U)){val+=*std::max_element(p.begin()+start,p.begin()+j+1);start=j+1;}if(val>best){best=val;count=0;}if(val==best)++count;}
            auto r=maximize_partition_maxima(p,k);CHECK(r.sum==best&&r.count==count&&int(r.cuts.size())==k+1);U witness=0;for(int i=0;i<k;++i)witness+=*std::max_element(p.begin()+r.cuts[i],p.begin()+r.cuts[i+1]);CHECK(witness==best);}
    }
    for(int t=0;t<400;++t){
        using namespace weighted_count_detail;int n=roll(rng,9);V p=perm(rng,n),q=id(n);for(int& x:p)if(roll(rng,2))x=-1;
        U count=0,total=0;do{bool ok=true;for(int i=0;i<n;++i)ok&=p[i]==-1||p[i]==q[i];if(ok){++count;total+=inv(q);}}while(std::next_permutation(q.begin(),q.end()));
        CHECK(expected_partial_permutation_inversions(p)==mul(total,power(M(count),prime-2)));
    }
    for(int t=0;t<1700;++t){int n=roll(rng,14)+1,m=roll(rng,12);V visits(m);for(int& x:visits)x=roll(rng,n);
        auto r=distance_profile_for_each_move_to_front(n,visits);for(int x=0;x<n;++x){V p=id(n);p.erase(p.begin()+x);p.insert(p.begin(),x);auto pos=move_detail::inverse(p);U sum=0;for(int i=1;i<m;++i)sum+=std::abs(pos[visits[i]]-pos[visits[i-1]]);CHECK(r[x]==sum);}
    }
    std::cout<<"perm2_07 independent assertions: "<<checks<<"\n";
}
