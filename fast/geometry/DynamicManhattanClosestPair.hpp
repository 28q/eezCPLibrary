#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicManhattanClosestPair.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/DynamicManhattanClosestPair.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

struct DynamicManhattanPoint {
    std::int64_t x,y,offset,color;
    int begin,end; // active in [begin,end), referring to snapshot indices
};
struct DynamicManhattanPair {
    __int128_t score;
    int first,second;
    bool operator==(const DynamicManhattanPair&) const=default;
};
enum class DynamicManhattanMethod { Automatic, StaticSweep, Rollback };
struct DynamicManhattanResult {
    DynamicManhattanMethod method;
    std::vector<std::optional<DynamicManhattanPair>> answers;
};

namespace dynamic_manhattan_detail {
using W=__int128_t;
using Points=std::span<const DynamicManhattanPoint>;
using Answer=std::optional<DynamicManhattanPair>;

inline void relax(Answer& a,const DynamicManhattanPair& b) {
    if(!a || std::tie(b.score,b.first,b.second)<std::tie(a->score,a->first,a->second)) a=b;
}
inline DynamicManhattanPair evaluate(Points p,int i,int j) {
    if(i>j) std::swap(i,j);
    const W dx=W(p[i].x)-p[j].x,dy=W(p[i].y)-p[j].y;
    return {(dx<0?-dx:dx)+(dy<0?-dy:dy)+W(p[i].offset)+p[j].offset,i,j};
}

struct Plan {
    std::vector<int> live,times,begin,end;
    std::size_t base=1;
    std::uint64_t placements=0,static_visits=0;
    Plan(int snapshots,Points p):times{0,snapshots},begin(p.size()),end(p.size()) {
        const int n=static_cast<int>(p.size());
        for(int i=0;i<n;++i) {
            const auto& x=p[i];
            if(x.begin<0 || x.begin>x.end || x.end>snapshots)
                throw std::invalid_argument("invalid Manhattan point lifetime");
            if(x.begin==x.end) continue;
            live.push_back(i);times.push_back(x.begin);times.push_back(x.end);
        }
        std::sort(times.begin(),times.end());times.erase(std::unique(times.begin(),times.end()),times.end());
        if(live.empty()) return;
        const auto k=times.size()-1;
        base=std::bit_ceil(k);
        std::vector<int> delta(times.size());
        for(int i:live) {
            begin[i]=static_cast<int>(std::lower_bound(times.begin(),times.end(),p[i].begin)-times.begin());
            end[i]=static_cast<int>(std::lower_bound(times.begin(),times.end(),p[i].end)-times.begin());
            ++delta[begin[i]];--delta[end[i]];
            for(std::size_t l=base+static_cast<std::size_t>(begin[i]),r=base+static_cast<std::size_t>(end[i]);
                l<r;l/=2,r/=2) {
                if(l&1) {++placements;++l;}
                if(r&1) {++placements;--r;}
            }
        }
        int active=0;
        for(std::size_t i=0;i<k;++i) {active+=delta[i];if(active>=2) static_visits+=active;}
    }
};

struct Ranks {
    std::vector<int> x,y,in_y_order;
    int nx=0,ny=0;
    Ranks(Points p,const std::vector<int>& live):x(p.size()),y(p.size()),in_y_order(live) {
        auto xs=live;
        std::sort(xs.begin(),xs.end(),[&](int a,int b){return p[a].x<p[b].x;});
        std::sort(in_y_order.begin(),in_y_order.end(),[&](int a,int b){return p[a].y<p[b].y;});
        for(std::size_t i=0;i<live.size();++i) {
            if(!i || p[xs[i]].x!=p[xs[i-1]].x) ++nx;
            if(!i || p[in_y_order[i]].y!=p[in_y_order[i-1]].y) ++ny;
            x[xs[i]]=nx;y[in_y_order[i]]=ny;
        }
    }
};
struct Top {int a=-1,b=-1;bool operator==(const Top&) const=default;};
struct Pass {
    Points p;
    bool distinct;
    std::vector<int> x,y;
    std::vector<W> key;
    Pass(Points points,bool colors,const Plan& plan,const Ranks& rank,int sx,int sy)
        :p(points),distinct(colors),x(rank.x),y(rank.y),key(p.size()) {
        for(int i:plan.live) {
            if(sx<0) x[i]=rank.nx+1-x[i];
            if(sy<0) y[i]=rank.ny+1-y[i];
            key[i]=W(sx)*p[i].x+W(sy)*p[i].y-p[i].offset;
        }
    }
    bool better(int i,int j) const {
        return i>=0 && (j<0 || key[i]>key[j] || (key[i]==key[j] && i<j));
    }
    int eligible(Top a,int i) const {
        return a.a>=0 && distinct && p[a.a].color==p[i].color ? a.b : a.a;
    }
    Top add(Top a,int i) const {
        if(!distinct) return better(i,a.a)?Top{i,-1}:a;
        if(a.a>=0 && p[a.a].color==p[i].color) {
            if(better(i,a.a)) a.a=i;
            return a;
        }
        if(better(i,a.a)) return {i,a.a};
        if(better(i,a.b)) a.b=i;
        return a;
    }
};

struct RollbackFenwick {
    struct Row {std::vector<int> y;std::size_t offset=0;};
    const Pass& pass;
    std::vector<Row> rows;
    std::vector<Top> data;
    std::vector<std::pair<std::size_t,Top>> history;
    RollbackFenwick(const Pass& p,const Ranks& rank,bool reverse_y)
        :pass(p),rows(static_cast<std::size_t>(rank.nx)+1) {
        const auto push=[&](int i) {
            for(int k=p.x[i];k<=rank.nx;k+=k&-k) {
                auto& y=rows[k].y;
                if(y.empty() || y.back()!=p.y[i]) y.push_back(p.y[i]);
            }
        };
        if(reverse_y) for(auto i=rank.in_y_order.rbegin();i!=rank.in_y_order.rend();++i) push(*i);
        else for(int i:rank.in_y_order) push(i);
        std::size_t cells=0;
        for(auto& row:rows) {
            row.offset=cells;
            const auto add=row.y.size()+1;
            if(add>data.max_size()-cells) throw std::length_error("Manhattan Fenwick table too large");
            cells+=add;
        }
        data.resize(cells);
    }
    int query(int i) const {
        int best=-1;
        for(int k=pass.x[i];k;k-=k&-k) {
            const auto& row=rows[k];
            int j=static_cast<int>(std::upper_bound(row.y.begin(),row.y.end(),pass.y[i])-row.y.begin());
            for(;j;j-=j&-j) {
                int u=pass.eligible(data[row.offset+static_cast<std::size_t>(j)],i);
                if(pass.better(u,best)) best=u;
            }
        }
        return best;
    }
    void insert(int i) {
        for(int k=pass.x[i];static_cast<std::size_t>(k)<rows.size();k+=k&-k) {
            const auto& row=rows[k];
            int j=static_cast<int>(std::lower_bound(row.y.begin(),row.y.end(),pass.y[i])-row.y.begin())+1;
            for(;static_cast<std::size_t>(j)<=row.y.size();j+=j&-j) {
                auto t=row.offset+static_cast<std::size_t>(j);
                const auto now=pass.add(data[t],i);
                if(now!=data[t]) {history.emplace_back(t,data[t]);data[t]=now;}
            }
        }
    }
    void restore(std::size_t saved) {
        while(history.size()>saved) {
            const auto [i,old]=history.back();history.pop_back();data[i]=old;
        }
    }
};

inline void rollback_answers(Points p,bool colors,const Plan& plan,const Ranks& rank,
                             std::vector<Answer>& out) {
    std::vector<std::vector<int>> segment;
    if(plan.base>segment.max_size()/2) throw std::length_error("Manhattan time tree too large");
    segment.resize(2*plan.base);
    for(int i:plan.live)
        for(std::size_t l=plan.base+static_cast<std::size_t>(plan.begin[i]),
                        r=plan.base+static_cast<std::size_t>(plan.end[i]);l<r;l/=2,r/=2) {
            if(l&1)segment[l++].push_back(i);
            if(r&1)segment[--r].push_back(i);
        }
    for(int sx:{1,-1}) for(int sy:{1,-1}) {
        const Pass pass(p,colors,plan,rank,sx,sy);
        RollbackFenwick fenwick(pass,rank,sy<0);
        const auto visit=[&](auto&& self,std::size_t node,Answer best)->void {
            const auto checkpoint=fenwick.history.size();
            for(int i:segment[node]) {
                const int j=fenwick.query(i);
                if(j>=0) relax(best,evaluate(p,i,j));
                fenwick.insert(i);
            }
            if(node>=plan.base) {
                const auto t=node-plan.base;
                if(t<out.size() && best) relax(out[t],*best);
            } else {
                self(self,2*node,best);self(self,2*node+1,best);
            }
            fenwick.restore(checkpoint);
        };
        visit(visit,1,std::nullopt);
    }
}

inline void static_answers(Points p,bool colors,const Plan& plan,const Ranks& rank,
                           std::vector<Answer>& out) {
    std::vector<std::vector<int>> enter(out.size()),leave(out.size());
    for(int i:plan.live) {
        enter[plan.begin[i]].push_back(i);
        if(static_cast<std::size_t>(plan.end[i])<out.size()) leave[plan.end[i]].push_back(i);
    }
    for(int sx:{1,-1}) for(int sy:{1,-1}) {
        const Pass pass(p,colors,plan,rank,sx,sy);
        std::vector<Top> bit(static_cast<std::size_t>(rank.ny)+1);
        std::vector<int> touched,active,sorted,position(p.size(),-1);
        for(std::size_t t=0;t<out.size();++t) {
            for(int i:leave[t]) {
                const int pos=position[i],last=active.back();
                active[pos]=last;position[last]=pos;active.pop_back();position[i]=-1;
            }
            for(int i:enter[t]) {
                position[i]=static_cast<int>(active.size());active.push_back(i);
            }
            if(active.size()<2) continue;
            sorted=active;
            std::sort(sorted.begin(),sorted.end(),[&](int a,int b) {
                return pass.x[a]==pass.x[b]?a<b:pass.x[a]<pass.x[b];
            });
            for(int i:sorted) {
                int best=-1;
                for(int j=pass.y[i];j;j-=j&-j) {
                    const int z=pass.eligible(bit[j],i);
                    if(pass.better(z,best))best=z;
                }
                if(best>=0) relax(out[t],evaluate(p,i,best));
                for(int j=pass.y[i];j<=rank.ny;j+=j&-j) {
                    if(bit[j].a<0)touched.push_back(j);
                    bit[j]=pass.add(bit[j],i);
                }
            }
            for(int j:touched)bit[j]={};
            touched.clear();
        }
    }
}
} // namespace dynamic_manhattan_detail

// Score = L1 distance + both offsets, with lexicographically smallest input
// index pair on ties. Single lifetime per input record; equal coordinates are allowed.
inline DynamicManhattanResult dynamic_manhattan_closest_pair(
    int snapshots,std::span<const DynamicManhattanPoint> points,bool distinct_colors=false,
    DynamicManhattanMethod method=DynamicManhattanMethod::Automatic) {
    using namespace dynamic_manhattan_detail;
    if(snapshots<0) throw std::invalid_argument("negative Manhattan snapshot count");
    if(points.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))
        throw std::length_error("too many Manhattan lifetime records");
    const Plan plan(snapshots,points);
    if(method==DynamicManhattanMethod::Automatic) {
        const auto l=static_cast<std::uint64_t>(std::bit_width(plan.live.size()));
        const auto effort=(plan.placements+plan.live.size())*l;
        method=plan.static_visits>2*effort ? DynamicManhattanMethod::Rollback
                                           : DynamicManhattanMethod::StaticSweep;
    }
    if(method!=DynamicManhattanMethod::Rollback && method!=DynamicManhattanMethod::StaticSweep)
        throw std::invalid_argument("unknown Manhattan closest pair method");
    DynamicManhattanResult out{method,std::vector<Answer>(snapshots)};
    if(plan.live.size()<2 || !plan.static_visits) return out;
    const Ranks rank(points,plan.live);
    std::vector<Answer> compact(plan.times.size()-1);
    if(method==DynamicManhattanMethod::Rollback) rollback_answers(points,distinct_colors,plan,rank,compact);
    else static_answers(points,distinct_colors,plan,rank,compact);
    for(std::size_t t=0;t<compact.size();++t)
        std::fill(out.answers.begin()+plan.times[t],out.answers.begin()+plan.times[t+1],compact[t]);
    return out;
}

} // namespace eez::fast
