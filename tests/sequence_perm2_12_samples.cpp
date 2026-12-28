#include "../daily/algorithm/PermutationClassicConstructs.hpp"
#include "../daily/algorithm/PermutationExplicitSwapSchedules.hpp"
#include "../daily/algorithm/PermutationConstrainedOrderOptimization.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return a;}
template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
static bool prime(int x){if(x<2)return false;for(int i=2;i<=x/i;++i)if(x%i==0)return false;return true;}
static int lis(V a){V tail;for(int x:a){auto it=std::lower_bound(tail.begin(),tail.end(),x);if(it==tail.end())tail.push_back(x);else *it=x;}return int(tail.size());}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,m,k,t;
    if(slug=="CSES3152"){U k;std::cin>>n>>k;print(array_after_forward_bubble_rounds(read(n),k));}
    else if(slug=="CSES3422"){std::cin>>n;auto a=read(n,1),b=read(n,1);auto r=third_permutation_avoiding_two_labels(a,b);if(r){detail::permutation(*r);for(int i=0;i<n;++i)assert((*r)[i]!=a[i]&&(*r)[i]!=b[i]);}std::cout<<(r?"YES":"NO");}
    else if(slug=="CSES3423"){std::cin>>n;auto p=permutation_prime_position_sums(n);for(int i=0;i<n;++i)assert(prime(i+1+p[i]));for(int&x:p)--x;detail::permutation(p);std::cout<<"YES";}
    else if(slug=="CSES3175"){std::cin>>n;auto r=lex_min_permutation_without_unit_gaps(n);if(r)print(*r,1);else std::cout<<"NO SOLUTION";}
    else if(slug=="CSES1075"){std::cin>>n;std::cout<<count_permutations_without_unit_neighbor_gaps(n);}
    else if(slug=="CSES3398"){std::cin>>n;std::cout<<permutation_positive_return_rounds_mod(read(n,1));}
    else if(slug=="CSES3397"){std::cin>>t;while(t--){std::cin>>k>>n;if(k==1){U r;std::cin>>r;auto p=permutation_from_lex_rank_uint64(n,r-1);assert(p);print(*p,1);}else{auto r=permutation_lex_rank_uint64(read(n,1));assert(r);std::cout<<*r+1<<'\n';}}}
    else if(slug=="CSES2215"){std::cin>>t;while(t--){std::cin>>n>>k;auto p=permutation_with_longest_monotone_length(n,k);if(p){detail::permutation(*p);int l=lis(*p);auto q=*p;std::reverse(q.begin(),q.end());assert(std::max(l,lis(q))==k);}std::cout<<(p?"YES":"NO")<<'\n';}}
    else if(slug=="CSES2075"){std::cin>>n;auto p=read(n,1);auto plan=bounded_reversal_sort_plan(p);assert(plan.size()<=p.size());for(auto[l,r]:plan)std::reverse(p.begin()+l,p.begin()+r);assert(std::is_sorted(p.begin(),p.end()));std::cout<<"YES";}
    else if(slug=="CF1682E"){std::cin>>n>>m;auto p=read(n,1);std::vector<Swap> e(m);for(auto&[x,y]:e){std::cin>>x>>y;--x;--y;}auto r=order_forest_swaps_to_sort(p,e);assert(r);detail::permutation(*r);for(int i:*r)std::swap(p[e[i].first],p[e[i].second]);assert(std::is_sorted(p.begin(),p.end()));std::cout<<"YES";}
    else if(slug=="CF798E"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;auto p=permutation_from_greedy_unused_larger_code(a);assert(p);detail::permutation(*p);V used(n);for(int i=0;i<n;++i){int x=-1;for(int j=0;j<n;++j)if(!used[j]&&(*p)[j]>(*p)[i]){x=j;used[j]=1;break;}assert(x==a[i]);}std::cout<<"YES";}
    else if(slug=="CF251B"){std::cin>>n>>k;auto q=read(n,1),p=read(n,1);std::cout<<(first_hit_under_permutation_or_inverse(q,p,k)?"YES":"NO");}
    else if(slug=="CF804E"){std::cin>>n;auto r=all_pair_swaps_return_plan(n);if(r){V p(n);std::iota(p.begin(),p.end(),0);std::set<Swap>seen;for(auto[i,j]:*r){assert(i<j&&i>=0&&j<n&&seen.emplace(i,j).second);std::swap(p[i],p[j]);}assert(int(r->size())==n*(n-1)/2&&std::is_sorted(p.begin(),p.end()));}std::cout<<(r?"YES":"NO");}
    else if(slug=="CF340E"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;std::cout<<count_derangement_completions(a);}
    else if(slug=="CF463D"){std::cin>>n>>k;std::vector<V>p(k);for(auto&x:p)x=read(n,1);auto r=longest_common_subsequence_many_permutations(p);for(auto& a:p){int j=0;for(int x:a)if(j<int(r.size())&&r[j]==x)++j;assert(j==int(r.size()));}std::cout<<r.size();}
    else if(slug=="CF513G2"){std::cin>>n>>k;std::cout<<std::fixed<<std::setprecision(8)<<expected_inversions_after_random_interval_reversals(read(n,1),k);}
    else if(slug=="CF1696D"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=endpoint_extrema_jump_path(p);assert(r.front()==0&&r.back()==n-1);std::cout<<r.size()-1<<'\n';}}
    else if(slug=="CF1918G"){std::cin>>n;auto p=nonzero_neighbor_sum_permutation_array(n);if(p){V b(n);for(int i=0;i<n;++i){assert((*p)[i]);if(i)b[i]+=(*p)[i-1];if(i+1<n)b[i]+=(*p)[i+1];}std::sort(b.begin(),b.end());std::sort(p->begin(),p->end());assert(*p==b);}std::cout<<(p?"YES":"NO");}
    else if(slug=="CF1978C"){std::cin>>t;while(t--){U k;std::cin>>n>>k;auto p=permutation_with_exact_manhattan_displacement(n,k);if(p){detail::permutation(*p);U z=0;for(int i=0;i<n;++i)z+=std::abs((*p)[i]-i);assert(z==k);}std::cout<<(p?"YES":"NO")<<'\n';}}
    else if(slug=="CF1872D"){std::cin>>t;while(t--){U n,x,y;std::cin>>n>>x>>y;std::cout<<maximum_divisibility_signed_permutation_weight(n,x,y)<<'\n';}}
    else if(slug=="CF1730F"){std::cin>>n>>k;auto p=read(n,1);auto r=minimum_inversions_for_globally_bounded_drops(p,k);detail::permutation(r.indices);assert(eez::daily::inversion_count(r.indices)==unsigned(r.swaps));std::cout<<r.swaps;}
    else if(slug=="CF1685D1"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=minimum_cyclic_relative_permutation_weight(p);detail::permutation(r.order);I z=0;for(int j=0;j<n;++j)z+=std::abs(r.order[j]-p[r.order[(j+1)%n]]);assert(z==r.weight);std::cout<<r.weight<<'\n';}}
    else if(slug=="CF1081G"){unsigned mod;std::cin>>n>>k>>mod;std::cout<<expected_inversions_after_depth_limited_mergesort(n,k-1,mod);}
    else if(slug=="CF303A"){std::cin>>n;auto p=construct_modular_sum_permutation_triple(n);if(p){V a,b,c;for(auto[x,y,z]:*p){a.push_back(x);b.push_back(y);c.push_back(z);assert((x+y)%n==z);}detail::permutation(a);detail::permutation(b);detail::permutation(c);}std::cout<<(p?"YES":"NO");}
    else if(slug=="CF1617C"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto r=minimum_modulo_permutation_replacements(a);if(!r)std::cout<<-1<<'\n';else{for(auto[i,m]:r->operations)a[i]%=m;assert(a==r->permutation);for(int&x:a)--x;detail::permutation(a);std::cout<<r->operations.size()<<'\n';}}}
    else return 2;
}
