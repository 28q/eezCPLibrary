#include "../daily/string/WordSamplingAndLocalMoves.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,t;std::size_t n,m;
    if(op=="abc394_c"){std::cin>>s;std::cout<<normalize_chase_pair(s);}
    else if(op=="abc380_d"){
        std::cin>>s>>n;for(std::size_t i=0;i<n;++i){std::uint64_t k;std::cin>>k;if(i)std::cout<<' ';std::cout<<repeated_case_complement_letter(s,k-1);}}
    else if(op=="abc214_f"){std::cin>>s;std::cout<<distinct_nonadjacent_source_subsequences(s);}
    else if(op=="abc403_e"){std::cin>>n;PrefixBlockedWordInventory v;while(n--){int type;std::cin>>type>>s;std::cout<<(type==1?v.block_prefix(s):v.add_word(s))<<'\n';}return 0;}
    else if(op=="abc409_d"){std::cin>>n;while(n--){std::cin>>m>>s;std::cout<<least_after_one_left_interval_rotation(s).word<<'\n';}return 0;}
    else if(op=="abc452_d"){std::cin>>s>>t;std::cout<<count_substrings_avoiding_subsequence(s,t);}
    else if(op=="abc468_d"){std::cin>>s;std::cout<<count_substrings_repairable_by_one_mirror_change(s);}
    else if(op=="abc379_e"){std::cin>>n>>s;std::cout<<exact_sum_of_decimal_substrings(s);}
    else if(op=="agc028_a"){std::cin>>n>>m>>s>>t;auto a=shortest_common_regular_sampling_length(s,t);std::cout<<(a?std::to_string(*a):"-1");}
    else if(op=="arc166_a"){std::cin>>n;while(n--){std::cin>>m>>s>>t;std::cout<<(convert_c_then_slide_a_right(s,t)?"Yes":"No")<<'\n';}return 0;}
    else return 3;
    std::cout<<'\n';
}
