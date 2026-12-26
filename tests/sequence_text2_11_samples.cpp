#include "../daily/string/AtCoderWordTransformations.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s;std::size_t n,k;
    const auto yn=[](bool x){return x?"Yes":"No";};
    if(op=="abc167_f"){
        std::cin>>n;std::vector<std::string> v(n);for(auto& w:v)std::cin>>w;
        std::cout<<yn(order_into_balanced_parentheses(v).has_value());
    }else if(op=="agc022_a"){std::cin>>s;std::cout<<next_nonrepeating_word(s).value_or("-1");}
    else if(op=="agc026_c"){std::cin>>n>>s;std::cout<<count_reverse_two_color_readings(s);}
    else if(op=="agc029_c"){
        std::cin>>n;std::vector<std::size_t> v(n);for(auto& z:v)std::cin>>z;
        std::cout<<min_alphabet_for_increasing_lengths(v);
    }else if(op=="agc037_a"){std::cin>>s;std::cout<<maximum_adjacent_distinct_factor_ends(s).size();}
    else if(op=="agc054_a"){std::cin>>n>>s;auto p=erase_unequal_endpoint_intervals(s);std::cout<<(p?std::to_string(p->size()):"-1");}
    else if(op=="arc113_c"){std::cin>>s;std::cout<<maximum_following_pair_overwrites(s);}
    else if(op=="arc145_a"){std::cin>>n>>s;std::cout<<yn(overwrite_ab_to_palindrome(s).has_value());}
    else if(op=="arc155_a"){std::size_t t;std::cin>>t;while(t--){std::cin>>n>>k>>s;std::cout<<yn(palindrome_in_both_concatenation_orders(s,k))<<'\n';}return 0;}
    else if(op=="arc140_a"){std::cin>>n>>k>>s;std::cout<<minimize_rotations_after_substitution(s,k).rotations;}
    else return 3;
    std::cout<<'\n';
}
