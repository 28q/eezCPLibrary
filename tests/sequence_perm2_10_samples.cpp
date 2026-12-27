#include "../daily/algorithm/PermutationInsertionCounting.hpp"
#include "../daily/algorithm/PermutationInversionCodeIndex.hpp"
#include "../daily/algorithm/PermutationConstructsAndGames.hpp"
#include "../daily/algorithm/PermutationRankPlacement.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;
static V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}
template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
static V pivot(V a,int i){V p(a.begin()+i+1,a.end());p.push_back(a[i]);p.insert(p.end(),a.begin(),a.begin()+i);return p;}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,m,k,t;
    if(slug=="CF2039E"){std::cin>>t;while(t--){std::cin>>n;std::cout<<inversion_count_insertion_profile(n)[n]<<'\n';}}
    else if(slug=="CF1882E1"){std::cin>>n>>m;auto a=read(n,1),b=read(m,1);auto r=synchronous_pivot_block_swap_sort(a,b);if(!r)std::cout<<"NO";else{assert(r->size()<=10000);for(auto[i,j]:*r){assert(i>=0&&i<n&&j>=0&&j<m);a=pivot(a,i);b=pivot(b,j);}assert(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()));std::cout<<"YES";}}
    else if(slug=="CF1677D"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<count_bubble_preimages_from_partial_inversion_code(read(n),k)<<'\n';}}
    else if(slug=="CF1540D"){std::cin>>n;OnlineInversionCodePermutation q(read(n));std::cin>>t;while(t--){int i;std::cin>>k>>i;if(k==1){int x;std::cin>>x;q.set(i-1,x);}else std::cout<<q.at(i-1)+1<<'\n';}}
    else if(slug=="CF1909F1"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_diagonal_prefix_square_overlaps(read(n))<<'\n';}}
    else if(slug=="CF1175F"){std::cin>>n;std::cout<<count_standard_permutation_subarrays(read(n));}
    else if(slug=="CF1156E"){std::cin>>n;std::cout<<count_endpoint_sum_maximum_segments(read(n,1));}
    else if(slug=="CF2056B"){std::cin>>t;while(t--){std::cin>>n;std::vector<std::vector<char>> a(n,std::vector<char>(n));for(auto& row:a){std::string s;std::cin>>s;for(int j=0;j<n;++j)row[j]=s[j]-'0';}auto r=permutation_from_complete_pair_order(a);assert(r);print(*r,1);}}
    else if(slug=="CF1772E"){std::cin>>t;while(t--){std::cin>>n;auto r=ascending_descending_unlock_game(read(n,1));std::cout<<(r==UnlockSortGameOutcome::ascending?"First":r==UnlockSortGameOutcome::descending?"Second":"Tie")<<'\n';}}
    else if(slug=="CF1733C"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto r=parity_pair_copy_sort_plan(a);assert(r.size()<=a.size());for(auto[i,j]:r){assert(i>=0&&i<j&&j<n);if((a[i]+a[j])&1)a[j]=a[i];else a[i]=a[j];}assert(std::is_sorted(a.begin(),a.end()));std::cout<<"YES\n";}}
    else if(slug=="CF2171E"){std::cin>>t;while(t--){std::cin>>n;auto a=permutation_with_few_coprime_triples(n);detail::permutation(a);int z=0;for(int i=2;i<n;++i){int x=a[i]+1,y=a[i-1]+1,w=a[i-2]+1;z+=std::gcd(x,y)==1&&std::gcd(x,w)==1&&std::gcd(y,w)==1;}assert(z<=6);std::cout<<"YES\n";}}
    else if(slug=="CF911E"){std::cin>>n>>k;auto r=lex_max_stack_sortable_completion(n,read(k,1));if(r)print(*r,1);else std::cout<<-1;}
    else if(slug=="CF1375E"){std::cin>>n;auto a=read(n);auto r=sort_by_all_original_inversion_swaps(a);std::set<Swap> e;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(a[i]>a[j])e.emplace(i,j);for(auto x:r){assert(e.erase(x)==1);std::swap(a[x.first],a[x.second]);}assert(e.empty()&&std::is_sorted(a.begin(),a.end()));std::cout<<r.size();}
    else if(slug=="CF1089I"){unsigned p;std::cin>>t>>p;auto a=read(t);auto r=simple_interval_free_permutation_counts(*std::max_element(a.begin(),a.end()),p);for(int x:a)std::cout<<r[x]<<'\n';}
    else if(slug=="CF932C"){std::cin>>n>>m>>k;auto p=permutation_cycles_of_two_lengths(n,m,k);if(!p)std::cout<<"NO";else{detail::permutation(*p);V seen(n);for(int i=0;i<n;++i)if(!seen[i]){int len=0;for(int j=i;!seen[j];j=(*p)[j]){seen[j]=1;++len;}assert(len==m||len==k);}std::cout<<"YES";}}
    else if(slug=="CF2035C"){std::cin>>t;while(t--){std::cin>>n;auto r=maximize_alternating_and_or_fold(n);auto p=r.permutation;for(int& x:p)--x;detail::permutation(p);int x=0;for(int i=0;i<n;++i){if(i&1)x|=p[i]+1;else x&=p[i]+1;}assert(x==r.value);std::cout<<x<<'\n';}}
    else if(slug=="CF1692G"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<geometric_increasing_window_counts(read(n))[k]<<'\n';}}
    else if(slug=="CF1163E"){std::cin>>n;std::vector<unsigned>a(n);for(auto&x:a)std::cin>>x;auto p=longest_allowed_xor_gray_permutation(a);std::set<unsigned>s(p.begin(),p.end()),allowed(a.begin(),a.end());assert(s.size()==p.size()&&*s.rbegin()==p.size()-1);for(std::size_t i=1;i<p.size();++i)assert(allowed.count(p[i-1]^p[i]));std::cout<<std::countr_zero(unsigned(p.size()));}
    else if(slug=="ARC181A"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=minimum_excluded_pivot_sort_plan(p);for(int k:r){std::sort(p.begin(),p.begin()+k);std::sort(p.begin()+k+1,p.end());}assert(std::is_sorted(p.begin(),p.end()));std::cout<<r.size()<<'\n';}}
    else if(slug=="ARC220B"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=read(n);auto r=maximize_forced_forward_swap_matches(a,b);assert(r.partner.size()==std::size_t(n-1));for(int i=0;i<n-1;++i){int j=r.partner[i];assert(j>i&&j<n);std::swap(a[i],a[j]);}int z=0;for(int i=0;i<n;++i)z+=a[i]==b[i];assert(z==r.matches);std::cout<<z<<'\n';}}
    else if(slug=="ABC431F"){std::cin>>n>>k;std::cout<<count_bounded_adjacent_drop_rearrangements(read(n),k);}
    else if(slug=="ABC352F"){std::cin>>n>>m;std::vector<std::array<int,3>> c(m);for(auto&[a,b,d]:c){std::cin>>a>>b>>d;--a;--b;}auto r=possible_ranks_from_differences(n,c);assert(r);for(unsigned x:*r)std::cout<<(std::has_single_bit(x)?std::countr_zero(x)+1:-1)<<' ';}
    else if(slug=="ABC330G"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;std::cout<<sum_squared_inversions_over_partial_completions(a);}
    else if(slug=="AGC019E"){std::string a,b;std::cin>>a>>b;std::cout<<count_ordered_one_position_swap_matchings(a,b);}
    else if(slug=="ABC261F"){std::cin>>n;auto c=read(n),a=read(n);std::cout<<minimum_different_color_adjacent_sort_cost(a,c);}
    else return 2;
}
