#include "../daily/string/IntervalAndInventoryWordRepairs.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int n,q,m,k,tc=1;if(op=="CF1789B"||op=="CF2145C"||op=="CF2086D"||op=="CF2039B")std::cin>>tc;while(tc--){
if(op=="CF1789B"){std::cin>>n>>s;std::cout<<(nonempty_binary_flip_to_palindrome(s)?"Yes":"No");}
else if(op=="CF2145C"){std::cin>>n>>s;auto [l,r]=shortest_erase_to_balance_two_letters(s);std::cout<<(r-l==n?-1:r-l);}
else if(op=="CF2086D"){std::array<int,26>a;for(int& x:a)std::cin>>x;std::cout<<count_anagrams_with_single_parity_per_letter(a);}
else if(op=="CF1847D"){std::cin>>n>>m>>q>>s;std::vector<std::pair<int,int>> is(m);for(auto& [l,r]:is){std::cin>>l>>r;--l;}DynamicOrderedIntervalWordMaximum ix(s,is);while(q--){std::cin>>k;std::cout<<ix.flip(k-1)<<' ';}}
else if(op=="CF1045I"){std::cin>>n;std::vector<S>w(n);for(auto& v:w)std::cin>>v;std::cout<<count_pairs_with_palindromic_concatenation_anagrams(w);}
else if(op=="CF533E"){std::cin>>n>>s>>t;std::cout<<common_single_insertion_completions(s,t).size();}
else if(op=="CF494B"){std::cin>>s>>t;std::cout<<count_disjoint_factor_families_containing_literal(s,t);}
else if(op=="CF476E"){std::cin>>s>>t;for(int x:maximum_nonoverlapping_occurrences_by_exact_deletions(s,t))std::cout<<x<<' ';}
else if(op=="CF118C"){std::cin>>n>>k>>s;auto p=least_cost_to_repeat_a_digit(s,k);std::cout<<p->cost<<' '<<p->word;}
else if(op=="CF2039B"){std::cin>>s;auto p=factor_with_even_distinct_substring_count(s);if(p){auto w=s.substr(p->first,p->second-p->first);std::set<S>x;for(unsigned l=0;l<w.size();++l)for(auto r=l+1;r<=w.size();++r)x.insert(w.substr(l,r-l));if(w.empty()||x.size()%2)return 4;}std::cout<<(p?"YES":"NO");}
else return 3;
std::cout<<' ';}}
