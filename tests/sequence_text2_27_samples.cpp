#include "../daily/string/GreedyPartitionAndMirrorPrograms.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t;std::size_t k,q,l,r,z,o;
    if(op=="LC3003"){std::cin>>s>>k;std::cout<<maximize_greedy_alphabet_pieces_after_one_edit(s,int(k)).pieces;}
    else if(op=="LC3261"){std::cin>>s>>k>>q;BinaryMinorityWindowCountIndex idx(s,k);while(q--){std::size_t width;std::cin>>width>>l>>r;if(width!=2)return 4;std::cout<<idx.count(l,r+1)<<' ';}}
    else if(op=="LC3106"){std::cin>>s>>k;std::cout<<least_word_with_local_cyclic_budget(s,k).word;}
    else if(op=="LC3361"){std::array<std::uint64_t,26> a{},b{};std::cin>>s>>t>>k;if(k!=26)return 4;for(auto& x:a)std::cin>>x;std::cin>>k;if(k!=26)return 4;for(auto& x:b)std::cin>>x;std::cout<<minimum_directional_letter_walk_cost(s,t,a,b);}
    else if(op=="LC2466"){std::cin>>l>>r>>z>>o;std::cout<<count_two_uniform_append_words(l,r,z,o);}
    else if(op=="LC2243"){std::cin>>s>>k;std::cout<<reduce_decimal_digit_sum_blocks(s,k);}
    else if(op=="LC3563"){std::cin>>s;std::cout<<least_word_after_neighbor_letter_pair_removals(s);}
    else if(op=="LC3504"){std::cin>>s>>t;std::cout<<longest_palindrome_by_two_contiguous_factors(s,t);}
    else if(op=="LC3474"){std::cin>>s>>t;std::cout<<least_word_for_exact_literal_window_mask(s,t).value_or("");}
    else if(op=="LC3389"){std::cin>>s;std::cout<<equalize_frequencies_by_deleting_adding_or_promoting(s).cost;}
    else return 3;}
