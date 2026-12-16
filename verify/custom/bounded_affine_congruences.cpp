#include <algorithm>
#include <iostream>
#include <string>
#include "../../daily/math/BoundedAffineCongruences.hpp"
using C=eez::daily::BoundedAffineCongruences;
std::string decimal(C::Count x){
    std::string s;
    do{s+=char('0'+x%10);x/=10;}while(x);
    std::reverse(s.begin(),s.end());return s;
}
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    C::Signed lo,hi;
    int q;
    while(std::cin>>lo>>hi>>q){
        if(q<0)return 1;
        C set(lo,hi);
        while(q--){
            char op;
            if(!(std::cin>>op))return 1;
            if(op=='s'){
                C::Signed a,b;C::Word m;
                if(!(std::cin>>a>>b>>m))return 1;
                set.intersect(a,b,m);
            }else if(op=='u'){
                C::Word a,b,m;
                if(!(std::cin>>a>>b>>m))return 1;
                set.intersect_residues(a,b,m);
            }else if(op=='c'){
                if(!(std::cin>>lo>>hi))return 1;
                set.clip(lo,hi);
            }else if(op=='r'){
                C::Token t;
                if(!(std::cin>>t))return 1;
                set.rollback(t);
            }else return 1;
            C::Signed x;C::Word k;
            if(!(std::cin>>x>>k))return 1;
            auto p=set.progression();
            std::cout<<(p?p->first:0)<<' '<<(p?p->period:0)<<' '<<decimal(set.count())<<' ';
            if(auto y=set.kth(k))std::cout<<*y;else std::cout<<"NONE";
            std::cout<<' '<<set.contains(x)<<'\n';
        }
    }
}
