#include "../daily/string/FlatRepetitionAndWordTraceRepairs.hpp"
#include <iostream>
using namespace eez::daily;using S=std::string;
int main(int argc,char** argv){if(argc!=2)return 2;S op=argv[1],s,t;int n,m,k,T=1;if(op=="CF1547B"||op=="CF1660C"||op=="CF1650A"||op=="CF1927B"||op=="CF1995D")std::cin>>T;
while(T--){if(op=="CF825F"){std::cin>>s;std::cout<<shortest_flat_counted_block_encoding(s).cost;}
else if(op=="CF691C"||op=="CF697B"){std::cin>>s;auto d=normalize_nonnegative_decimal_notation(s);std::cout<<(op=="CF691C"?d.scientific():d.plain());}
else if(op=="CF727B"){std::cin>>s;std::cout<<sum_dotted_receipt_prices(s).formatted;}
else if(op=="CF1575A"){std::cin>>n>>m;std::vector<S>w(n);for(auto& x:w)std::cin>>x;for(auto i:order_words_alternating_byte_collation(w))std::cout<<i+1<<' ';}
else if(op=="CF1547B"){std::cin>>s;std::cout<<(alphabetical_deque_build_sides(s)?"YES":"NO");}
else if(op=="CF1660C"){std::cin>>s;std::cout<<s.size()-longest_equal_pair_concatenation_extraction(s).size();}
else if(op=="CF1650A"){std::cin>>s>>t;std::cout<<(keep_target_after_adjacent_pair_deletions(s,t)?"YES":"NO");}
else if(op=="CF1927B"){std::cin>>n;std::vector<int> a(n);for(int& x:a)std::cin>>x;auto w=least_word_with_prior_letter_counts(a);if(!w)return 4;std::array<int,26> f{};for(int i=0;i<n;++i)if(f[(*w)[i]-'a']++!=a[i])return 4;std::cout<<"OK";}
else if(op=="CF1995D"){std::cin>>n>>m>>k>>s;std::cout<<std::popcount(minimum_word_ending_alphabet_for_bounded_pieces(s,m,k));}
else if(op=="CF1575H"){std::cin>>n>>m>>s>>t;for(auto x:minimum_bit_flips_by_exact_literal_count(s,t))std::cout<<x<<' ';}
else return 3;
std::cout<<' ';}}
