#include "../daily/algorithm/AdjacentTripleRotation.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>
using namespace eez::daily;
using Row=std::vector<int>;

std::map<Row,int> bfs(const Row& p) {
    std::map<Row,int> d{{p,0}};
    std::queue<Row> pending;
    pending.push(p);
    while(!pending.empty()){
        Row a=pending.front(); pending.pop();
        const int next = d[a] + 1;
        for(std::size_t i=0;i+2<a.size();++i){
            Row b=a;
            std::rotate(b.begin()+i,b.begin()+i+2,b.begin()+i+3);  // RIGHT ONLY
            if(d.emplace(b,next).second) pending.push(b);
        }
    }
    return d;
}
void check(const Row& p,const Row& q,int d){
    const auto r=adjacent_triple_rotation_plan(p,q);
    assert(bool(r)==(d>=0) && adjacent_triple_rotation_reachable(p,q)==bool(r));
    if(!r)return;
    assert(r->operation_count>=std::uint64_t(d) && r->phases.size()<=p.size());
    Row a=p;
    std::uint64_t moves=0;
    r->for_each_move([&](int i){
        assert(0<=i && i+2 < (int)a.size());
        std::rotate(a.begin()+i,a.begin()+i+2,a.begin()+i+3);
        ++moves;
    });
    assert(moves==r->operation_count && a==q);
}
int main(){
    std::size_t cases=0;
    for(int n=0;n<=5;++n){
        std::vector<Row> words(1);
        for(int i=0;i<n;++i){
            std::vector<Row> next;
            for(const auto& a:words)for(int x=0;x<3;++x){
                auto b=a;b.push_back(x);next.push_back(std::move(b));
            }
            words=std::move(next);
        }
        for(const auto& p:words){
            auto dist=bfs(p);
            for(const auto& q:words){
                auto it=dist.find(q);check(p,q,it==dist.end()?-1:it->second);
                ++cases;
            }
        }
    }
    Row id(7); std::iota(id.begin(),id.end(),0);
    auto d=bfs(id);
    Row q=id;
    do{
        auto it=d.find(q);
        check(id,q,it==d.end()?-1:it->second);
        ++cases;
    }while(std::next_permutation(q.begin(),q.end()));
    auto l=adjacent_triple_rotation_plan(std::string("abc"),std::string("bca"));
    auto r=adjacent_triple_rotation_plan(std::string("abc"),std::string("cab"));
    assert(l && r && l->operation_count==2 && r->operation_count==1);
    assert(!adjacent_triple_rotation_plan(Row{},Row{1}));
    assert(!adjacent_triple_rotation_plan(std::string("ab"),std::string("ba")));
    check({0,1,0},{0,0,1},1);
    bool found_gap=false;
    for(const auto& [wanted,shortest]:d) {
        auto plan=adjacent_triple_rotation_plan(id,wanted);
        if(plan && plan->operation_count>std::uint64_t(shortest)){
            std::cout<<"nonminimum example ";for(auto x:wanted)std::cout<<x;
            std::cout<<": witness "<<plan->operation_count<<" vs optimum "<<shortest<<"\n";
            found_gap=true;break;
        }
    }
    assert(found_gap);
    constexpr int n=200000,k=n/2;
    Row p(n);std::iota(p.begin(),p.end(),0);
    q=p;std::rotate(q.begin(),q.begin()+k,q.end());
    auto big=adjacent_triple_rotation_plan(p,q);
    assert(big && big->operation_count==5000000000ULL && big->phases.size()==k);
    for(int i=0;i<k;++i)assert(big->phases[i].from==i+k&&big->phases[i].to==i);
    // Many equal values, odd stable assignment, but parity can be repaired.
    std::fill(p.begin(),p.end(),0); p.back()=1;q=p;std::swap(q[n-1],q[n-2]);
    auto dup=adjacent_triple_rotation_plan(p,q);
    assert(dup && dup->operation_count<=10);
    dup->for_each_move([&](int i){std::rotate(p.begin()+i,p.begin()+i+2,p.begin()+i+3);});
    assert(p==q);
    std::cout<<cases<<" directed BFS pairs checked; large 5 billion move plan not expanded\n";
}
