#include "../daily/string/WordMorphismsAndCutProfiles.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t;std::size_t n,r;
if(op=="LC3260"){int digits,mod;std::cin>>digits>>mod;std::cout<<largest_divisible_decimal_palindrome(digits,mod).value_or("-");}
else if(op=="LC3337"){std::array<unsigned,26>a;std::cin>>s>>r>>n;if(n!=26)return 4;for(auto& x:a)std::cin>>x;std::uint64_t count=0;for(auto x:cyclic_successor_expansion_histogram(s,r,a))count+=x;std::cout<<count%1000000007;}
else if(op=="LC3557"){std::cin>>s;std::cout<<pack_same_ends_with_length_floor(s).size();}
else if(op=="LC3579"){std::cin>>s>>t;std::cout<<minimize_segment_replace_swap_reverse(s,t)->cost;}
else if(op=="LC3597"){std::cin>>s;std::vector<std::string> words{""};for(auto token:parse_shortest_novel_phrases(s).tokens){words.push_back(words[token.parent]+token.letter);std::cout<<words.back()<<' ';}}
else if(op=="LC3598"){std::cin>>n;std::vector<std::string> a(n);for(auto& x:a)std::cin>>x;for(auto v:maximum_adjacent_lcp_after_omitting_each(a))std::cout<<v<<' ';}
else if(op=="LC3614"){std::cin>>s>>n;std::cout<<ThreeKeyDisplayIndex(s).at(n).value_or('.');}
else if(op=="LC3628"){std::cin>>s;std::cout<<maximize_triple_embeddings_one_insert(s).count;}
else if(op=="LC3639"){std::cin>>s>>n;std::vector<std::size_t> order(n);for(auto& x:order)std::cin>>x;std::cin>>r;auto q=first_mark_round_covering_substrings(s.size(),order,r);std::cout<<(q?int(*q)-1:-1);}
else if(op=="LC3714"){std::cin>>s;auto p=longest_balanced_ternary_factor(s);std::cout<<p.second-p.first;}
else if(op=="LC3734"){std::cin>>s>>t;std::cout<<least_palindromic_bag_above_target(s,t).value_or("");}
else return 3;}
