#include "../daily/string/BracketWalksAndLiteralAssembly.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;using Z=std::size_t;
int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t,lo,hi;int n,m,k,q,T=1;if(op!="CF1838D"&&op!="CF723B")std::cin>>T;while(T--){
if(op=="CF1838D"){std::cin>>n>>q>>s;DynamicDyckWalkOnWord ix(s);while(q--){std::cin>>k;std::cout<<(ix.flip(k-1)?"YES":"NO")<<' ';}}
else if(op=="CF1750E"){std::cin>>n>>s;std::cout<<sum_balancing_costs_by_rotations_or_insertions(s);}
else if(op=="CF1624E"){std::cin>>n>>m;std::vector<S> w(n);for(auto& a:w)std::cin>>a;std::cin>>t;auto p=spell_by_multiword_factors_of_length_at_least_two(w,t);if(p){S r;for(auto [i,l,k0]:*p){if(i>=w.size()||l+k0>w[i].size()||k0<2)return 4;r+=w[i].substr(l,k0);}if(r!=t)return 4;}std::cout<<(p?"YES":"NO");}
else if(op=="CF1085E"){std::cin>>k>>s>>lo>>hi;auto key=relabel_word_into_lexicographic_interval(s,lo,hi,k);if(key){S a=*key;std::sort(a.begin(),a.end());for(int j=0;j<k;++j)if(a[j]!='a'+j)return 4;S r;for(char c:s)r+=(*key)[c-'a'];if(r<lo||r>hi)return 4;}std::cout<<(key?"YES":"NO");}
else if(op=="CF2065B"){std::cin>>s;std::cout<<shortest_by_equal_pair_repaint_merge(s).length;}
else if(op=="CF1935A"){std::uint64_t count;std::cin>>count>>s;std::cout<<least_word_after_exact_reversals_or_mirror_appends(s,count);}
else if(op=="CF1997A"){std::cin>>s;auto p=*maximize_typing_transitions_by_one_insertion(s);s.insert(p.index,1,p.letter);int score=2;for(Z i=1;i<s.size();++i)score+=1+(s[i-1]!=s[i]);if(p.score!=std::uint64_t(score))return 4;std::cout<<score;}
else if(op=="CF723B"){std::cin>>n>>s;auto levels=word_runs_by_parenthesis_depth(s);std::cout<<levels[0].longest<<' '<<(levels.size()>1?levels[1].words:0);}
else if(op=="CF1673A"){std::cin>>s;auto x=even_odd_factor_take_game_margin(s);std::cout<<(x>0?"Alice":"Bob")<<' '<<std::abs(x);}
else if(op=="CF1666D"){std::cin>>s>>t;std::cout<<(erase_chosen_letters_first_occurrences(s,t)?"YES":"NO");}
else return 3;
std::cout<<' ';}}
