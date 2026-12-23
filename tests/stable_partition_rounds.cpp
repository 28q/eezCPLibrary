#include "../daily/algorithm/StablePartitionRounds.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <string>
#include <vector>
using T=eez::daily::StablePartitionRounds;
using S=std::size_t;
using V=std::vector<S>;

std::map<V,int> oracle(S n,S k) {
    V start(n); std::iota(start.begin(),start.end(),0);
    // Enumerate every assignment in CURRENT position order, then stably
    // concatenate buckets by literal loops, independently of the run formula.
    std::set<V> steps;
    V colors(n);
    auto rec=[&](auto&& self,S i)->void {
        if (i!=n) { for(S c=0;c<k;++c){colors[i]=c;self(self,i+1);} return; }
        V step;
        for (S c=0;c<k;++c) for (S j=0;j<n;++j) if(colors[j]==c) step.push_back(j);
        if(step.size()==n) steps.insert(step);
    };
    rec(rec,0);
    std::map<V,int> d{{start,0}}; std::queue<V> todo; todo.push(start);
    while(!todo.empty()) {
        V a=todo.front();todo.pop(); int nd=d.at(a)+1;
        for(const auto& step:steps) {
            V b(n);for(S j=0;j<n;++j) b[j]=a[step[j]];
            if(d.emplace(b,nd).second) todo.push(b);
        }
    }
    return d;
}

void replay(const T::Plan& plan,const V& target,S k) {
    V a(target.size());std::iota(a.begin(),a.end(),0);
    assert(a==plan.order_after(0));
    for (S t=0;t<plan.rounds();++t) {
        V label=plan.labels(t);
        std::map<S,V> bucket;
        for (S i=0;i<a.size();++i) {
            assert(label[i]==plan.bucket(a[i],t) && label[i]<k);
            bucket[label[i]].push_back(a[i]);
        }
        a.clear();
        for (auto& [c,v]:bucket) { (void)c; a.insert(a.end(),v.begin(),v.end()); }
        assert(a==plan.order_after(t+1));
    }
    assert(a==target);
}
int main() {
    S cases=0,plans=0;
    for(S n=0;n<=6;++n) {
        std::vector<std::map<V,int>> d;
        for(S k=0;k<=4;++k) d.push_back(oracle(n,k));
        V target(n);std::iota(target.begin(),target.end(),0);
        do {
            T t=T::from_permutation(target).value();
            for (S k=0;k<=4;++k) {
                auto it=d[k].find(target);bool ok=it!=d[k].end();++cases;
                auto c=t.min_rounds(k);auto w=t.plan(k);
                assert(bool(c)==ok && bool(w)==ok);
                if(ok) {assert(*c==S(it->second) && w->rounds()==*c);replay(*w,target,k);++plans;}
            }
            for(S l=0;l<=6;++l) {
                auto k=t.min_buckets(l);
                if(!k) {assert(l==0 && t.rising_runs()>1);continue;}
                assert(*k>=1 && *t.min_rounds(*k)<=l);
                if(*k>1) {auto prev=t.min_rounds(*k-1); assert(!prev || *prev>l);}
            }
        }while(std::next_permutation(target.begin(),target.end()));
    }
    assert(!T::from_permutation({0,0}) && !T::from_permutation({2,0}));
    assert(!T::from_sequences(std::string("aa"),std::string("aa")));
    assert(!T::from_sequences(std::string("ab"),std::string("aa")));
    assert(!T::from_sequences(std::string("ab"),std::string("ac")));
    assert(!T::from_sequences(std::string("ab"),std::string("a")));
    auto s=T::from_sequences(std::string("Abc"),std::string("cbA"),[](char a,char b){return (a|32)<(b|32);});
    assert(s && s->min_rounds()==2 && s->min_buckets(1)==3);
    auto exception=[](auto f) { try {f();}catch(const std::out_of_range&){return true;}return false;};
    auto z=T::from_permutation({})->plan(0).value();
    assert(exception([&]{(void)z.labels(0);}) && exception([&]{(void)z.bucket(0,0);}));
    assert(exception([&]{(void)z.order_after(1);}));
    constexpr S n=200000;
    V rev(n); std::iota(rev.rbegin(),rev.rend(),0);
    T t=T::from_permutation(rev).value();
    assert(t.rising_runs()==n && t.min_rounds(2)==18 && t.min_buckets(1)==n);
    auto b=t.plan(2).value();replay(b,rev,2);
    auto big=t.plan(std::numeric_limits<S>::max()).value();
    assert(big.rounds()==1);replay(big,rev,std::numeric_limits<S>::max());
    std::cout<<cases<<" BFS distance comparisons; "<<plans<<" complete plans replayed; N=200000, SIZE_MAX passed\n";
}
