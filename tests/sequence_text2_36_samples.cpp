#include "../daily/string/TandemAndMirrorWordConstructions.hpp"
#include <iostream>
#include <map>
using namespace eez::daily;using S=std::string;
static bool sub(S a,S b){std::size_t j=0;for(char c:b)if(j<a.size()&&a[j]==c)++j;return j==a.size();}
static bool match(S p,S w){std::vector<bool> v(w.size()+1);v[0]=true;for(char c:p){if(c=='*'){for(unsigned j=1;j<=w.size();++j)v[j]=v[j]||v[j-1];}
    else{for(auto j=w.size();j>0;--j)v[j]=v[j-1]&&w[j-1]==c;v[0]=false;}}return v.back();}
int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,b;int cases,n,l,r,x,y;std::cin>>cases;while(cases--){
if(op=="CF1508A"){std::array<S,3>w;std::cin>>n>>w[0]>>w[1]>>w[2];auto o=bounded_superword_for_two_of_three_binary_words(w);if(int(o.word.size())>3*n||o.word.find_first_not_of("01")!=s.npos||!sub(w[o.first],o.word)||!sub(w[o.second],o.word)||o.first==o.second)return 4;std::cout<<"OK";}
else if(op=="CF1685B"){std::cin>>l>>r>>x>>y>>s;std::cout<<(tile_with_prescribed_oriented_digraphs(s,l,r,x,y)?"YES":"NO");}
else if(op=="CF1860A"){std::cin>>s;auto p=avoid_a_literal_in_double_length_dyck_word(s);if(p){int bal=0;for(char c:*p){bal+=c=='('?1:-1;if(bal<0)return 4;}if(bal||p->size()!=2*s.size()||p->find(s)!=s.npos)return 4;}std::cout<<(p?"YES":"NO");}
else if(op=="CF1799C"){std::cin>>s;std::cout<<least_bidirectional_anagram_ceiling(s);}
else if(op=="CF1554D"){std::cin>>n;auto w=word_with_only_odd_substring_multiplicities(n);if(int(w.size())!=n)return 4;std::map<S,int> seen;for(int i=0;i<n;++i)for(int j=i+1;j<=n;++j)++seen[w.substr(i,j-i)];for(auto& z:seen)if(z.second%2==0)return 4;std::cout<<"OK";}
else if(op=="CF1948D"){std::cin>>s;auto z=longest_wildcard_tandem_factor(s);std::cout<<z.r-z.l;}
else if(op=="CF1950E"){std::cin>>n>>s;std::cout<<shortest_period_after_one_substitution(s).size();}
else if(op=="CF1968G2"){std::cin>>n>>l>>r>>s;auto a=maximum_common_prefix_for_each_partition_count(s);for(int j=l;j<=r;++j)std::cout<<a[j]<<' ';}
else if(op=="CF1822E"){std::cin>>n>>s;auto a=minimum_swaps_to_derange_mirror_pairs(s);std::cout<<(a?int(*a):-1);}
else if(op=="CF1796B"){std::cin>>s>>b;auto p=common_pattern_with_no_more_stars_than_letters(s,b);if(p&&(!match(*p,s)||!match(*p,b)||2*std::size_t(std::count(p->begin(),p->end(),'*'))>p->size()))return 4;std::cout<<(p?"YES":"NO");}
else return 3;
std::cout<<' ';}}
