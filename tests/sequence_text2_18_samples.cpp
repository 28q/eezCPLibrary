#include "../daily/string/WordCollectionsAndParenthesisPlans.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,t;std::size_t n,k;std::uint64_t rank;
    if(op=="abc434_f"){std::cin>>k;while(k--){std::cin>>n;std::vector<std::string>w(n);for(auto& a:w)std::cin>>a;std::cout<<*second_word_block_permutation(w)<<'\n';}return 0;}
    if(op=="abc416_c"){std::cin>>n>>k>>rank;std::vector<std::string>w(n);for(auto& a:w)std::cin>>a;std::cout<<*ranked_fixed_count_word_concatenation(w,k,rank);}
    else if(op=="abc363_c"){std::cin>>n>>k>>s;std::cout<<count_palindrome_window_free_permutations(s,k);}
    else if(op=="abc433_c"||op=="abc433_f"){std::cin>>s;auto v=equal_halves_with_successor_digit(s);std::cout<<(op=="abc433_c"?v.substrings:v.subsequences_mod);}
    else if(op=="arc191_a"){std::cin>>n>>k>>s>>t;std::cout<<greatest_after_mandatory_decimal_writes(s,t);}
    else if(op=="arc201_c"){std::cin>>n;BinaryPrefixCoverSubsetCounter stock;while(n--){std::cin>>s;std::cout<<stock.add(s)<<'\n';}return 0;}
    else if(op=="arc175_b"){std::uint32_t a,b;std::cin>>n>>a>>b>>s;std::cout<<cheapest_dyck_by_swaps_or_flips(s,a,b)->cost;}
    else if(op=="abc381_e"){std::cin>>n>>k>>s;SlashBalancedSubsequenceIndex v(s);while(k--){std::size_t l,r;std::cin>>l>>r;std::cout<<v.longest(l-1,r)<<'\n';}return 0;}
    else return 3;
    std::cout<<'\n';
}
