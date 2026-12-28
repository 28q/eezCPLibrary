#include "../daily/string/WordMultiplicityAndEditingProfiles.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int k;
if(op=="LC960"){int n;std::cin>>n;std::vector<S> a(n);for(auto& w:a)std::cin>>w;std::cout<<a.at(0).size()-longest_common_columns_sorting_each_word(a).size();}
else if(op=="LC2842"){std::cin>>s>>k;auto p=count_best_distinct_letter_extractions(s,k);std::cout<<(p?p->ways:0);}
else if(op=="LC2930"){std::cin>>k;std::array<int,3> need{1,2,1};std::cout<<count_words_covering_letter_inventory(k,26,need);}
else if(op=="LC2982"){std::cin>>s;auto p=longest_uniform_factor_with_k_starts(s,3);std::cout<<(p?p->length:-1);}
else if(op=="LC3234"){std::cin>>s;std::cout<<count_factors_dominating_squared_zeros(s);}
else if(op=="LC2949"){std::cin>>s>>k;std::cout<<count_balanced_vowel_factors_with_product_multiple(s,k);}
else if(op=="LC3306"){std::cin>>s>>k;std::cout<<count_factors_with_all_vowels_and_k_other(s,k);}
else if(op=="LC3325"){std::cin>>s>>k;std::cout<<count_factors_with_a_kfold_letter(s,k);}
else if(op=="LC3999"){std::cin>>k;std::vector<S> w(k);for(auto& x:w)std::cin>>x;auto groups=group_independent_parity_rotations(w);std::cout<<(groups.empty()?0:1+*std::max_element(groups.begin(),groups.end()));}
else if(op=="LC4106"){std::cin>>s>>t;for(auto [l,r]:mismatch_patch_intervals(s,t))std::cout<<2<<' '<<s.substr(l,r-l)<<' '<<t.substr(l,r-l)<<' ';}
else if(op=="LC3844"){std::cin>>s;auto [l,r]=longest_factor_palindromic_after_one_erasure(s);std::cout<<r-l;}
else return 3;}
