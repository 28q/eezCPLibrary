#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"
#include "../../fast/string/OnlineSubstrings.hpp"
#include <iostream>
#include <string>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::string s;std::cin>>s;eez::fast::OnlineSubstrings x;for(unsigned char c:s)x.append(c);std::cout<<x.distinct()<<'\n';}
