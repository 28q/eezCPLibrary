#include "../daily/string/WordCompositionAndRailRepairs.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],a,b,c;std::size_t t=1,n,k;if(op!="CF1550E"&&op!="CF1578H"&&op!="CF883H")std::cin>>t;
while(t--){if(op=="CF1550E"){std::cin>>n>>k>>a;std::cout<<maximize_smallest_monochromatic_letter_run(a,int(k)).width;}
else if(op=="CF1730D"){std::cin>>n>>a>>b;std::cout<<(equal_rows_by_prefix_suffix_exchange(a,b)?"YES":"NO");}
else if(op=="CF1578H"){std::cin>>a;std::cout<<*order_of_unit_arrow_type(a);}
else if(op=="CF1451C"){std::cin>>n>>k>>a>>b;std::cout<<(adjacent_reordering_with_equal_batch_promotions(a,b,k)?"Yes":"No");}
else if(op=="CF2180B"){std::cin>>n;std::vector<std::string>w(n);for(auto& s:w)std::cin>>s;std::cout<<least_word_by_ordered_whole_piece_end_inserts(w).word;}
else if(op=="CF2178B"){std::cin>>a;std::cout<<force_equal_nearest_marker_distances(a)->first;}
else if(op=="CF1922A"){std::cin>>n>>a>>b>>c;std::cout<<(letter_template_accepting_two_rejecting_third(a,b,c)?"YES":"NO");}
else if(op=="CF1674C"){std::cin>>a>>b;auto p=count_a_replacements_from_uniform_source(a.size(),b);if(p.infinite)std::cout<<-1;else std::cout<<(std::uint64_t{1}<<p.power_of_two);}
else if(op=="CF883H"){std::cin>>n>>a;std::cout<<fewest_equal_length_palindromes_from_character_bag(a).size();}
else if(op=="CF1736D"){std::cin>>n>>a;std::cout<<(rotate_one_subsequence_to_create_binary_twins(a)?"YES":"NO");}
else return 3;
std::cout<<' ';}}
