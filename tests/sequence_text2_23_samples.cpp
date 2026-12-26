#include "../daily/string/WordSplicesAndWindowCovers.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t,lo,hi;std::size_t n,k,q;
    if(op=="CF1131E"){std::cin>>n;std::vector<std::string> w(n);for(auto& x:w)std::cin>>x;auto a=run_profile_after_gap_insertions(w);std::cout<<*std::max_element(a.begin(),a.end());}
    else if(op=="CF1303E"){std::cin>>q;while(q--){std::cin>>s>>t;std::cout<<(split_for_two_extracted_subsequences(s,t)?"YES":"NO")<<'\n';}}
    else if(op=="CF1290B"){std::cin>>s>>q;IrreducibleAnagramIndex idx(s);while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<(idx.swaps(l-1,r)?"Yes":"No")<<'\n';}}
    else if(op=="CF2121E"){std::cin>>q;while(q--){std::cin>>lo>>hi;std::cout<<minimize_endpoint_digit_agreement(lo,hi).cost<<'\n';}}
    else if(op=="CF2242D"){std::cin>>q;while(q--){std::cin>>s>>t;auto a=longest_equal_decimal_merge_result(s,t);std::cout<<(a?std::to_string(*a):"-1")<<'\n';}}
    else if(op=="CF1348C"){std::cin>>q;while(q--){std::cin>>n>>k>>s;std::cout<<minimize_largest_distributed_word(s,k)->maximum<<'\n';}}
    else if(op=="CF1051E"){std::cin>>s>>lo>>hi;std::cout<<decimal_bounded_piece_partitions(s,lo,hi);}
    else if(op=="CF724D"){std::cin>>k>>s;std::cout<<least_sorted_window_hitting_bag(s,k).sorted_word;}
    else if(op=="CF900E"){std::cin>>n>>s>>k;std::cout<<maximum_alternating_word_packing(s,k).writes;}
    else return 3;}
