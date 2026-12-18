#define PROBLEM "https://judge.yosupo.jp/problem/addition_of_big_integers"
#include "../../daily/math/SignedDecimalInteger.hpp"
#include <iostream>
#include <string>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned t;
    if(!(std::cin>>t))return 0;
    while(t--){
        std::string a,b;
        std::cin>>a>>b;
        const eez::daily::SignedDecimalInteger x(a),y(b);
        std::cout<<(x+y).str()<<'\n';
    }
}
