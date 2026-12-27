#include "../daily/string/WordCorpusCountsAndLayouts.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;using V=std::vector<S>;
int main(int argc,char**argv){if(argc!=2)return 1;S id=argv[1],s,t;int n,k,m;auto words=[](S a){std::istringstream q(a);V b;while(q>>a)b.push_back(a);return b;};
if(id=="UVa732"){while(std::cin>>s>>t){std::cout<<"[\n";enumerate_word_stack_transcriptions(s,t,[](std::string_view op){for(char c:op)std::cout<<c<<' ';std::cout<<'\n';});std::cout<<"]\n";}return 0;}
if(id=="UVa1593"){V w;while(std::getline(std::cin,s))w.push_back(s);for(auto&x:align_ragged_word_columns(w))std::cout<<x<<'\n';return 0;}
if(id=="UVa11234"){std::cin>>n;while(n--){std::cin>>s;std::cout<<reverse_level_order_of_postfix_tree(s)<<'\n';}return 0;}
if(id=="UVa409"){int i=0;while(std::cin>>n>>k){V keys(n),lines(k);for(auto&v:keys)std::cin>>v;std::getline(std::cin,s);for(auto&v:lines)std::getline(std::cin,v);std::cout<<"Excuse Set #"<<++i<<'\n';for(auto j:most_keyword_rich_lines(keys,lines))std::cout<<lines[j]<<'\n';std::cout<<'\n';}return 0;}
if(id=="UVa400"){while(std::cin>>n){V w(n);for(auto&x:w)std::cin>>x;std::cout<<S(60,'-')<<'\n';for(auto&x:sorted_column_major_directory(w))std::cout<<x<<'\n';}return 0;}
int T;std::cin>>T;for(int i=1;i<=T;++i){std::cout<<"Case #"<<i<<": ";
if(id=="alphabetomials"){std::cin>>s>>k>>n;V dict(n),terms;for(auto&x:dict)std::cin>>x;std::replace(s.begin(),s.end(),'+',' ');auto rs=sum_letter_monomials_over_dictionary_phrases(dict,words(s),k);for(auto a:rs)std::cout<<a<<' ';}
else if(id=="bilingual"){std::cin>>n;std::getline(std::cin,s);std::vector<V>phrases;while(n--){std::getline(std::cin,s);phrases.push_back(words(s));}std::cout<<minimum_shared_bilingual_vocabulary(phrases);}
else if(id=="scrambled_words"){std::cin>>n;V items(n);for(auto&x:items)std::cin>>x;char c,d;std::uint64_t a,b,h,mod;std::cin>>c>>d>>m>>a>>b>>h>>mod;std::uint64_t u=c,v=d;s=S(1,c)+d;for(int j=2;j<m;++j){auto z=(a*v+b*u+h)%mod;u=v;v=z;s+=char('a'+z%26);}auto hit=dictionary_hits_with_scrambled_interiors(s,items);std::cout<<std::count(hit.begin(),hit.end(),true);}
else if(id=="sherlock_and_the_bit_strings"){std::uint64_t rank;std::cin>>n>>k>>rank;std::vector<ShortRangeBitCount> cs(k);for(auto&r:cs){std::cin>>r.l>>r.r>>r.ones;--r.l;}std::cout<<unrank_bit_word_with_short_range_counts(n,cs,rank).value();}
else if(id=="palindromic_deletions"){std::cin>>n>>s;std::cout<<expected_palindromes_after_random_erasures(s);}
else {return 1;}std::cout<<'\n';}}
