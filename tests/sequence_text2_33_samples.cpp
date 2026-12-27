#include "../daily/string/OrderedWordChoiceAndRotationProfiles.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t;std::size_t n,k,q;unsigned a,b;
if(op=="abc225_f"){std::cin>>n>>k;std::vector<std::string> w(n);for(auto& x:w)std::cin>>x;std::cout<<*least_concatenation_of_exactly_k_word_cards(w,k);}
else if(op=="abc272_f"){std::cin>>n>>s>>t;std::cout<<count_ordered_rotation_pairs_not_greater(s,t);}
else if(op=="abc282_c"){std::cin>>n>>s;std::cout<<rewrite_delimiters_outside_paired_quotes(s)->word;}
else if(op=="abc285_b"){std::cin>>n>>s;for(auto x:all_shifts_initial_derangement_lengths(s))std::cout<<x<<' ';}
else if(op=="abc285_f"){std::cin>>n>>s>>q;DynamicSortedWordFactorIndex ix(s);while(q--){std::cin>>a>>k;if(a==1){char c;std::cin>>c;ix.assign(k-1,c);}else{std::cin>>n;std::cout<<(ix.is_sorted_global_factor(k-1,n)?"Yes":"No")<<' ';}}}
else if(op=="abc286_c"){std::cin>>n>>a>>b>>s;std::cout<<minimize_left_rotation_and_palindrome_replacements(s,a,b).cost;}
else if(op=="abc344_d"){std::cin>>s>>n;std::vector<std::vector<std::string>> bags(n);for(auto& bag:bags){std::cin>>k;bag.resize(k);for(auto& v:bag)std::cin>>v;}auto p=minimum_ordered_bag_word_assembly(s,bags);std::cout<<(p?int(p->choices.size()):-1);}
else if(op=="abc377_g"){std::cin>>n;EarlierWordEndEditIndex ix;while(n--){std::cin>>s;std::cout<<ix.nearest_then_insert(s).cost<<' ';}}
else if(op=="abc299_f"){std::cin>>s;std::cout<<count_distinct_nonempty_square_subsequence_roots(s);}
else if(op=="abc283_d"){std::cin>>s;std::cout<<(first_scoped_letter_conflict(s)?"No":"Yes");}
else return 3;}
