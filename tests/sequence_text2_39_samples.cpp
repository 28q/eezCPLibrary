#include "../daily/string/StructuredWordRepairsAndRepetitionQueries.hpp"
#include <iomanip>
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t;std::size_t k,q,d;std::cin>>std::boolalpha;std::cout<<std::boolalpha;
if(op=="LC2301"){std::cin>>s>>t>>k;std::vector<std::pair<char,char>>map(k);for(auto& [a,b]:map){std::cin>>d>>a>>b;if(d!=2)return 3;}std::cout<<!matches_after_single_step_letter_substitutions(s,t,map).empty();}
else if(op=="LC2767"){std::cin>>s;auto p=fewest_binary_power_of_five_pieces(s);std::cout<<(p?int(p->size()):-1);}
else if(op=="LC2019"){std::cin>>s>>k;auto plan=grade_add_multiply_parenthesizations(s);int total=0;while(k--){int v;std::cin>>v;total+=plan.points(v);}std::cout<<total;}
else if(op=="LC2911"){std::cin>>s>>k;std::cout<<*minimum_semipalindrome_partition_changes(s,int(k));}
else if(op=="LC2147"){std::cin>>s;std::cout<<count_partitions_with_exactly_k_markers(s,2);}
else if(op=="LC4105"){std::uint64_t x,y;std::cin>>s>>t>>x>>y;std::cout<<bool(first_power_substring_in_power(s,t,x,y));}
else if(op=="LC3365"){std::cin>>s>>t>>k;std::cout<<bool(reorder_equal_width_word_blocks(s,t,k));}
else if(op=="LC301"){std::cin>>s;for(auto& w:all_minimum_parenthesis_deletion_results(s))std::cout<<std::quoted(w)<<' ';}
else if(op=="LC1316"){std::cin>>s;std::cout<<count_distinct_contiguous_square_words(s);}
else if(op=="LC3926"){std::cin>>k;ChunkedHyphenatedWordCounter c;while(k--){std::cin>>std::quoted(s);c.append(s);}c.finish();std::cin>>q;while(q--){std::cin>>std::quoted(t);std::cout<<c.count(t)<<' ';}}
else return 3;}
