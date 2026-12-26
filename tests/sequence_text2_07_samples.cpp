#include "../daily/string/ContestWordGameAndGrowth.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,t;std::size_t n,k;std::uint64_t times,budget;
    if(op=="abc076_c"){std::cin>>s>>t;std::cout<<restore_embedded_literal(s,t).value_or("UNRESTORABLE");}
    else if(op=="abc359_d"){std::cin>>n>>k>>s;std::cout<<count_fixed_antipalindrome_fills(s,k);}
    else if(op=="abc195_e"){std::cin>>n>>s>>t;std::cout<<(seven_digit_turn_game(s,t)?"Takahashi":"Aoki");}
    else if(op=="abc319_d"){std::cin>>n>>k;std::vector<std::uint64_t>a(n);for(auto&v:a)std::cin>>v;std::cout<<minimum_space_wrap_width(a,k).width;}
    else if(op=="abc346_f"){std::cin>>times>>s>>t;std::cout<<max_symbol_stretch_in_tape(s,times,t);}
    else if(op=="abc300_f"){std::cin>>n>>times>>budget>>s;auto p=longest_periodic_repair_window(s,times,budget,'x');std::cout<<p.end-p.begin;}
    else if(op=="abc370_c"){std::cin>>s>>t;auto changes=lexical_shortest_replacement_order(s,t);std::cout<<changes.size()<<'\n';for(auto i:changes){s[i]=t[i];std::cout<<s<<'\n';}}
    else return 3;
    std::cout<<'\n';
}
