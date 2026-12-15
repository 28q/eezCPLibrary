#define PROBLEM "https://judge.yosupo.jp/problem/longest_common_substring"
#include "../../fast/string/OnlineSubstrings.hpp"
#include <iostream>
#include <string>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::string s,t;std::cin>>s>>t;eez::fast::OnlineSubstrings x;for(unsigned char c:s)x.append(c);auto a=x.longest_common(t);std::cout<<a.text<<' '<<a.text+a.length<<' '<<a.other<<' '<<a.other+a.length<<'\n';}
