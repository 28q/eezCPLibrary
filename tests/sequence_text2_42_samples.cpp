#include "../daily/string/WordQuotaRepairsAndBlockStatistics.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s;int n,k;
if(op=="LC3900"){std::cin>>s;auto p=longest_balanced_factor_after_one_swap(s);std::cout<<p.r-p.l;}
else if(op=="LC4091"){std::cin>>s;std::cout<<count_adjacent_factor_pairs_with_equal_diversities(s);}
else if(op=="LC2484"){std::cin>>s;std::cout<<count_five_digit_palindrome_extractions(s);}
else if(op=="LC2734"){std::cin>>s;auto [l,r]=*least_word_predecessor_interval(s);for(auto i=l;i<r;++i)s[i]=(s[i]=='a'?'z':char(s[i]-1));std::cout<<s;}
else if(op=="LC3799"){std::cin>>n;std::vector<S> words(n);for(auto& w:words)std::cin>>w;enumerate_distinct_word_rims(words,[&](auto ids){std::cout<<4<<' ';for(auto i:ids)std::cout<<words[i]<<' ';});}
else if(op=="LC3955"){std::cin>>n>>k;enumerate_cost_limited_nonadjacent_one_words(n,k,[](auto w){std::cout<<w<<' ';});}
else if(op=="LC4036"){std::cin>>n;while(n--){std::uint64_t v;std::cin>>v;for(auto [c,m]:greatest_word_from_adjacent_double_promotions(v))std::cout<<S(m,c);std::cout<<' ';}}
else if(op=="LC726"){std::cin>>s;for(auto& [k0,v]:count_symbols_in_grouped_formula(s)){std::cout<<k0;if(v>1)std::cout<<v;}}
else if(op=="LC902"){std::cin>>k;S ds;while(k--){char c;std::cin>>c;ds+=c;}std::uint64_t v;std::cin>>v;std::cout<<count_positive_decimals_using_digits_at_most(v,ds);}
else if(op=="LC420"){std::cin>>s;std::cout<<minimum_ascii_word_policy_edits(s);}
else return 3;}
