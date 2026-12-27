#include "../daily/string/NestedWordOperationsAndSubsequenceClasses.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char** argv){if(argc!=2)return 2;std::string op=argv[1],s,t;int n,m;
if(op=="arc125_d"||op=="abc381_f"){std::cin>>n;std::vector<int>a(n);for(auto& v:a){std::cin>>v;--v;}std::cout<<(op=="arc125_d"?count_uniquely_embedded_subsequences(a):longest_subsequence_of_distinct_equal_pairs(a,20));}
else if(op=="arc134_b"){std::cin>>n>>s;std::cout<<least_word_by_one_subsequence_reversal(s).word;}
else if(op=="abc455_e"){std::cin>>n>>s;std::cout<<count_factors_with_three_distinct_frequencies(s);}
else if(op=="arc127_b"){std::cin>>n>>m;auto w=minimax_column_balanced_words(n,m);for(auto& v:*w)std::cout<<v<<' ';}
else if(op=="agc049_b"){std::cin>>n>>s>>t;auto v=minimum_left_toggle_burns(s,t);if(v)std::cout<<*v;else std::cout<<-1;}
else if(op=="abc450_e"){std::cin>>s>>t>>n;FibonacciWordLetterCounts ix(s,t,1000000000000000000ULL,1000000000000000000ULL);while(n--){std::uint64_t l,r;char c;std::cin>>l>>r>>c;std::cout<<ix.count(l-1,r,c)<<' ';}}
else if(op=="abc433_g"){std::cin>>n;while(n--){std::cin>>s;std::cout<<(winning_first_letters_in_substring_game(s).empty()?"Bob":"Alice")<<' ';}}
else if(op=="arc194_d"){std::cin>>n>>s;std::cout<<count_balanced_factor_mirror_words(s);}
else if(op=="agc062_a"){std::cin>>n;while(n--){std::cin>>m>>s;std::cout<<last_letter_after_successor_partitions(s)<<' ';}}
else return 3;}
