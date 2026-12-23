#include "../daily/algorithm/PancakePrefixRearrangement.hpp"
#include "../daily/data-structure/DynamicSequenceFold.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace eez::daily;
static std::size_t pairs_checked=0, forced=0;
static void pairs(int maxn,int base) {
    for(int n=0,num=1;n<=maxn;++n,num*=base) {
        std::vector<std::string> words(num,std::string(n,'a')),sorted;
        for(int i=0;i<num;++i) {
            int t=i;
            for(auto& c:words[i]) {c=static_cast<char>('a'+t%base);t/=base;}
        }
        sorted=words;
        for(auto& s:sorted) std::sort(s.begin(),s.end());
        for(int i=0;i<num;++i) for(int j=0;j<num;++j) {
            auto plan=pancake_prefix_rearrangement(words[i],words[j]);
            assert(bool(plan)==(sorted[i]==sorted[j])); ++pairs_checked;
            if(!plan) continue;
            std::string cur=words[i];
            for(int k:*plan) {
                assert(k>=2 && k<=n);
                std::reverse(cur.begin(),cur.begin()+k);
            }
            assert(cur==words[j]);
            assert(plan->size()<=static_cast<std::size_t>(std::max(0,2*n-3)));
        }
    }
}
static void permutations() {
    for(int n=0;n<=8;++n) {
        std::vector<int> p(n),id(n);std::iota(id.begin(),id.end(),0);p=id;
        do {
            auto a=pancake_prefix_detail::direct(p),b=pancake_prefix_detail::path(p);
            assert(a==b);
            auto cur=id;
            for(int k:b) std::reverse(cur.begin(),cur.begin()+k);
            assert(cur==p);++forced;
        } while(std::next_permutation(p.begin(),p.end()));
    }
}
static void large(){
    const int n=200000;
    std::vector<unsigned> p(n),q;
    for(int i=0;i<n;++i) p[i]=static_cast<unsigned>(i)%12347;
    q=p;std::mt19937 rng(0x4de11);std::shuffle(q.begin(),q.end(),rng);
    auto plan=pancake_prefix_rearrangement(p,q);assert(plan && plan->size()<=2u*n-3);
    // Independent implicit-treap replay, no linear-time reverse per operation.
    auto combine=[](unsigned x,unsigned y){return x^y;};
    auto map=[](int,unsigned x,int){return x;};
    auto compose=[](int,int){return 0;};
    DynamicSequenceFold<unsigned,int,decltype(combine),decltype(map),decltype(compose)> treap(p,0u,combine,map,compose);
    for(int k:*plan){ assert(k>=2 && k<=n); treap.reverse(0,k); }
    for(int i=0;i<n;++i) assert(treap.fold(i,i+1)==q[i]);
    std::reverse(p.begin(),p.end());
    const auto before=p; std::reverse(p.begin(),p.end());
    auto one=pancake_prefix_rearrangement(p,before);
    assert(one && one->size()==1 && (*one)[0]==n);
}
int main() {
    pairs(7,2);pairs(5,3);permutations();large();
    assert((pancake_prefix_rearrangement(std::string("abcda"),std::string("adcba")) ==
            std::optional<std::vector<int>>{{5}}));
    assert(!pancake_prefix_rearrangement(std::string("a"),std::string("ab")));
    auto bykey=[](const auto& a,const auto& b){return a.first<b.first;};
    std::vector<std::pair<int,char>> p{{1,'a'},{2,'b'}},q{{2,'x'},{1,'y'}};
    const auto plan=pancake_prefix_rearrangement(p,q,bykey);
    assert((plan && *plan==std::vector<int>{2})); // payloads explicitly not compared.
    std::cout<<pairs_checked<<" pairs, "<<forced<<" permutations, 200k-element replay\n";
}
