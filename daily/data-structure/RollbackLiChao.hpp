#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLiChao.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Lines over a fixed discrete domain. Ties prefer the smallest line ID.
class RollbackLiChao {
public:
    using Coord=std::int64_t;
    using Wide=__int128_t;
    struct Line { Coord slope,intercept,id; };
    struct Answer { Wide value; Coord id; };

private:
    using Index=std::size_t;
    struct Edit { Index node; std::optional<Line> old; };
    std::vector<Coord> x;
    std::vector<std::optional<Line>> tree;
    std::vector<Edit> history;
    bool maximize;

    static Answer evaluate(Line line,Coord x) {
        return {Wide(line.slope)*x+line.intercept,line.id};
    }
    bool better(Answer a,Answer b) const {
        if(a.value==b.value) return a.id<b.id;
        return maximize ? a.value>b.value : a.value<b.value;
    }
    bool better(Line a,Line b,Coord at) const {
        return better(evaluate(a,at),evaluate(b,at));
    }
    void write(Index node,Line line) {
        history.push_back({node,tree[node]});
        tree[node]=line;
    }
    void insert(Index node,Index l,Index r,Line line) {
        if(!tree[node]) { write(node,line); return; }
        const Index m=l+(r-l)/2;
        Line current=*tree[node];
        if(better(line,current,x[m])) {
            write(node,line);
            std::swap(line,current);
        }
        if(r-l==1) return;
        // The midpoint loser can only improve on one side.
        if(better(line,current,x[l])) insert(2*node,l,m,line);
        else if(better(line,current,x[r-1])) insert(2*node+1,m,r,line);
    }
    void segment(Index node,Index l,Index r,Index ql,Index qr,Line line) {
        if(qr<=l || r<=ql) return;
        if(ql<=l && r<=qr) { insert(node,l,r,line); return; }
        const Index m=l+(r-l)/2;
        segment(2*node,l,m,ql,qr,line);
        segment(2*node+1,m,r,ql,qr,line);
    }
    Index rank(Coord v) const {
        return Index(std::lower_bound(x.begin(),x.end(),v)-x.begin());
    }

public:
    explicit RollbackLiChao(std::vector<Coord> coordinates,bool maximum=false)
        : x(std::move(coordinates)),maximize(maximum) {
        std::sort(x.begin(),x.end());
        x.erase(std::unique(x.begin(),x.end()),x.end());
        std::vector<Coord>(x).swap(x);
        if(x.size()>tree.max_size()/4) throw std::length_error("Li Chao coordinate count");
        tree.resize(4*x.size());
    }
    std::size_t snapshot() const { return history.size(); }

    void rollback(std::size_t token) {
        if(token>history.size()) throw std::out_of_range("invalid Li Chao rollback depth");
        while(history.size()>token) {
            auto [node,old]=history.back();
            tree[node]=old;
            history.pop_back();
        }
    }
    void commit() { history.clear(); }

    void add_line(Line line) { if(!x.empty()) insert(1,0,x.size(),line); }
    void add_segment(Coord l,Coord r,Line line) {
        if(l>r) throw std::invalid_argument("inverted Li Chao segment");
        const auto ql=rank(l),qr=rank(r);
        if(ql<qr) segment(1,0,x.size(),ql,qr,line);
    }

    std::optional<Answer> query(Coord at) const {
        const Index i=rank(at);
        if(i==x.size() || x[i]!=at) throw std::out_of_range("unregistered Li Chao coordinate");
        std::optional<Answer> best;
        for(Index node=1,l=0,r=x.size();;) {
            if(tree[node]) {
                Answer a=evaluate(*tree[node],at);
                if(!best || better(a,*best)) best=a;
            }
            if(r-l==1) break;
            const Index m=l+(r-l)/2;
            if(i<m) {node*=2;r=m;}
            else {node=2*node+1;l=m;}
        }
        return best;
    }
};

} // namespace eez::daily
