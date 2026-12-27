#include "../daily/string/RankedWordFamiliesAndRhymePlans.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char** argv){if(argc!=2)return 2;std::string op=argv[1],s,t;int n,m,k;
if(op=="abc446_g"||op=="abc452_g"){std::cin>>n;std::vector<int>a(n);for(int& v:a)std::cin>>v;if(op=="abc446_g")std::cout<<SelfDescribingRunWords::distinct_subsequences(a);else std::cout<<SelfDescribingRunWords::distinct_factors(a);}
else if(op=="agc021_d"){std::cin>>s>>k;std::cout<<longest_palindromic_subsequence_after_replacements(s,k);}
else if(op=="arc127_c"){std::cin>>n>>s;std::cout<<*kth_bounded_width_binary_word(n,s);}
else if(op=="usaco897"){std::cin>>n>>m>>k;std::vector<std::pair<int,int>> w(n);for(auto& p:w)std::cin>>p.first>>p.second;while(m--){char c;std::cin>>c;s+=c;}std::cout<<count_rhyme_class_poems(w,k,s);}
else if(op=="usaco1232"){std::cin>>s>>n;ThreeLetterFissionIndex ix(s);while(n--){std::cin>>m>>k;std::cout<<(ix.single(m-1,k)=='C'?'Y':'N');}}
else if(op=="usaco1277"){std::cin>>n;while(n--){std::cin>>s;auto p=cheapest_end_trims_and_replacements(s,"MOO");std::cout<<(p?int(p->cost):-1)<<' ';}}
else if(op=="usaco741"){std::cin>>n>>m;std::vector<std::string>a(n),b(n);for(auto& w:a)std::cin>>w;for(auto& w:b)std::cin>>w;auto p=shortest_separating_aligned_block(a,b);std::cout<<(p?p->second-p->first:-1);}
else if(op=="usaco212"||op=="usaco206"){std::cin>>n;std::vector<std::string> ws(n);for(auto& w:ws)std::cin>>w;
    if(op=="usaco212"){auto a=possible_first_words_by_alphabet(ws);std::cout<<a.size()<<' ';for(auto i:a)std::cout<<ws[i]<<' ';}
    else{auto a=possible_unique_anagram_list_ranks(ws);for(auto [l,r]:*a)std::cout<<l<<' '<<r<<' ';}}
else if(op=="usaco1089"){std::cin>>s;std::cout<<minimum_passes_over_a_chosen_alphabet(s).passes;}
else return 3;}
