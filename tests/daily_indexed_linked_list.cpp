#include "../daily/data-structure/IndexedLinkedList.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using L=eez::daily::IndexedLinkedList;
using Id=L::Id;
std::mt19937_64 rng(28173);
int pick(int n) { return static_cast<int>(rng()%n); }

void verify(const L& l,const std::vector<Id>& a) {
    assert(l.materialize()==a && l.size()==a.size() && l.empty()==a.empty());
    assert(l.first()==(a.empty()?std::nullopt:std::optional<Id>(a.front())));
    assert(l.last()==(a.empty()?std::nullopt:std::optional<Id>(a.back())));
    for(Id i=0;i<l.capacity();++i) {
        const auto it=std::find(a.begin(),a.end(),i);
        const bool in=it!=a.end();
        assert(l.contains(i)==in);
        const auto prev=in && it!=a.begin()?std::optional<Id>(*(it-1)):std::nullopt;
        const auto next=in && it+1!=a.end()?std::optional<Id>(*(it+1)):std::nullopt;
        assert(l.previous(i)==prev && l.next(i)==next);
    }
}
void edit(L& l,std::vector<Id>& a,Id i,Id p,int op) {
    auto x=std::find(a.begin(),a.end(),i),pos=std::find(a.begin(),a.end(),p);
    const bool in=x!=a.end(),found=pos!=a.end();
    if (op==0 || op==1) {
        assert((op==0?l.push_front(i):l.push_back(i))==!in);
        if(!in) a.insert(op==0?a.begin():a.end(),i);
    } else if(op==2 || op==3) {
        assert((op==2?l.insert_before(p,i):l.insert_after(p,i))==(!in && found));
        if(!in && found) a.insert(pos+(op==3),i);
    } else if(op==4 || op==5) {
        auto old=a;
        if(in && found && i!=p) {
            a.erase(x);
            pos=std::find(a.begin(),a.end(),p);
            a.insert(pos+(op==5),i);
        }
        assert((op==4?l.move_before(p,i):l.move_after(p,i))==(old!=a));
    } else if(op==6) {
        assert(l.erase(i)==in);
        if(in) a.erase(x);
    } else if(op==7) {
        l.reverse();
        std::reverse(a.begin(),a.end());
    } else {
        assert(l.rotate_to(i)==(in && x!=a.begin()));
        if(in) std::rotate(a.begin(),x,a.end());
    }
}
void exhaustive(){
    constexpr int n=5;
    for(int mask=0;mask<(1<<n);++mask) {
        std::vector<Id> order;
        for(int i=0;i<n;++i) if((mask>>i)&1) order.push_back(i);
        do {
            for(int reversed=0;reversed<2;++reversed) {
                auto initial=order;
                if(reversed) std::reverse(initial.begin(),initial.end());
                const L fixed(n,initial);
                for(Id i=0;i<n;++i) for(Id p=0;p<n;++p) for(int op=0;op<9;++op) {
                    auto l=fixed;
                    if(reversed) l.reverse();
                    auto a=order;
                    edit(l,a,i,p,op);
                    verify(l,a);
                }
            }
        } while(std::next_permutation(order.begin(),order.end()));
    }
}
void mixed(){
    for(int t=0;t<430;++t) {
        int n=1+pick(160);
        std::vector<Id> a(n);
        std::iota(a.begin(),a.end(),Id{});
        std::shuffle(a.begin(),a.end(),rng);
        a.resize(pick(n+1));
        L l(n,a);
        for(int q=0;q<930;++q) {
            const Id i=pick(n),p=pick(n);
            edit(l,a,i,p,pick(9));
            if(q%7==0) verify(l,a);
        }
        verify(l,a);
    }
}
void stress(){
    constexpr Id n=400000;
    std::vector<Id> a(n);
    std::iota(a.begin(),a.end(),Id{});
    L l(n,a);
    for(Id k=0;k<300000;++k) {
        const Id i=(std::uint64_t{k}*7037)%n;
        l.rotate_to(i);
        assert(l.first()==i);
        l.reverse();
        assert(l.last()==i);
        l.reverse();
    }
    const auto i=*l.first();
    std::rotate(a.begin(),a.begin()+i,a.end());
    assert(l.materialize()==a);
    L empty(0);
    empty.reverse();
    assert(empty.empty() && !empty.first() && !empty.last());
    bool bad=false;
    try { (void)l.erase(n); } catch(const std::out_of_range&) { bad=true; }
    assert(bad);
    bad=false;
    try { const std::vector<Id> invalid{0,1,0}; L rejected(4,invalid); } catch(const std::invalid_argument&) { bad=true; }
    assert(bad);
}
int main(){ exhaustive(); mixed(); stress(); }
