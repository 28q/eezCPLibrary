#include "../daily/string/NamedWordPrefixesAndBoundaryPlans.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;using Z=std::size_t;
int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t;int n,m,k;
if(op=="CF965E"){std::cin>>n;std::vector<S>w(n);for(auto& x:w)std::cin>>x;Z total=0;for(auto l:minimum_total_distinct_name_prefix_lengths(w))total+=l;std::cout<<total;}
else if(op=="CF1015F"){std::cin>>n>>s;std::cout<<count_dyck_words_containing_literal(n,s);}
else if(op=="CF832B"){std::cin>>s>>t>>n;DisjointClassStarPattern p(t,s);while(n--){std::cin>>s;std::cout<<(p.matches(s)?"YES":"NO")<<' ';}}
else if(op=="CF1476E"){std::cin>>n>>m>>k;std::vector<S>w(n);for(auto& x:w)std::cin>>x;std::vector<std::pair<S,Z>> q(m);for(auto& [x,i]:q){std::cin>>x>>i;--i;}auto p=order_dictionary_patterns_for_first_matches(w,q);if(p){for(auto& [x,i]:q){bool ok=false;for(auto j:*p){bool match=true;for(int h=0;h<k;++h)match&=(w[j][h]=='_'||w[j][h]==x[h]);if(match){ok=i==j;break;}}if(!ok)return 4;}}std::cout<<(p?"YES":"NO");}
else if(op=="CF873F"){std::cin>>n>>s>>t;std::cout<<longest_times_allowed_end_frequency(s,t).score;}
else if(op=="CF2045C"){std::cin>>s>>t;auto w=shortest_ambiguous_prefix_suffix_abbreviation(s,t);if(w){int ways=0;for(Z i=1;i<w->size();++i){auto l=w->substr(0,i),r=w->substr(i);ways+=s.starts_with(l)&&t.ends_with(r);}if(ways<2)return 4;}std::cout<<(w?int(w->size()):-1);}
else if(op=="CF747E"){std::cin>>s;auto p=preorder_arity_labels_by_depth(s);std::cout<<p.size()<<' ';for(auto& row:p)for(auto& name:row)std::cout<<name<<' ';}
else if(op=="CF1466C"){std::cin>>n;while(n--){std::cin>>s;std::cout<<minimum_replacements_avoiding_short_palindromes(s).edited.size()<<' ';}}
else if(op=="CF1673B"){std::cin>>n;while(n--){std::cin>>s;std::cout<<(factor_disproving_full_alphabet_balance(s)?"NO":"YES")<<' ';}}
else if(op=="CF780D"){std::cin>>n;std::vector<std::pair<S,S>>codes(n);for(auto& [a,b]:codes){std::cin>>s>>t;a=s.substr(0,3);b=s.substr(0,2)+t.front();}auto mode=assign_team_codes_with_reserved_primaries(codes);if(mode){std::set<S> chosen,forbid;for(Z i=0;i<codes.size();++i){bool second=(*mode)[i];if(!chosen.insert(second?codes[i].second:codes[i].first).second)return 4;if(second)forbid.insert(codes[i].first);}for(Z i=0;i<codes.size();++i)if(!(*mode)[i]&&forbid.contains(codes[i].first))return 4;}std::cout<<(mode?"YES":"NO");}
else return 3;}
