#include "../daily/string/LetterFrequencyEditProfiles.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t;std::size_t k,x,y,z;
    if(op=="LC2272"){std::cin>>s;auto q=maximum_two_present_letter_gap(s);std::cout<<(q?q->gap:0);}
    else if(op=="LC2745"){std::cin>>x>>y>>z;std::cout<<longest_triple_free_block_word(x,y,z).word.size();}
    else if(op=="LC3031"){std::cin>>s>>k;std::cout<<RevertByBlockChopIndex(s).minimum(k);}
    else if(op=="LC3039"){std::cin>>s;std::cout<<first_each_letter_erasure_rounds(s).final_nonempty;}
    else if(op=="LC3081"){std::cin>>s;std::cout<<least_filling_with_minimum_equal_pairs(s);}
    else if(op=="LC3137"){std::cin>>s>>k;std::cout<<minimum_aligned_copies_to_periodic(s,k).overwrite.size();}
    else if(op=="LC3144"){std::cin>>s;std::cout<<minimum_uniform_frequency_parts(s).size();}
    else if(op=="LC3316"){std::cin>>s>>t>>k;std::vector<std::size_t> p(k);for(auto& v:p)std::cin>>v;std::cout<<*maximum_removable_designated_letters(s,t,p);}
    else if(op=="LC3333"){std::cin>>s>>k;std::cout<<count_long_press_sources_with_length_floor(s,k);}
    else if(op=="LC3412"){std::cin>>s;std::cout<<pair_with_latest_unmarked_mirror(s).score;}
    else return 3;}
