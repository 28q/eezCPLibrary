#include "../daily/string/ConstrainedWordBagsAndPrefixes.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,a,b;std::size_t n,k,l,t=1;if(op=="CF1823D"||op=="CF1605C"||op=="CF1800B"||op=="CF1654B"||op=="CF1684A"||op=="CF1027A")std::cin>>t;
while(t--){if(op=="CF1823D"){std::cin>>n>>k;std::vector<std::pair<std::size_t,std::size_t>> q(k);for(auto& x:q)std::cin>>x.first;for(auto& x:q)std::cin>>x.second;std::cout<<(realize_distinct_palindrome_prefix_counts(n,q)?"YES":"NO");}
else if(op=="CF1238D"){std::cin>>n>>s;std::cout<<count_binary_factors_covered_by_nonsingle_palindromes(s);}
else if(op=="CF1605C"){std::cin>>n>>s;auto p=shortest_factor_with_strictly_dominant_first_letter(s);std::cout<<(p?int(p->second-p->first):-1);}
else if(op=="CF551B"){std::cin>>s>>a>>b;auto p=maximize_two_literal_copies_by_bag_reordering(s,a,b);std::cout<<p.first+p.second;}
else if(op=="CF1800B"){std::cin>>n>>k>>s;std::cout<<maximize_opposite_case_pairs_with_budget(s,k).pairs;}
else if(op=="CF1654B"){std::cin>>s;std::cout<<s.substr(strip_longest_prefix_occurring_again(s).remaining_from);}
else if(op=="CF1267L"){std::cin>>n>>l>>k>>s;std::cout<<(*allocate_fixed_width_words_minimizing_rank(s,n,l,k))[k-1];}
else if(op=="CF1138B"){std::cin>>n>>a>>b;std::cout<<(equal_size_complementary_role_split(a,b)?"YES":"NO");}
else if(op=="CF1684A"){std::cin>>s;std::cout<<minimum_last_survivor_after_mandatory_digit_swap_and_pop(s);}
else if(op=="CF1027A"){std::cin>>n>>s;std::cout<<(palindrome_after_every_letter_steps_exactly_once(s)?"YES":"NO");}
else return 3;
std::cout<<' ';}}
