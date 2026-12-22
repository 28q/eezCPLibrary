#include "../fast/graph/EdgeRangeConnectivity.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

struct Range { std::size_t l,r; };
using Stats=std::pair<int,int>;
using Clock=std::chrono::steady_clock;

class RollbackParity {
    struct Change { int a,b,old_a,old_b,bad_total,components; bool bad_a; };
    std::vector<int> parent_,parity_;
    std::vector<unsigned char> inconsistent_;
    std::vector<Change> changes_;
    int components_,bad_=0;
    std::pair<int,int> root(int u) const {
        int p=0;
        while (parent_[u]>=0) {p^=parity_[u];u=parent_[u];}
        return {u,p};
    }
public:
    explicit RollbackParity(int n)
        : parent_(n,-1),parity_(n),inconsistent_(n),components_(n) { changes_.reserve(n); }
    std::size_t snapshot() const { return changes_.size(); }
    Stats stats() const { return {components_,bad_}; }
    void add(EdgeRangeParityEdge e) {
        auto [a,x]=root(e.u);
        auto [b,y]=root(e.v);
        if (a==b) {
            if ((x^y)==e.parity||inconsistent_[a]) return;
            changes_.push_back({a,-1,parent_[a],0,bad_,components_,false});
            inconsistent_[a]=true;
            ++bad_;
            return;
        }
        if (parent_[a]>parent_[b]) std::swap(a,b);
        changes_.push_back({a,b,parent_[a],parent_[b],bad_,components_,bool(inconsistent_[a])});
        bad_-=inconsistent_[a]&&inconsistent_[b];
        inconsistent_[a]|=inconsistent_[b];
        parent_[a]+=parent_[b];
        parent_[b]=a;
        parity_[b]=x^y^e.parity;
        --components_;
    }
    void rollback(std::size_t target) {
        while (changes_.size()>target) {
            const auto z=changes_.back();changes_.pop_back();
            parent_[z.a]=z.old_a;
            inconsistent_[z.a]=z.bad_a;
            bad_=z.bad_total;components_=z.components;
            if (z.b>=0) { parent_[z.b]=z.old_b;parity_[z.b]=0; }
        }
    }
};

class DirectParity {
    std::vector<int> parent_,parity_;
    std::vector<unsigned> epoch_;
    std::vector<unsigned char> inconsistent_;
    unsigned stamp_=0;
    int n_,components_,bad_=0;
    std::pair<int,int> root(int u) {
        if (epoch_[u]!=stamp_) {
            epoch_[u]=stamp_;parent_[u]=-1;parity_[u]=0;inconsistent_[u]=0;
            return {u,0};
        }
        if (parent_[u]<0) return {u,0};
        auto [a,p]=root(parent_[u]);
        parent_[u]=a;
        parity_[u]^=p;
        return {a,parity_[u]};
    }
public:
    explicit DirectParity(int n)
        : parent_(n),parity_(n),epoch_(n),inconsistent_(n),n_(n),components_(n) {}
    void reset() {++stamp_;components_=n_;bad_=0;}
    Stats stats() const {return {components_,bad_};}
    void add(EdgeRangeParityEdge e) {
        auto [a,x]=root(e.u);
        auto [b,y]=root(e.v);
        if (a==b) {
            if ((x^y)!=e.parity&&!inconsistent_[a]) { inconsistent_[a]=true;++bad_; }
            return;
        }
        if (parent_[a]>parent_[b]) std::swap(a,b);
        bad_-=inconsistent_[a]&&inconsistent_[b];
        inconsistent_[a]|=inconsistent_[b];
        parent_[a]+=parent_[b];parent_[b]=a;
        parity_[b]=x^y^e.parity;
        --components_;
    }
};

std::vector<Stats> block_queries(int n,const std::vector<EdgeRangeParityEdge>& e,
                                 const std::vector<Range>& query) {
    const auto m=e.size();
    const auto block_width=std::max<std::size_t>(1,static_cast<std::size_t>(m/std::sqrt(query.size())));
    std::vector<std::vector<std::size_t>> blocs(m/block_width+1);
    for (std::size_t i=0;i<query.size();++i) blocs[query[i].l/block_width].push_back(i);
    std::vector<Stats> out(query.size());
    RollbackParity dsu(n);
    for (std::size_t b=0;b<blocs.size();++b) {
        auto& ids=blocs[b];
        std::sort(ids.begin(),ids.end(),[&](std::size_t x,std::size_t y){return query[x].r<query[y].r;});
        const auto end=std::min(m,block_width*(b+1));
        auto pos=end;
        for (auto i:ids) {
            const auto [l,r]=query[i];
            for (;pos<r;++pos) dsu.add(e[pos]);
            const auto chk=dsu.snapshot();
            for (auto x=l;x<std::min(r,end);++x) dsu.add(e[x]);
            out[i]=dsu.stats();
            dsu.rollback(chk);
        }
        dsu.rollback(0);
    }
    return out;
}

std::vector<Stats> direct_queries(int n,const std::vector<EdgeRangeParityEdge>& e,
                                  const std::vector<Range>& query) {
    DirectParity dsu(n);
    std::vector<Stats> out;
    out.reserve(query.size());
    for (const auto [l,r]:query) {
        dsu.reset();
        for (auto i=l;i<r;++i) dsu.add(e[i]);
        out.push_back(dsu.stats());
    }
    return out;
}

struct IndexedRun {
    double total,construction,first_batch,repeat_batch;
    std::vector<Stats> answers;
};

IndexedRun indexed_queries(int n,const std::vector<EdgeRangeParityEdge>& e,
                           const std::vector<Range>& query) {
    const auto start=Clock::now();
    const EdgeRangeParityIndex index(n,e);
    const auto built=Clock::now();
    std::vector<Stats> out;
    out.reserve(query.size());
    for (const auto [l,r]:query) {
        const auto x=index.query(l,r);
        out.emplace_back(x.graph.components,x.inconsistent_components);
    }
    const auto first=Clock::now();
    std::vector<Stats> repeated;
    repeated.reserve(query.size());
    for (auto it=query.rbegin();it!=query.rend();++it) {
        const auto x=index.query(it->l,it->r);
        repeated.emplace_back(x.graph.components,x.inconsistent_components);
    }
    const auto second=Clock::now();
    if (!std::equal(out.begin(),out.end(),repeated.rbegin()))
        throw std::runtime_error("index reuse mismatch");
    const auto ms=[](auto elapsed) {return std::chrono::duration<double,std::milli>(elapsed).count();};
    return {ms(first-start),ms(built-start),ms(first-built),ms(second-first),std::move(out)};
}

template<class F>
std::pair<double,std::vector<Stats>> time_it(const F& execute) {
    const auto start=Clock::now();
    auto out=execute();
    return {std::chrono::duration<double,std::milli>(Clock::now()-start).count(),std::move(out)};
}

double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

void run(std::string_view name,int n,std::size_t m,std::size_t q,bool short_range,bool periodic) {
    std::mt19937_64 rng(221317);
    std::vector<EdgeRangeParityEdge> e;
    std::vector<Range> queries;
    e.reserve(m);queries.reserve(q);
    for (std::size_t i=0;i<m;++i) {
        if (periodic) {
            const auto v=static_cast<int>(i%static_cast<std::size_t>(n-1));
            e.push_back({v,v+1,true});
        } else e.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),bool(rng()%2)});
    }
    for (std::size_t i=0;i<q;++i) {
        auto l=rng()%(m+1),r=rng()%(m+1);
        if (short_range) r=std::min(m,l+r%8);
        if (l>r) std::swap(l,r);
        queries.push_back({l,r});
    }
    const bool measure_direct=short_range || std::uint64_t(m)*q<=150000000;
    std::vector<double> index_time,build_time,first_batch,repeat_batch,block_time,direct_time;
    for (int rep=0;rep<5;++rep) {
        IndexedRun indexed;
        std::pair<double,std::vector<Stats>> blocks;
        if (rep%2) {
            indexed=indexed_queries(n,e,queries);
            blocks=time_it([&]{return block_queries(n,e,queries);});
        } else {
            blocks=time_it([&]{return block_queries(n,e,queries);});
            indexed=indexed_queries(n,e,queries);
        }
        if (indexed.answers!=blocks.second) throw std::runtime_error("block benchmark mismatch");
        index_time.push_back(indexed.total);block_time.push_back(blocks.first);
        build_time.push_back(indexed.construction);
        first_batch.push_back(indexed.first_batch);
        repeat_batch.push_back(indexed.repeat_batch);
        if (measure_direct) {
            const auto direct=time_it([&]{return direct_queries(n,e,queries);});
            if (indexed.answers!=direct.second) throw std::runtime_error("direct benchmark mismatch");
            direct_time.push_back(direct.first);
        }
    }
    std::cout<<name<<" n="<<n<<" m="<<m<<" q="<<q<<std::fixed<<std::setprecision(2)
             <<" index="<<median(index_time)<<"ms (build="<<median(build_time)
             <<"ms first="<<median(first_batch)<<"ms repeat="<<median(repeat_batch)
             <<"ms) block="<<median(block_time)<<"ms";
    if (measure_direct) std::cout<<" direct="<<median(direct_time)<<"ms";
    std::cout<<std::endl;
}

} // namespace

int main() {
    run("mixed broad",4500,160000,100000,false,false);
    run("mixed many",4500,160000,260000,false,false);
    run("path multiedges",12000,140000,70000,false,true);
    run("short only",4500,160000,100000,true,false);
    run("few broad",4500,160000,8,false,false);
}
