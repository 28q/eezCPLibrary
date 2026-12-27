#include "../daily/string/BinaryWordBudgetsAndAssemblies.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s;std::size_t n,k,t;unsigned a,b;
if(op=="LC3646"){std::cin>>s;std::cout<<next_palindromic_decimal_with_self_counted_digits(s).value();}
else if(op=="CF1511D"){std::cin>>n>>k;auto w=minimize_equal_adjacent_bigram_collisions(n,int(k));std::map<std::string,unsigned> f;std::uint64_t sum=0;for(std::size_t i=1;i<w.size();++i)sum+=f[w.substr(i-1,2)]++;std::cout<<sum;}
else if(op=="CF1411D"){std::cin>>s>>a>>b;std::cout<<fill_binary_holes_minimizing_pair_penalties(s,a,b).first;}
else if(op=="CF1628B"){std::cin>>t;while(t--){std::cin>>n;std::vector<std::string>w(n);for(auto& v:w)std::cin>>v;std::cout<<(palindrome_from_ordered_short_pieces(w)?"YES":"NO")<<' ';}}
else if(op=="CF1691C"){std::cin>>t;while(t--){std::cin>>n>>k>>s;std::cout<<minimize_adjacent_binary_decimal_sum(s,k).sum<<' ';}}
else if(op=="CF1659B"){std::cin>>t;while(t--){std::cin>>n>>k>>s;std::cout<<lex_greatest_after_all_but_one_bit_flips(s,k).word<<' ';}}
else if(op=="CF1781C"){std::cin>>t;while(t--){std::cin>>n>>s;std::cout<<replace_to_equal_positive_letter_counts(s).first<<' ';}}
else if(op=="CF1800F"){std::cin>>n;std::vector<std::string>w(n);for(auto& v:w)std::cin>>v;std::cout<<count_word_pairs_missing_one_with_odd_counts(w);}
else if(op=="CF1748B"){std::cin>>t;while(t--){std::cin>>n>>s;std::cout<<count_factors_with_no_frequency_above_diversity(s)<<' ';}}
else if(op=="CF1867B"){std::cin>>t;while(t--){std::cin>>n>>s;for(bool v:bit_flip_cardinalities_for_palindrome(s))std::cout<<v;std::cout<<' ';}}
else return 3;}
