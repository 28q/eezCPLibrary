#define PROBLEM "https://judge.yosupo.jp/problem/palindromes_in_deque"
#include "../../fast/string/PalindromeDeque.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int q;if(!(std::cin>>q))return 0;eez::fast::PalindromeDeque<> s;
 for(int t;q--;){std::cin>>t;if(t<2){char c;std::cin>>c;if(t==0)s.push_front(c-'a');else s.push_back(c-'a');}else if(t==2)s.pop_front();else s.pop_back();
  std::cout<<s.distinct()<<' '<<s.prefix()<<' '<<s.suffix()<<'\n';}
}
