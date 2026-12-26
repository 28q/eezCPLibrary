#include "../daily/string/PrefixErasureAndScreenPlans.hpp"
#include <iostream>
#include <numeric>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,t;std::size_t n,k,q;std::cin>>k;
    if(op=="CF1902E"){std::vector<std::string> w(k);for(auto& v:w)std::cin>>v;std::cout<<total_lengths_after_boundary_pair_collapses(w)<<'\n';return 0;}
    while(k--){
        if(op=="CF1917B"){std::cin>>n>>s;auto a=count_first_or_second_erasure_words_by_length(s);std::cout<<std::accumulate(a.begin()+1,a.end(),std::uint64_t{});}
        else if(op=="CF1913B"){std::cin>>s;std::cout<<minimum_deletions_to_disagree_with_prefix(s).deletions;}
        else if(op=="CF1905C"){std::cin>>n>>s;auto p=sort_by_largest_subsequence_rotations(s);std::cout<<(p?std::to_string(p->moves):"-1");}
        else if(op=="CF1907B"){std::cin>>s;std::cout<<edit_by_case_sensitive_backspaces(s);}
        else if(op=="CF1943B"){std::cin>>n>>q>>s;NonpalindromicLengthSumIndex idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<idx.sum(l-1,r)<<'\n';}continue;}
        else if(op=="CF1971D"){std::cin>>s;std::cout<<minimum_pieces_for_sorted_binary_rearrangement(s).pieces.size();}
        else if(op=="CF1989B"){std::cin>>s>>t;std::cout<<shortest_containing_factor_and_subsequence(s,t).word.size();}
        else if(op=="CF2025A"){std::cin>>s>>t;std::cout<<minimum_two_display_typing(s,t).seconds;}
        else if(op=="CF2050D"){std::cin>>s;std::cout<<greatest_decimal_by_paid_left_steps(s).word;}
        else return 3;
        std::cout<<'\n';
    }
}
