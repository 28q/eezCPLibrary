#include "../daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int tc=1,n,m,q;if(op!="CF123A"&&op!="CF1307C")std::cin>>tc;
while(tc--){
if(op=="CF123A"){std::cin>>s;auto p=anagram_equal_on_prime_multiples(s);if(p){auto w=*p;std::sort(w.begin(),w.end());std::sort(s.begin(),s.end());if(w!=s)return 4;for(std::size_t d=2;d<=w.size();++d)for(auto i=d;i<=w.size();i+=d)if((*p)[i-1]!=(*p)[d-1])return 4;}std::cout<<(p?"YES":"NO");}
else if(op=="CF1617A"){std::cin>>s>>t;std::cout<<least_lowercase_anagram_avoiding_abc_permutation(s,t);}
else if(op=="CF1898E"){std::cin>>n>>m>>s>>t;std::cout<<(can_sort_factors_and_erase_to_word(s,t)?"YES":"NO");}
else if(op=="CF1845C"){S lo,hi;std::cin>>s>>m>>lo>>hi;std::cout<<(absent_subsequence_with_digit_ranges(s,lo,hi)?"YES":"NO");}
else if(op=="CF1795A"){std::cin>>n>>m>>s>>t;std::cout<<(nearest_alternating_tower_split(s,t)?"YES":"NO");}
else if(op=="CF1706A"){std::cin>>n>>m;std::vector<std::size_t> a(n);for(auto& i:a){std::cin>>i;--i;}std::cout<<lexicographically_mark_mirror_pairs(m,a);}
else if(op=="CF1307C"){std::cin>>s;std::cout<<most_frequent_arithmetic_step_word(s).count;}
else if(op=="CF1451B"){std::cin>>n>>q>>s;GappedFactorEmbeddingIndex ix(s);while(q--){int l,r;std::cin>>l>>r;std::cout<<(ix.move_endpoint(l-1,r)?"YES":"NO")<<' ';}}
else if(op=="CF1915D"){std::cin>>n>>s;auto p=split_cv_cvc_syllables(s);if(!p)return 4;std::size_t start=0;for(auto r:*p){if(start)std::cout<<'.';std::cout<<s.substr(start,r-start);start=r;}}
else if(op=="CF1984D"){std::cin>>s;std::cout<<count_repeatable_word_with_neutral_fill(s);}
else return 3;
std::cout<<' ';}}
