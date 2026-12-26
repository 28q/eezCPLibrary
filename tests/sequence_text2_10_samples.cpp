#include "../daily/string/WordTrainAndFrontier.hpp"
#include <iostream>
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s;std::cin>>s;
    if(op=="abc224_f")std::cout<<eez::daily::sum_all_plus_insertions_mod(s);
    else if(op=="abc045_c")std::cout<<eez::daily::sum_all_plus_insertions_exact(s);
    else return 3;
    std::cout<<'\n';
}
