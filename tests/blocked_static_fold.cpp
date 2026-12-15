#include <cassert>
#include <functional>
#include <random>
#include <string>
#include <vector>
#include "../daily/data-structure/BlockedStaticFold.hpp"

struct Token {
    std::string s;
    explicit Token(std::string x):s(std::move(x)) {}
};
int main(){
    std::mt19937 rng(875);
    for(int t=0;t<600;++t){
        std::vector<Token> a;
        for(unsigned j=0,n=rng()%333;j<n;++j) a.emplace_back(std::string(1,char('a'+rng()%26)));
        auto width=1+rng()%90;
        unsigned calls=0;
        const eez::daily::BlockedStaticFold idx(a,[&](const Token& x,const Token& y){
            ++calls;return Token(x.s+y.s);
        },width);
        for(int i=0;i<600;++i){
            auto l=rng()%(a.size()+1),r=rng()%(a.size()+1);
            if(l>r) std::swap(l,r);
            std::string want;
            for(auto j=l;j<r;++j) want+=a[j].s;
            calls=0;
            auto got=idx.fold(l,r);
            if(l==r) assert(!got && calls==0);
            else{
                assert(got && got->s==want);
                if(l/width!=(r-1)/width) assert(calls<=3);
            }
        }
        try{(void)idx.fold(0,idx.size()+1);assert(false);}
        catch(const std::out_of_range&){}
    }
    try{(void)eez::daily::BlockedStaticFold(std::vector<int>{},std::plus<int>{},0);assert(false);}
    catch(const std::invalid_argument&){}
}
