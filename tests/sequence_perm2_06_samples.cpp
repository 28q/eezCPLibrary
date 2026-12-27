#include "../daily/algorithm/PermutationInversionProfiles.hpp"
#include "../daily/algorithm/PermutationConstrainedConstructs.hpp"
#include "../daily/algorithm/PermutationOrbitCounting.hpp"
#include "../daily/algorithm/PermutationAdversarialPaths.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;
static V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}
template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,m,k,t;
    if(slug=="ABC396F"){std::cin>>n>>m;print(inversion_profile_by_value_shifts(read(n),m));}
    else if(slug=="AGC038B"){std::cin>>n>>k;std::cout<<count_distinct_fixed_window_sorts(read(n),k);}
    else if(slug=="AGC030D"){std::cin>>n>>m;auto a=read(n);std::vector<Swap> q(m);for(auto&[i,j]:q){std::cin>>i>>j;--i;--j;}std::cout<<summed_inversions_after_optional_swaps(a,q);}
    else if(slug=="AGC023E"){std::cin>>n;std::cout<<summed_inversions_under_upper_bounds(read(n));}
    else if(slug=="ARC180B"){std::cin>>n>>k;auto p=read(n,1);auto a=maximum_single_use_distant_inversion_swaps(p,k);std::set<Swap> used;for(auto [i,j]:a){assert(j-i>=k&&p[i]>p[j]&&used.insert({i,j}).second);std::swap(p[i],p[j]);}std::cout<<a.size();}
    else if(slug=="ARC178A"){std::cin>>n>>m;auto p=least_permutation_avoiding_contiguous_low_sets(n,read(m));if(p)print(*p,1);else std::cout<<-1;}
    else if(slug=="ARC187A"){std::cin>>n>>k;auto a=read(n);auto p=one_sided_add_neighbor_sort(a,k);if(p){std::vector<I> b(a.begin(),a.end());assert(p->count<=500000);
        for(auto [i,r]:p->runs){for(U j=0;j<r;++j){I x=b[i];b[i]=b[i+1]+k;b[i+1]=x;}}
        assert(std::is_sorted(b.begin(),b.end()));}std::cout<<(p?"Yes":"No");}
    else if(slug=="ARC223B"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<count_divisible_sum_neighbor_swap_results(read(n),k)<<'\n';}}
    else if(slug=="ARC206B"){std::cin>>n;auto p=read(n,1),color=read(n);auto r=minimum_recolor_cost_for_adjacent_sort(p,color);U c=0;std::map<int,int> last;for(int i=0;i<n;++i){int x=r.recolored[i];assert(x>=1&&x<=n);auto it=last.find(x);if(it!=last.end())assert(it->second<p[i]);last[x]=p[i];if(x!=color[i])c+=color[i];}assert(c==r.cost);std::cout<<c;}
    else if(slug=="ARC186B"){std::cin>>n;auto a=read(n,1);auto r=count_permutations_from_previous_smaller(a);assert(r);detail::permutation(r->permutation);V st;for(int i=0;i<n;++i){while(!st.empty()&&r->permutation[st.back()]>r->permutation[i])st.pop_back();assert(a[i]==(st.empty()?-1:st.back()));st.push_back(i);}std::cout<<r->count;}
    else if(slug=="ARC213A"){std::cin>>n>>m;std::vector<V> target(n);std::vector<std::uint32_t> reward(n);for(int i=0;i<n;++i){std::cin>>reward[i];target[i]=read(m,1);}auto r=maximum_timed_permutation_rewards(target,reward,m);std::cout<<r.reward;}
    else if(slug=="ABC226F"){U e;std::cin>>n>>e;std::cout<<sum_permutation_order_powers(n,e);}
    else if(slug=="ABC470F"){std::cin>>n>>m;std::string s;std::cin>>s;V a(s.begin(),s.end());std::vector<Swap> edges(m);for(auto&[i,j]:edges){std::cin>>i>>j;--i;--j;}std::cout<<count_saturated_even_edge_swap_orbit(a,edges);}
    else if(slug=="AGC010E"){std::cin>>n;print(minimax_coprime_neighbor_swap_order(read(n)));}
    else if(slug=="AGC080C"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto r=prefix_extrema_swap_sort(p);if(r){assert(r->size()<=unsigned(n*n));
        for(auto [i,j]:*r){auto good=[&](int x){return p[x]==*std::min_element(p.begin(),p.begin()+x+1)||p[x]==*std::max_element(p.begin(),p.begin()+x+1);};assert(good(i)&&good(j));std::swap(p[i],p[j]);}
        assert(std::is_sorted(p.begin(),p.end()));}std::cout<<(r?"Yes":"No")<<'\n';}}
    else if(slug=="ARC221C"){std::cin>>t;while(t--){std::cin>>n;std::cout<<max_increasing_two_deque_transfers(read(n))<<'\n';}}
    else if(slug=="ARC140F"){std::cin>>n>>m;print(count_neighbor_difference_histogram(n,m));}
    else if(slug=="ARC231E"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_odd_inversion_arrays(read(n))<<'\n';}}
    else if(slug=="ABC227E"){std::string s;std::cin>>s>>k;V a;for(char c:s)a.push_back(c=='K'?0:c=='E'?1:2);std::cout<<count_three_label_adjacent_swap_ball(a,k);}
    else if(slug=="ARC171C"){std::cin>>n;std::vector<Swap> edges(n-1);for(auto&[i,j]:edges){std::cin>>i>>j;--i;--j;}std::cout<<count_single_use_tree_edge_swaps(n,edges);}
    else if(slug=="ARC180E"){std::cin>>n;print(minimum_lis_cost_with_inversion_thresholds(read(n)));}
    else if(slug=="ARC168C"){std::cin>>n>>k;std::string s;std::cin>>s;V a;for(char c:s)a.push_back(c-'A');std::cout<<count_three_label_arbitrary_swap_ball(a,k);}
    else if(slug=="ARC141C"){std::cin>>n;auto a=read(2*n,1),b=read(2*n,1);auto s=brackets_from_extreme_reading_orders(a,b);std::cout<<(s?*s:"-1");}
    else if(slug=="ARC169D"){std::cin>>n>>m;auto a=read(n);auto r=minimum_modular_increments_to_permutation(a,m);if(r){std::set<U> residues;U sum=0;for(int i=0;i<n;++i){assert(r->increments[i]<=r->rounds);sum+=r->increments[i];residues.insert((a[i]+r->increments[i])%n);}assert(sum==r->rounds*m&&residues.size()==unsigned(n));std::cout<<r->rounds;}else std::cout<<-1;}
    else if(slug=="ABC436E"){std::cin>>n;std::cout<<count_optimal_first_arbitrary_swaps(read(n,1));}
    else return 2;
}
