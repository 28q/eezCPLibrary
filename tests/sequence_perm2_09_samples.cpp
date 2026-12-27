#include "../daily/algorithm/PermutationOrderExpectation.hpp"
#include "../daily/algorithm/PermutationTwoTrackProcesses.hpp"
#include "../daily/algorithm/PermutationImplicitOrderQueries.hpp"
#include "../daily/algorithm/PermutationValueSortingObjectives.hpp"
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
    if(slug=="ARC213D"){std::cin>>n>>k;print(sum_min_signed_inversions_by_fixed_label(n,k-1));}
    else if(slug=="CF1211E"){std::cin>>n;auto a=read(n);auto r=longest_initial_label_double_permutation(a);V x,y;for(int i=0;i<n;++i){if(r.color[i]==1)x.push_back(a[i]);if(r.color[i]==2)y.push_back(a[i]);if(!r.color[i])assert(a[i]>r.length);}assert(x==y);std::sort(x.begin(),x.end());for(int i=0;i<r.length;++i)assert(x[i]==i+1);assert(int(x.size())==r.length);std::cout<<2*r.length;}
    else if(slug=="CF1860C"){std::cin>>t;while(t--){std::cin>>n;std::cout<<lucky_misere_left_smaller_positions(read(n,1)).size()<<'\n';}}
    else if(slug=="CF1783F"){std::cin>>n;auto a=read(n,1),b=read(n,1);auto r=minimum_synchronous_two_permutation_fixes(a,b);for(int i:r){std::iter_swap(a.begin()+i,std::find(a.begin(),a.end(),i));std::iter_swap(b.begin()+i,std::find(b.begin(),b.end(),i));}assert(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()));std::cout<<r.size();}
    else if(slug=="CF1698E"){std::cin>>t;while(t--){std::cin>>n>>k;auto a=read(n,1),b=read(n);for(int& x:b)if(x!=-1)--x;std::cout<<count_expiring_label_swap_targets(a,b,k)<<'\n';}}
    else if(slug=="CF1473C"){std::cin>>t;while(t--){std::cin>>n>>k;print(lex_max_mountain_relabel(n,k),1);}}
    else if(slug=="CF1481E"){std::cin>>n;std::cout<<min_single_tail_moves_to_color_blocks(read(n));}
    else if(slug=="CF1443E"){std::cin>>n>>t;LexPermutationAdvanceRangeSum q(n);while(t--){std::cin>>k;if(k==1){int l,r;std::cin>>l>>r;std::cout<<q.sum(l-1,r)+r-l+1<<'\n';}else{U x;std::cin>>x;q.advance(x);}}}
    else if(slug=="CF1401F"){std::cin>>n>>t;XorIndexRangeSum q(read(1<<n));while(t--){std::cin>>k;if(k==1){int i,x;std::cin>>i>>x;q.set(i-1,x);}else if(k==2){std::cin>>m;q.reverse_blocks(m);}else if(k==3){std::cin>>m;q.swap_halves(m);}else{int l,r;std::cin>>l>>r;std::cout<<q.sum(l-1,r)<<'\n';}}}
    else if(slug=="CF2222D"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),p=maximum_prefix_difference_weighted_inversion_permutation(a);detail::permutation(p);I score=0;for(int i=0;i<n;++i){I w=0;for(int j=i+1;j<n;++j){w+=a[j-1];if(p[i]>p[j])score+=w;}}std::cout<<score<<'\n';}}
    else if(slug=="CF1946E"){std::cin>>t;while(t--){std::cin>>n>>m>>k;auto a=read(m,1),b=read(k,1);std::cout<<count_permutations_with_record_position_lists(n,a,b)<<'\n';}}
    else if(slug=="CF1927E"){std::cin>>t;while(t--){std::cin>>n>>k;auto p=even_window_balanced_permutation(n,k);detail::permutation(p);I s=std::accumulate(p.begin(),p.begin()+k,I(0)),lo=s,hi=s;for(int i=k;i<n;++i){s+=p[i]-p[i-k];lo=std::min(lo,s);hi=std::max(hi,s);}assert(hi-lo<=1);std::cout<<"YES\n";}}
    else if(slug=="CF1827B1"){std::cin>>t;while(t--){std::cin>>n;std::cout<<sum_all_subarray_span_sort_costs(read(n))<<'\n';}}
    else if(slug=="CF2206H"){std::cin>>n;std::cout<<minimum_positive_reflection_sort_tail(read(n));}
    else if(slug=="CF2200G"){std::cin>>t;while(t--){I x;std::cin>>n>>x;std::vector<std::pair<char,I>> a(n);for(auto&[op,y]:a){std::string s;std::cin>>s;op=s[0];y=std::stoll(s.substr(1));}std::cout<<expected_uniform_affine_operation_order(x,a)<<'\n';}}
    else if(slug=="CF1339B"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),p=arrange_nondecreasing_neighbor_gaps(a);I last=0;for(int i=1;i<n;++i){I d=std::abs(I(p[i])-p[i-1]);assert(d>=last);last=d;}std::sort(a.begin(),a.end());std::sort(p.begin(),p.end());assert(a==p);std::cout<<"YES\n";}}
    else if(slug=="CF1926E"){std::cin>>t;while(t--){U a,b;std::cin>>a>>b;std::cout<<kth_label_by_two_adic_order(a,b)<<'\n';}}
    else if(slug=="CF1033C"){std::cin>>n;for(char x:permutation_value_multiple_jump_wins(read(n,1)))std::cout<<(x?'A':'B');}
    else if(slug=="CF1968D"){std::cin>>t;while(t--){int b,s;U turns;std::cin>>n>>turns>>b>>s;auto p=read(n,1),a=read(n);auto x=maximum_stay_or_cycle_reward(p,a,b-1,turns).score,y=maximum_stay_or_cycle_reward(p,a,s-1,turns).score;std::cout<<(x==y?"Draw":x>y?"Bodya":"Sasha")<<'\n';}}
    else if(slug=="CF1859C"){std::cin>>t;while(t--){std::cin>>n;auto r=maximize_dot_product_minus_maximum_term(n);detail::permutation(r.permutation);std::cout<<r.score<<'\n';}}
    else if(slug=="CF1866C"){std::cin>>n;std::vector<std::vector<std::pair<int,int>>> e(n);for(auto& a:e){std::cin>>m;a.resize(m);for(auto&[v,w]:a){std::cin>>v>>w;--v;}}std::cout<<unfolded_dag_binary_inversions(e)[0].inversions;}
    else if(slug=="CF1635C"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto r=rightward_difference_sort_plan(a);if(!r)std::cout<<"NO\n";else{assert(r->size()<=a.size());std::vector<I>x(a.begin(),a.end());for(auto[i,j,k]:*r){assert(i<j&&j<k);x[i]=x[j]-x[k];}assert(std::is_sorted(x.begin(),x.end()));std::cout<<"YES\n";}}}
    else if(slug=="CF1861D"){std::cin>>t;while(t--){std::cin>>n;std::cout<<min_segment_integer_multiplications_to_strict_order(read(n))<<'\n';}}
    else if(slug=="CF1809D"){std::cin>>t;while(t--){std::string s;std::cin>>s;V a;for(char c:s)a.push_back(c-'0');std::cout<<minimum_binary_sort_swap_or_delete_cost(a)<<'\n';}}
    else if(slug=="CF1747C"){std::cin>>t;while(t--){std::cin>>n;std::cout<<(first_decrement_and_swap_wins(read(n))?"Alice":"Bob")<<'\n';}}
    else return 2;
}
