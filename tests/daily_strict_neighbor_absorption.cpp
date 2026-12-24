#include "../daily/algorithm/StrictNeighborAbsorption.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

namespace {
namespace d = eez::daily;
using V = std::vector<int>;
std::size_t tested=0,witnesses=0,steps=0;

std::map<V,int> oracle(const V& p) {
    std::map<V,int> dist;
    std::queue<V> todo;
    todo.push(p);dist.emplace(p,0);
    while (!todo.empty()) {
        V v=todo.front();todo.pop();
        const auto k=dist.at(v);
        for(std::size_t i=0;i<v.size();++i) {
            for(int side: {-1,1}) {
                const int victim=static_cast<int>(i)+side;
                if(victim<0||static_cast<std::size_t>(victim)>=v.size())continue;
                if(v[i]<=v[static_cast<std::size_t>(victim)])continue;
                V next=v;
                next[i]+=next[static_cast<std::size_t>(victim)];
                next.erase(next.begin()+victim);
                if(dist.emplace(next,k+1).second)todo.push(std::move(next));
            }
        }
    }
    return dist;
}
std::vector<V> compositions(int total) {
    std::vector<V> r;
    for (unsigned mask=0; mask<(1U<<(total-1)); ++mask) {
        V row(1,1);
        for(int i=1;i<total;++i) {
            if(mask & (1U<<(i-1)))row.push_back(1);
            else ++row.back();
        }
        r.push_back(std::move(row));
    }
    return r;
}
void check(const V& p,const V& q,int expected) {
    ++tested;
    auto h=d::strict_neighbor_absorption_plan(p,q);
    auto c=d::strict_neighbor_absorption_count(p,q);
    assert(bool(h)==(expected>=0));
    assert(bool(c)==bool(h));
    if (!h)return;
    assert(*c==h->count&&h->count==static_cast<std::size_t>(expected));
    V vals=p;std::vector<std::size_t> ids(p.size());
    std::iota(ids.begin(),ids.end(),std::size_t{0});
    std::size_t used=0;
    h->for_each_step([&](const auto& s) {
        assert(s.eater_index<vals.size()&&s.eater_id==ids[s.eater_index]);
        assert(s.direction=='L'||s.direction=='R');
        assert(s.direction!='L'||s.eater_index>0);
        const auto j=s.direction=='L'?s.eater_index-1:s.eater_index+1;
        assert(j<vals.size() && ids[j]==s.eaten_id && vals[s.eater_index]>vals[j]);
        vals[s.eater_index]+=vals[j];
        vals.erase(vals.begin()+static_cast<std::ptrdiff_t>(j));
        ids.erase(ids.begin()+static_cast<std::ptrdiff_t>(j));
        ++used;
    });
    assert(vals==q&&used==*c);
    for(auto b:h->blocks)assert(ids[b.target]==b.pivot);
    ++witnesses;steps+=used;
}
void check_large() {
    // Independent evolving index via prefix counts of all surviving original IDs.
    using U=std::uint64_t;
    const std::size_t n=200000;
    std::vector<U> p(n,1);
    for(std::size_t i=5;i<n;i+=9)p[i]=2;
    for(bool many : {false,true}) {
        std::vector<U> q;
        for(std::size_t l=0;l<n;) {
            auto r=many?std::min(n,l+9):n;
            const auto w=std::accumulate(p.begin()+static_cast<std::ptrdiff_t>(l),p.begin()+static_cast<std::ptrdiff_t>(r),U{});
            if(many&&r-l<9) {
                q.insert(q.end(),p.begin()+static_cast<std::ptrdiff_t>(l),p.end());
            } else q.push_back(w);
            l=r;
        }
        auto h=d::strict_neighbor_absorption_plan(p,q).value();
        assert(h.count==n-q.size());
        std::vector<std::size_t> bit(n+1),left(n),right(n);
        std::vector<U> w=p;
        for(std::size_t i=0;i<n;++i) {
            bit[i+1]=(i+1)&(~i);
            left[i]=i?i-1:n;
            right[i]=i+1;
        }
        h.for_each_step([&](const auto& s) {
            const auto e=s.eater_id, v=s.eaten_id;
            std::size_t rank=0;
            for(auto j=e;j;j&=j-1)rank+=bit[j];
            assert(rank==s.eater_index);
            assert((s.direction=='L'?left[e]:right[e])==v);
            assert(w[v]>0&&w[v]<w[e]);
            w[e]+=w[v];w[v]=0;
            if(left[v]!=n)right[left[v]]=right[v];
            if(right[v]!=n)left[right[v]]=left[v];
            for(auto j=v+1;j<=n;j+=j&(~j+1))--bit[j];
        });
        w.erase(std::remove(w.begin(),w.end(),U{}),w.end());
        assert(q==w);
    }
}
} // namespace

int main() {
    check({}, {}, 0);check({}, {1}, -1);check({1}, {}, -1);
    // All three official CF733C input fixtures (several output traces are valid).
    check({1,2,2,2,1,2},{5,5},4);check({1,2,3,4,5},{15},4);
    check({1,1,1,3,3},{2,1,6},-1);
    for(int t=1;t<=11;++t) {
        const auto cs=compositions(t);
        for(const auto& p:cs) {
            auto dist=oracle(p);
            for(const auto& q:cs) {
                const auto it=dist.find(q);
                check(p,q,it==dist.end()?-1:it->second);
            }
        }
    }
    std::mt19937 gen(6020);
    for(int rep=0;rep<2500;++rep) {
        V p(1+gen()%9),q;
        for(auto& w:p)w=1+static_cast<int>(gen()%7);
        for(auto w:p) {
            if(q.empty()||gen()%3==0)q.push_back(w);else q.back()+=w;
        }
        if(gen()%2==0)++q[gen()%q.size()];
        auto dist=oracle(p);
        const auto it=dist.find(q);
        check(p,q,it==dist.end()?-1:it->second);
    }
    const auto max=std::numeric_limits<std::uint64_t>::max();
    using U=std::vector<std::uint64_t>;
    assert(d::strict_neighbor_absorption_count(U{max,1,max-1},U{max,max})==1);
    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{1}));
    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{max}));
    assert(d::strict_neighbor_absorption_count(U{max-1,1},U{max})==1);
    assert(!d::strict_neighbor_absorption_count(U{max,max},U{max}));
    assert(d::strict_neighbor_absorption_count(std::vector<short>{1,2},U{3})==1);
    for(const auto& [p,q]:std::vector<std::pair<V,V>>{{{0},{1}},{{1},{-2}},{{},{1,0}},{{-1},{}}}) {
        bool bad=false;
        try { (void)d::strict_neighbor_absorption_plan(p,q); }
        catch(const std::invalid_argument&) { bad=true; }
        assert(bad);
    }
    check_large();
    std::cout<<tested<<" small queries, "<<witnesses<<" witnesses, "<<steps<<" replayed steps, 2 x N=200000\n";
}
