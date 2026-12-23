#include "daily/string/PalindromeAdjacentSwaps.hpp"
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include <cassert>
#include <array>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>
#include <queue>
using namespace eez::daily;
using S=std::size_t;
int main(){
    std::uint64_t pairs=0,ok=0,swaps=0;std::array<long long,4> values{std::numeric_limits<long long>::min(),12345678901234567LL,0,std::numeric_limits<long long>::max()};
    for(auto [c,nmax]:std::array<std::pair<int,int>,3>{std::pair{2,11},std::pair{3,8},std::pair{4,7}}){
        for(int n=0,count=1;n<=nmax;n++,count*=c){
            std::vector<std::vector<int>> words(S(count),std::vector<int>(S(n),0));
            std::queue<int>b;std::vector<int>d(S(count),-1);
            for(int i=0;i<count;i++){
                auto& w=words[S(i)];int v=i;for(auto& x:w){x=v%c;v/=c;}
                if(std::equal(w.begin(),w.end(),w.rbegin())){b.push(i);d[S(i)]=0;}
            }
            // All palindrome goals seed one undirected BFS, so unreachable multiplicities need no bespoke logic.
            while(!b.empty()){
                auto i=b.front();b.pop();auto& w=words[S(i)];int pow=1;
                for(int k=1;k<n;k++,pow*=c){
                    int z=i+(w[S(k-1)]-w[S(k)])*(c-1)*pow;
                    if(d[S(z)]<0){d[S(z)]=d[S(i)]+1;b.push(z);}
                }
            }
            for(int s=0;s<count;s++){
                ++pairs;std::vector<long long> a;for(int x:words[S(s)])a.push_back(values[S(x)]);
                auto p=palindrome_adjacent_swaps(std::span(a));assert(bool(p)==(d[S(s)]>=0));if(!p)continue;
                ++ok;assert(p->swaps==std::uint64_t(d[S(s)]));
                std::vector<S> ids(a.size());std::iota(ids.begin(),ids.end(),S{0});
                auto h=FixedStrideSwapPlan::build(ids,p->source_indices,1);
                assert(h && h->count()==p->swaps && h->runs().size()<=a.size());
                h->for_each_swap([&](S i,S j){assert(j==i+1&&j<a.size());std::swap(a[i],a[j]);std::swap(ids[i],ids[j]);++swaps;});
                assert(std::equal(a.begin(),a.end(),a.rbegin())&&ids==p->source_indices);
            }
        }
    }
    // The existing palindrome helper accepts ordered integer labels. General comparable values
    // need only equality-preserving coordinate compression; physical-ID replay still uses raw values.
    const std::vector<std::string> tokens{"warm","cool","warm","mild","mild"};
    std::vector<std::string> keys=tokens;std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    std::vector<S> compressed;for(const auto& t:tokens)compressed.push_back(S(std::lower_bound(keys.begin(),keys.end(),t)-keys.begin()));
    auto cp=palindrome_adjacent_swaps(std::span(compressed));assert(cp);
    auto re=tokens;std::vector<S> ii(tokens.size());std::iota(ii.begin(),ii.end(),S{0});
    auto cm=FixedStrideSwapPlan::build(ii,cp->source_indices,1);assert(cm && cm->count()==cp->swaps);cm->for_each_swap([&](S i,S j){std::swap(re[i],re[j]);});assert(std::equal(re.begin(),re.end(),re.rbegin()));
    for(const std::string s:{"aabb","letelt"})assert(palindrome_adjacent_swaps(s)->swaps==2);
    const std::string big=std::string(200000,'a')+std::string(200000,'b');auto z=palindrome_adjacent_swaps(big);
    assert(z && z->swaps==20000000000ULL);std::vector<S> ids(big.size());std::iota(ids.begin(),ids.end(),S{0});
    auto compact=FixedStrideSwapPlan::build(ids,z->source_indices,1);assert(compact && compact->count()==z->swaps);
    std::cout<<pairs<<" words vs multi-goal BFS, "<<ok<<" compact plans replayed using "<<swaps<<" physical adjacent swaps, large "<<compact->runs().size()<<" runs for "<<compact->count()<<" swaps; labels & official samples passed\n";
}
