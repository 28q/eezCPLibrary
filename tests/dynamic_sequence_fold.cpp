#include "../daily/data-structure/DynamicSequenceFold.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <random>
#include <string>

using eez::daily::DynamicSequenceFold;
using Action=std::array<char,3>;
using Value=std::string;
static Value join(const Value& a,const Value& b){return a+b;}
static Value map(const Action& a,Value v,int) {
    for(char& c:v) c=a[c-'a'];
    return v;
}
static Action compose(const Action& newer,Action older) {
    for(char& c:older)c=newer[c-'a'];
    return older;
}
using Tree=DynamicSequenceFold<Value,Action,decltype(&join),decltype(&map),decltype(&compose)>;
int main() {
    std::mt19937 rng(9928103);
    for(int t=0;t<1100;++t) {
        std::string s(rng()%45,'a');
        std::vector<Value> initial;
        for(char& c:s) {c=char('a'+rng()%3);initial.emplace_back(1,c);}
        Tree tree(initial,Value{},join,map,compose,std::uint64_t(t));
        auto step=[&](Tree& x,std::string& a,int q) {
            int n=int(a.size()),l=rng()%(n+1),r=rng()%(n+1);
            if(l>r) std::swap(l,r);
            switch(rng()%7) {
                case 0: {
                    char c=char('a'+rng()%3);
                    x.insert(l,Value(1,c)); a.insert(a.begin()+l,c);
                    break;
                }
                case 1:
                    if(n) { int i=rng()%n; assert(x.erase(i)==Value(1,a[i])); a.erase(i,1); }
                    break;
                case 2:
                    x.reverse(l,r); std::reverse(a.begin()+l,a.begin()+r);
                    break;
                case 3: {
                    Action act;
                    for(char& c:act)c=char('a'+rng()%3);
                    x.apply(l,r,act); a.replace(l,r-l,map(act,a.substr(l,r-l),r-l));
                    break;
                }
                case 4: {
                    int k=rng()%(n-(r-l)+1);
                    x.move(l,r,k);
                    auto s=a.substr(l,r-l); a.erase(l,r-l); a.insert(k,s);
                    break;
                }
                default: {
                    bool rev=q%2;
                    auto expected=a.substr(l,r-l);
                    if(rev)std::reverse(expected.begin(),expected.end());
                    assert(x.fold(l,r,rev)==expected);
                }
            }
            assert(x.size()==int(a.size()));
            assert(x.fold(0,x.size())==a);
            assert(x.fold(0,x.size(),true)==Value(a.rbegin(),a.rend()));
        };
        for(int q=0;q<250;++q) {
            step(tree,s,q);
            if(q==125) {
                auto copy=tree; auto oracle=s;
                for(int j=0;j<25;++j) step(copy,oracle,j);
                assert(tree.fold(0,tree.size())==s);
            }
        }
    }
    auto sum=[](int x,int y){return x+y;};
    auto addition=[](int d,int x,int len){return x+d*len;};
    using IntSeq=DynamicSequenceFold<int,int,decltype(sum),decltype(addition),decltype(sum)>;
    const int n=500000;
    const std::vector<int> ones(n,1);
    IntSeq big(ones,0,sum,addition,sum,45);
    for(int i=0;i<10000;++i) {
        assert(big.erase(0)==1);
        big.insert(big.size(),1);
        big.move(n/2,n,n/8);
        big.reverse(n/5,n-1);
    }
    assert(big.size()==n && big.fold(0,n)==n && big.storage_nodes()==std::size_t(n));
    Tree empty({},Value{},join,map,compose,1);
    assert(empty.fold(0,0).empty());
    bool threw=false;
    try {empty.erase(0);} catch(const std::out_of_range&) {threw=true;}
    assert(threw);
    threw=false;
    try {big.move(1,2,n);} catch(const std::out_of_range&) {threw=true;}
    assert(threw && big.fold(0,n)==n);
}
