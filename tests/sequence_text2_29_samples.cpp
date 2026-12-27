#include "../daily/string/BinaryRepairsAndIndexedRewrites.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t,w;std::size_t n,m,k;unsigned f,b,c;
if(op=="LC3777"){std::cin>>s>>n;AlternatingRunDeletionIndex idx(s);while(n--){int kind;std::cin>>m>>kind>>k;if(kind==1){s.at(k)=s.at(k)=='A'?'B':'A';idx.assign(k,s[k]);}else {std::size_t r;std::cin>>r;std::cout<<idx.min_erases(k,r+1)<<' ';}}}
else if(op=="LC3980"){std::cin>>s>>t;auto p=binary_raise_or_reset_adjacent_ones(s,t);std::cout<<(p?int(p->steps.size()):-1);}
else if(op=="LC3922"){std::cin>>s;std::cout<<repair_no_011_or_110_subsequence(s).first;}
else if(op=="LC3800"){std::cin>>s>>t>>f>>b>>c;std::cout<<*minimum_binary_row_column_repair_cost(s,t,f,b,c);}
else if(op=="LC3981"){std::cin>>s>>t>>w;std::cout<<count_two_source_partial_embeddings(s,t,w);}
else if(op=="LC3816"){std::cin>>s;std::cout<<least_subsequence_preserving_all_present_letters(s);}
else if(op=="LC3844"){std::cin>>s;auto p=longest_one_erasure_palindromic_factor(s);std::cout<<p.second-p.first;}
else if(op=="LC4073"){std::uint64_t v;std::cin>>v;std::cout<<count_words_glued_at_unlike_odd_runs(v);}
else if(op=="LC3853"){std::cin>>s>>k;std::cout<<merge_leftmost_close_equal_letters(s,k).word;}
else if(op=="LC3995"){std::cin>>s>>t>>n;std::vector<DisjointWildcardRewrite> rules(n);for(auto& x:rules){std::cin>>m>>x.pattern>>x.replacement;if(m!=2)return 4;}std::cin>>m;if(m!=n)return 4;for(auto& x:rules)std::cin>>x.base_cost;auto p=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);std::cout<<(p?std::int64_t(p->cost):-1);}
else return 3;}
