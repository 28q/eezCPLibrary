#include "../daily/string/OneWayCopyAndRunGrammar.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s;std::size_t n,q,m;std::uint64_t base;
    if(op=="CF1320D"){std::cin>>n>>s>>q;DoubleOneSlideIndex idx(s);while(q--){std::size_t l,r;std::cin>>l>>r>>m;std::cout<<(idx.equivalent(l-1,r-1,m)?"Yes":"No")<<'\n';}}
    else if(op=="CF1003F"){std::cin>>n;std::vector<std::string> words(n);for(auto& w:words)std::cin>>w;std::cout<<minimum_length_with_one_acronym(words).length;}
    else if(op=="CF758D"){std::cin>>base>>s;std::cout<<minimum_value_of_joined_radix_digits(s,base)->minimum;}
    else if(op=="CF1146B"){std::cin>>s;auto v=split_at_self_filtered_echo(s);std::cout<<(v?s.substr(0,*v):":(");}
    else if(op=="CF746B"){std::cin>>n>>s;std::cout<<undo_successive_left_median_erasure(s);}
    else if(op=="CF2192A"){std::cin>>q;while(q--){std::cin>>n>>s;std::cout<<rotations_with_most_equal_runs(s).blocks<<'\n';}}
    else if(op=="CF2276B"){std::cin>>q;while(q--){std::cin>>s;std::cout<<binary_run_signatures_after_optional_internal_flip(s).size()<<'\n';}}
    else return 3;}
