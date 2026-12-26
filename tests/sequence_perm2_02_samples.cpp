#include "../daily/algorithm/PermutationAdvancedMoves.hpp"
#include "../daily/algorithm/PermutationScheduledTransformations.hpp"
#include "../daily/algorithm/PermutationArrangementCounting.hpp"
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;
static V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return a;}
static void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,k,t;
    if(slug=="ARC151B"){std::uint64_t m;std::cin>>n>>m;std::cout<<count_lex_smaller_than_permutation_image(read(n,1),m);}
    else if(slug=="CF1672D"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=read(n);std::cout<<(equal_endpoint_left_rotations_reachable(a,b)?"YES":"NO")<<'\n';}}
    else if(slug=="ABC253G"){std::uint64_t l,r;std::cin>>n>>l>>r;V a(n);std::iota(a.begin(),a.end(),1);print(apply_lexicographic_pair_swap_interval(a,l-1,r));}
    else if(slug=="ABC201F"){std::cin>>n;auto p=read(n,1);V a(n),b(n),c(n);for(int i=0;i<n;++i)std::cin>>a[i]>>b[i]>>c[i];std::cout<<minimum_weighted_reinsertion_sort(p,a,b,c).cost;}
    else if(slug=="ARC181D"){std::cin>>n;auto p=read(n,1);std::cin>>k;for(auto x:nondecreasing_prefix_bubble_inversions(p,read(k)))std::cout<<x<<'\n';}
    else if(slug=="ABC470D"){std::cin>>n>>k;InverseSwapPermutation p(read(n,1));while(k--){int type;std::cin>>type;if(type==1){int x,y;std::cin>>x>>y;p.swap_positions(x-1,y-1);}else p.invert();}print(p.current(),1);}
    else if(slug=="ABC476E"){std::cin>>n>>k;IntervalExtremaSwapPermutation p(read(n,1));while(k--){int l,r;std::cin>>l>>r;p.swap_extrema(l-1,r);}print(p.current(),1);}
    else if(slug=="ARC176D"){std::uint64_t m;std::cin>>n>>m;std::cout<<summed_neighbor_differences_after_swaps(read(n,1),m);}
    else if(slug=="ABC214G"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<count_permutations_avoiding_two_permutations(a,b);}
    else if(slug=="ABC134F"){std::cin>>n>>k;std::cout<<count_permutations_absolute_displacement(n,k);}
    else if(slug=="ABC309G"){std::cin>>n>>k;std::cout<<count_band_avoiding_permutations(n,k);}
    else if(slug=="ABC282G"){std::uint32_t mod;std::cin>>n>>k>>mod;std::cout<<count_permutation_pairs_comparison_agreement(n,k,mod);}
    else return 2;
}
