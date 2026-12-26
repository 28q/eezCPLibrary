#include "../daily/string/WordRepairsAndWeights.hpp"
#include <iostream>
int main(int argc,char**argv){
    if(argc!=2||std::string(argv[1])!="arc151_a")return 2;
    std::size_t n;std::string a,b;std::cin>>n>>a>>b;std::cout<<eez::daily::least_equidistant_binary_word(a,b).value_or("-1")<<'\n';
}
