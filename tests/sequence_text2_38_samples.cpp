#include "../daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;using Z=std::size_t;
int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t;Z n,k;
if(op=="LC1410"){std::getline(std::cin,s);std::cout<<decode_six_named_byte_references(s);}
else if(op=="CF121B"){std::uint64_t z;std::cin>>n>>z>>s;std::cout<<advance_leftmost_lucky_digit_rewrite(s,z);}
else if(op=="CF137E"){std::cin>>s;auto [l,c]=longest_vowel_limited_factor_count(s);if(l)std::cout<<l<<' '<<c;else std::cout<<"No solution";}
else if(op=="CF95A"){std::cin>>n;std::vector<S>w(n);for(auto& v:w)std::cin>>v;char c;std::cin>>s>>c;std::cout<<recolor_original_forbidden_letter_coverage(s,w,c);}
else if(op=="CF149E"){std::cin>>s>>n;int count=0;while(n--){std::cin>>t;count+=bool(spell_word_by_two_ordered_disjoint_factors(s,t));}std::cout<<count;}
else if(op=="CF79C"){std::cin>>s>>n;std::vector<S>w(n);for(auto& v:w)std::cin>>v;auto [l,r]=longest_factor_avoiding_all_dictionary_literals(s,w);for(auto& p:w)if(s.substr(l,r-l).find(p)!=s.npos)return 4;std::cout<<r-l;}
else if(op=="CF39J"){std::cin>>s>>t;auto p=all_single_erase_positions_for_target(s,t);if(p){std::cout<<p->second-p->first<<' ';for(auto i=p->first;i<p->second;++i)std::cout<<i+1<<' ';}else std::cout<<0;}
else if(op=="CF1624D"){int tc;std::cin>>tc;while(tc--){std::cin>>n>>k>>s;auto p=maximin_equal_length_palindrome_collection(s,k);std::cout<<(*p)[0].size()<<' ';}}
else if(op=="CF508B"){std::cin>>s;std::cout<<greatest_even_decimal_by_one_swap(s).value_or("-1");}
else if(op=="CF386C"){std::cin>>s;auto p=factor_diversity_histogram(s);std::cout<<p.size()-1;for(Z i=1;i<p.size();++i)std::cout<<' '<<p[i];}
else if(op=="CF525B"){std::cin>>s>>n;std::vector<Z> p(n);for(auto& v:p){std::cin>>v;--v;}std::cout<<apply_concentric_interval_reversals(s,p);}
else return 3;}
