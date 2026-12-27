#include "../daily/algorithm/PermutationExtendedProcesses.hpp"
#include "../daily/algorithm/PermutationAdditionalReconstructions.hpp"
#include "../daily/algorithm/PermutationConstrainedSortingCosts.hpp"
#include "../daily/algorithm/PermutationAdditionalStatistics.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}
template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
static int count_inv_windows(const V& p){int n=int(p.size()),sum=0;for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)sum+=!std::is_sorted(p.begin()+l,p.begin()+r+1);return sum;}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,m,k,t;
    if(slug=="CF1917D"){std::cin>>t;while(t--){std::cin>>n>>m;auto p=read(n),q=read(m);std::cout<<inversion_count_dyadic_product_permutations(p,q)<<'\n';}}
    else if(slug=="CF1896E"){std::cin>>t;while(t--){std::cin>>n;print(fixation_times_after_unfixed_rotations(read(n,1)));}}
    else if(slug=="CF1839D"){std::cin>>t;while(t--){std::cin>>n;print(minimum_marker_guarded_relocation_counts(read(n,1)));}}
    else if(slug=="CF1295E"){std::cin>>n;auto p=read(n,1);std::vector<std::uint32_t>w(n);for(auto&x:w)std::cin>>x;auto r=minimum_weighted_permutation_separation(p,w);U cost=0;for(int i=0;i<n;++i)if((i<r.cut)!=(p[i]<r.small_labels))cost+=w[i];assert(cost==r.cost);std::cout<<cost;}
    else if(slug=="CF1315C"||slug=="CF1759G"){std::cin>>t;while(t--){std::cin>>n;if(slug=="CF1759G")n/=2;auto a=read(n,1);auto p=least_permutation_from_disjoint_pair_extrema(a,slug=="CF1315C");if(p){detail::permutation(*p);for(int i=0;i<n;++i)assert((slug=="CF1315C"?std::min((*p)[2*i],(*p)[2*i+1]):std::max((*p)[2*i],(*p)[2*i+1]))==a[i]);print(*p,1);}else std::cout<<-1<<'\n';}}
    else if(slug=="CF1352G"){std::cin>>t;while(t--){std::cin>>n;auto p=permutation_with_neighbor_gaps_two_to_four(n);if(p){detail::permutation(*p);for(int i=1;i<n;++i){int d=std::abs((*p)[i]-(*p)[i-1]);assert(2<=d&&d<=4);}}std::cout<<(p?"YES":"NO")<<'\n';}}
    else if(slug=="CF1330B"){std::cin>>t;while(t--){std::cin>>n;auto r=split_into_two_standard_permutations(read(n,1));std::cout<<r.size()<<'\n';for(int x:r)std::cout<<x<<' '<<n-x<<'\n';}}
    else if(slug=="CF1738D"){std::cin>>t;while(t--){std::cin>>n;auto b=read(n);auto r=permutation_from_last_opposite_pointers(b);assert(r);auto p=r->permutation;for(int& x:p)--x;detail::permutation(p);int l=0,h=n+1;for(int x:r->permutation)if(x<=r->threshold){assert(b[x-1]==h);l=x;}else{assert(b[x-1]==l);h=x;}std::cout<<"YES\n";}}
    else if(slug=="CF1091D"){std::cin>>n;std::cout<<count_full_sum_windows_in_lex_concatenation(n);}
    else if(slug=="CF2041M"){std::cin>>n;auto a=read(n);auto r=minimum_quadratic_prefix_suffix_sort(a);auto pref=[&](){std::sort(a.begin(),a.begin()+r.prefix_length);};auto suff=[&](){std::sort(a.end()-r.suffix_length,a.end());};if(r.prefix_first){pref();suff();}else{suff();pref();}assert(std::is_sorted(a.begin(),a.end()));std::cout<<r.cost;}
    else if(slug=="CF2145D"){std::cin>>t;while(t--){std::cin>>n>>k;auto p=permutation_with_inverted_subarray_count(n,k);if(p){detail::permutation(*p);assert(count_inv_windows(*p)==k);}std::cout<<(p?"YES":"NO")<<'\n';}}
    else if(slug=="CF2124F1"){std::cin>>t;while(t--){std::cin>>n>>m;std::vector<Swap> bad(m);for(auto&[i,x]:bad){std::cin>>i>>x;--i;}std::cout<<count_forbidden_cyclic_block_concatenations(n,bad)<<'\n';}}
    else if(slug=="CF1986G1"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_permutation_index_product_divisibility_pairs(read(n,1))<<'\n';}}
    else if(slug=="CF1976E"){std::cin>>n>>m;auto l=read(m,1),r=read(m,1);std::vector<Swap> s;for(int i=0;i<m;++i)s.emplace_back(l[i],r[i]);std::cout<<count_permutations_from_split_maxima_history(n,s);}
    else if(slug=="CF1973E"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_value_sum_ranges_allowing_sort(read(n,1))<<'\n';}}
    else if(slug=="CF2064E"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1),color=read(n);std::cout<<count_colored_gravity_preimages(p,color)<<'\n';}}
    else if(slug=="CF1716E"){std::cin>>n;GlobalXorSwapMaxSubarray q(read(1<<n));std::cin>>m;while(m--){std::cin>>k;std::cout<<q.flip(k)<<'\n';}}
    else if(slug=="CF1223D"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto p=minimum_whole_label_end_sort_plan(a);for(auto [x,front]:p){V same,other;for(int v:a)(v==x?same:other).push_back(v);if(front){same.insert(same.end(),other.begin(),other.end());a=std::move(same);}else{other.insert(other.end(),same.begin(),same.end());a=std::move(other);}}assert(std::is_sorted(a.begin(),a.end()));std::cout<<p.size()<<'\n';}}
    else if(slug=="CF1622D"){std::cin>>n>>k;std::string s;std::cin>>s;V a;for(char c:s)a.push_back(c-'0');std::cout<<count_binary_shuffle_exactly_k_ones(a,k);}
    else if(slug=="CF2259F"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);std::string s;std::cin>>s;print(binary_inversions_after_bubble_sweeps(a,s));}}
    else if(slug=="CF2190A"){std::cin>>t;while(t--){std::cin>>n;std::string s;std::cin>>s;V a;for(char c:s)a.push_back(c-'0');auto r=binary_descending_subsequence_sort_game(a);if(r){V b;for(int i:*r)b.push_back(a[i]);assert(std::is_sorted(b.rbegin(),b.rend()));std::reverse(b.begin(),b.end());for(int i=0;i<int(r->size());++i)a[(*r)[i]]=b[i];assert(std::is_sorted(a.begin(),a.end()));}std::cout<<(r?"Alice":"Bob")<<'\n';}}
    else if(slug=="CF2143D1"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_two_monotone_rail_subsequences(read(n))<<'\n';}}
    else if(slug=="CF1861E"){std::cin>>n>>k;std::cout<<sum_disjoint_permutation_window_packing(n,k);}
    else if(slug=="CF1542E1"){unsigned mod;std::cin>>n>>mod;std::cout<<count_abnormal_permutation_pairs(n,mod);}
    else if(slug=="CF1284C"){unsigned mod;std::cin>>n>>mod;std::cout<<sum_framed_segments_over_permutations(n,mod);}
    else return 2;
}
