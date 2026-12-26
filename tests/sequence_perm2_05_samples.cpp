#include "../daily/algorithm/PermutationAdvancedProcessQueries.hpp"
#include "../daily/algorithm/PermutationRankAndMergePlans.hpp"
#include "../daily/algorithm/PermutationLocalRearrangementQueries.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}
template<class T> static std::vector<T> values(int n){std::vector<T>a(n);for(auto& x:a)std::cin>>x;return a;}
static void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,m,k,t;
    if(slug=="ARC149E"){U steps;std::cin>>n>>m>>steps;std::cout<<count_cyclic_window_sort_preimages(read(n,1),m,steps);}
    else if(slug=="ARC160F"){std::cin>>n>>m;ComparatorSortingInputCounter count(n);while(m--){U x,y;std::cin>>x>>y;int a=int((x+count.count())%n),b=int((y+2*count.count())%n);if(a>b)std::swap(a,b);std::cout<<count.compare_exchange(a,b)<<'\n';}}
    else if(slug=="ARC225D"||slug=="ARC225E"){std::cin>>n;auto p=read(n,1);auto c=minimum_fixed_gap_swap_costs(p);U distance=0;auto trace=minimum_fixed_gap_sort(p,2000000);
        for(auto [l,r]:trace){for(int i=l+1;i<r;++i)assert(p[i]==i);std::swap(p[l],p[r]);distance+=r-l;}
        assert(std::is_sorted(p.begin(),p.end())&&distance==c.distance_cost&&trace.size()==c.count);std::cout<<(slug=="ARC225D"?distance:c.count);}
    else if(slug=="ARC114F"){std::cin>>n>>k;print(minimum_worst_block_reorder(read(n,1),k).values,1);}
    else if(slug=="ARC173E"){std::cin>>n;std::cout<<maximum_rearranged_adjacent_xor_pyramid(values<U>(n));}
    else if(slug=="ARC176C"){std::cin>>n>>m;std::vector<ArbitraryPairMaximumConstraint> c(m);for(auto& [i,j,x]:c){std::cin>>i>>j>>x;--i;--j;--x;}auto r=count_arbitrary_pair_maximum_permutations(n,c);if(r){detail::permutation(r->permutation);for(auto [i,j,x]:c)assert(std::max(r->permutation[i],r->permutation[j])==x);}std::cout<<(r?r->count:0);}
    else if(slug=="ABC405G"){std::cin>>n>>k;auto a=read(n);std::vector<RangeThresholdShuffleQuery> q(k);for(auto& [l,r,x]:q){std::cin>>l>>r>>x;--l;}for(auto x:range_threshold_shuffle_counts(a,q))std::cout<<x<<'\n';}
    else if(slug=="CF1500B"){U rank;std::cin>>n>>m>>rank;auto a=read(n),b=read(m);auto time=kth_periodic_word_mismatch(a,b,rank);assert(time);std::cout<<*time;}
    else if(slug=="CF1436C"){std::cin>>n>>m>>k;std::cout<<count_binary_search_success_permutations(n,m-1,k);}
    else if(slug=="CF1508B"){std::cin>>t;while(t--){U rank;std::cin>>n>>rank;auto p=kth_layered_almost_sorted_permutation(n,rank);if(p)print(*p,1);else std::cout<<-1<<'\n';}}
    else if(slug=="CF1768D"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=minimum_arbitrary_swaps_to_one_inversion(p);assert(r);for(auto [i,j]:r->swaps)std::swap(p[i],p[j]);int count=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)count+=p[i]>p[j];assert(count==1);std::cout<<r->swaps.size()<<'\n';}}
    else if(slug=="CF1713C"){std::cin>>t;while(t--){std::cin>>n;auto p=square_index_sum_permutation(n);detail::permutation(p);for(int i=0;i<n;++i){int x=i+p[i],r=int(std::sqrt(double(x)));assert(x==r*r);}std::cout<<"YES\n";}}
    else if(slug=="CF1858C"){std::cin>>t;while(t--){std::cin>>n;auto p=maximize_distinct_circular_gcds(n);std::set<int> g;for(int i=0;i<n;++i)g.insert(std::gcd(p[i],p[(i+1)%n]));for(int& x:p)--x;detail::permutation(p);std::cout<<g.size()<<'\n';}}
    else if(slug=="CF1746C"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=increasing_suffix_add_sort_schedule(p);assert(int(r.size())==n);std::vector<I> a(p.begin(),p.end());for(int i=0;i<n;++i)for(int j=r[i];j<n;++j)a[j]+=i+1;assert(std::is_sorted(a.begin(),a.end()));std::cout<<"YES\n";}}
    else if(slug=="CF1674D"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=a;std::sort(b.begin(),b.end());std::cout<<(middle_insert_extract_reachable(a,b)?"YES":"NO")<<'\n';}}
    else if(slug=="CF1728B"){std::cin>>t;while(t--){std::cin>>n;auto p=maximize_resetting_accumulator(n);I x=0;for(int a:p)x=x<a?x+a:0;for(int& a:p)--a;detail::permutation(p);std::cout<<x<<'\n';}}
    else if(slug=="CF1777B"){std::cin>>t;while(t--){std::cin>>n;std::cout<<sum_reversed_concatenation_inversions(n)<<'\n';}}
    else if(slug=="CF1207D"){std::cin>>n;std::vector<Swap>a(n);for(auto&[i,j]:a)std::cin>>i>>j;std::cout<<count_orders_unsorted_in_both_coordinates(a);}
    else if(slug=="CF1382D"){std::cin>>t;while(t--){std::cin>>n;auto p=read(2*n,1);auto x=unmerge_by_smaller_head(p,n);if(x){V q;int i=0,j=0;assert(x->first.size()==unsigned(n)&&x->second.size()==unsigned(n));while(i<n||j<n){if(j==n||(i<n&&x->first[i]<x->second[j]))q.push_back(x->first[i++]);else q.push_back(x->second[j++]);}assert(p==q);}std::cout<<(x?"YES":"NO")<<'\n';}}
    else if(slug=="CF1778B"){std::cin>>t;while(t--){std::cin>>n>>m>>k;auto a=read(n,1),b=read(m,1);auto r=minimum_adjacent_swaps_to_break_bounded_subsequence(a,b,k);assert(r);for(int i:*r)std::swap(a[i],a[i+1]);auto pos=move_detail::inverse(a);bool bad=false;for(int i=1;i<m;++i){int d=pos[b[i]]-pos[b[i-1]];bad|=d<=0||d>k;}assert(bad);std::cout<<r->size()<<'\n';}}
    else if(slug=="CF1622B"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);std::string s;std::cin>>s;V f;for(char c:s)f.push_back(c-'0');auto q=minimum_l1_priority_reranking(p,f);detail::permutation(q);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(f[i]<f[j])assert(q[i]<q[j]);I cost=0;for(int i=0;i<n;++i)cost+=std::abs(q[i]-p[i]);std::cout<<cost<<'\n';}}
    else if(slug=="CF1483B"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto p=circular_coprime_erasure_order(a);std::cout<<p.size()<<' ';print(p,1);}}
    else if(slug=="CF1659D"){std::cin>>t;while(t--){std::cin>>n;auto p=binary_array_from_prefix_sort_sums(read(n));assert(p);print(*p);}}
    else if(slug=="CF1510K"){std::cin>>n;auto p=read(2*n,1);auto x=minimum_global_pair_half_swap_sort(p);if(x){for(int t:*x){if(t==0){for(int i=0;i<2*n;i+=2)std::swap(p[i],p[i+1]);}else for(int i=0;i<n;++i)std::swap(p[i],p[n+i]);}assert(std::is_sorted(p.begin(),p.end()));std::cout<<x->size();}else std::cout<<-1;}
    else if(slug=="CF1509C"){std::cin>>n;auto p=read(n);auto x=minimum_prefix_span_sum_reorder(p);std::cout<<x.cost;}
    else return 2;
}
