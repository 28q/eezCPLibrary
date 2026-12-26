#include "../daily/algorithm/PermutationClueRecovery.hpp"
#include "../daily/algorithm/PermutationOrderOptimization.hpp"
#include "../daily/algorithm/PermutationRestrictedMovePlans.hpp"
#include <iostream>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;
static V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return a;}
static void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<' ';std::cout<<'\n';}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    std::string slug=argv[1];int n,k,t;
    if(slug=="CF1141C"){std::cin>>n;auto z=permutation_from_adjacent_differences(read(n-1));if(z)print(*z,1);else std::cout<<-1;}
    else if(slug=="CF1851D"){std::cin>>t;while(t--){std::cin>>n;std::vector<std::int64_t>s(n-1);for(auto&x:s)std::cin>>x;std::cout<<(permutation_from_missing_prefix_sum(s)?"YES":"NO")<<'\n';}}
    else if(slug=="CF1837B"){std::cin>>t;while(t--){std::cin>>n;std::string s;std::cin>>s;V a;for(char c:s)a.push_back(c=='<'?1:-1);std::cout<<minimum_alphabet_comparison_order(a).alphabet_size<<'\n';}}
    else if(slug=="CF1525B"){std::cin>>t;while(t--){std::cin>>n;auto a=minimum_proper_subarray_sorts(read(n,1));std::cout<<(a?int(a->size()):-1)<<'\n';}}
    else if(slug=="ABC250C"){std::cin>>n>>k;V p(n);std::iota(p.begin(),p.end(),0);print(run_named_neighbor_swaps(p,read(k,1)),1);}
    else if(slug=="ABC296F"){std::cin>>n;auto a=read(n),b=read(n);std::cout<<(simultaneous_center_swap_plan(a,b)?"Yes":"No");}
    else if(slug=="ARC120C"){std::cin>>n;auto a=read(n),b=read(n);auto z=minimum_drifting_adjacent_swaps(a,b);if(z)std::cout<<z->swaps;else std::cout<<-1;}
    else if(slug=="ABC352D"){std::cin>>n>>k;std::cout<<minimum_consecutive_value_span(read(n,1),k)->width;}
    else if(slug=="ARC149B"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<maximum_common_column_lis_sum(a,b).score;}
    else if(slug=="ARC133B"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<longest_divisible_permutation_subsequence(a,b).positions.size();}
    else if(slug=="ARC160A"){std::uint64_t rank;std::cin>>n>>rank;print(ranked_single_reversal(read(n,1),rank-1)->permutation,1);}
    else if(slug=="ABC345C"){std::string s;std::cin>>s;V a(s.begin(),s.end());std::cout<<count_distinct_single_swap_results(a);}
    else return 2;
}
