#define PROBLEM "https://judge.yosupo.jp/problem/prefix_substring_lcs"
#include "../../fast/string/PrefixLCS.hpp"
#include <iostream>
#include <string>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int q;std::string s,t;if(!(std::cin>>q>>s>>t))return 0;
 eez::fast::PrefixLCS f(int(t.size()));
 for(char x:s)f.append([&](int j){return x==t[j];});
 for(int i=0,a,b,c;i<q;++i){std::cin>>a>>b>>c;std::cout<<f.query(a,b,c)<<'\n';}
}
