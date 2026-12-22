#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/DominanceDownset.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/DominanceDownset.hpp.html
#include "../../daily/data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::fast {

class DominanceDownset {
public:
    using I=std::int64_t;
    using Wide=__int128_t;
    enum class Requirement { free,include,exclude };
    struct Point { I x,y,weight; Requirement rule=Requirement::free; };
    struct Step { I x; std::optional<I> max_y; };
    struct Result {
        Wide weight=0;
        std::vector<int> included;
        std::vector<Step> staircase;
    };

private:
    using W=Wide;
    struct Tag { bool assign; W value; };
    struct Block { int l,r; W value; };
    struct Clip { int l,r,to; };
    struct Column { int l,r; std::size_t first,last; };

public:
    // If a point is included, every point weakly southwest of it is included.
    // Among optimal sets, return the unique inclusion-minimal one.
    static std::optional<Result> solve(std::span<const Point> points) {
        if(points.size()>=std::size_t(std::numeric_limits<int>::max())/2)
            throw std::length_error("dominance downset size");
        if(points.empty())return Result{};
        const int n=static_cast<int>(points.size());
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a,int b){
            return std::tuple{points[a].x,points[a].y,a}<std::tuple{points[b].x,points[b].y,b};
        });
        std::vector<I> ys;
        ys.reserve(points.size());
        for(auto p:points){
            if(p.rule!=Requirement::free&&p.rule!=Requirement::include&&p.rule!=Requirement::exclude)
                throw std::invalid_argument("invalid dominance downset requirement");
            ys.push_back(p.y);
        }
        std::sort(ys.begin(),ys.end());
        ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
        int cap=static_cast<int>(ys.size());
        constexpr W inf=W(1)<<120;
        auto state=eez::daily::make_lazy_segment_tree<Tag>(std::vector<W>(ys.size()+1),inf,
            [](W a,W b){return std::min(a,b);},
            [](Tag t,W z){return z==inf?inf:t.assign?t.value:z+t.value;},
            [](Tag newer,Tag older){
                if(newer.assign)return newer;
                older.value+=newer.value;
                return older;
            });
        std::vector<Block> row;
        std::vector<Clip> clipped;
        std::vector<Column> columns;
        for(int l=0;l<n;){
            const I x=points[order[l]].x;
            int r=l,prev=0,low=0;
            W sum=0;
            row.clear();
            while(r<n&&points[order[r]].x==x){
                const I y=points[order[r]].y;
                const int h=1+static_cast<int>(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());
                row.push_back({prev,h,sum});
                do{
                    const auto p=points[order[r++]];
                    sum+=p.weight;
                    if(p.rule==Requirement::include)low=std::max(low,h);
                    else if(p.rule==Requirement::exclude)cap=std::min(cap,h-1);
                }while(r<n&&points[order[r]].x==x&&points[order[r]].y==y);
                prev=h;
            }
            row.push_back({prev,static_cast<int>(ys.size())+1,sum});
            if(low>cap)return std::nullopt;
            const auto first=clipped.size();
            bool has_right=false;
            int source=low;
            W right=0;
            for(std::size_t j=row.size();j--;){
                const int a=std::max(low,row[j].l),b=std::min(cap+1,row[j].r);
                if(a>=b)continue;
                if(row[j].value)state.apply(a,b,{false,row[j].value});
                if(has_right&&state.get(b-1)<right){
                    const int t=static_cast<int>(state.max_right(a,[&](W z){return z>=right;}));
                    state.apply(t,b,{true,right});
                    clipped.push_back({t,b,source});
                    if(t==a)continue;
                }
                // Equal values keep the earlier cutoff, not the one to the right.
                right=state.get(a);
                source=a;
                has_right=true;
            }
            if(low){
                state.apply(0,low,{true,right});
                clipped.push_back({0,low,source});
            }
            std::reverse(clipped.begin()+first,clipped.end());
            columns.push_back({l,r,first,clipped.size()});
            l=r;
        }

        Result out;
        out.weight=state.get(0);
        out.staircase.resize(columns.size());
        std::vector<bool> take(n);
        int t=0;
        for(std::size_t j=columns.size();j--;){
            const auto c=columns[j];
            const auto a=clipped.begin()+c.first,b=clipped.begin()+c.last;
            auto z=std::upper_bound(a,b,t,[](int x,Clip v){return x<v.l;});
            if(z!=a&&t<(z-1)->r)t=(z-1)->to;
            auto& step=out.staircase[j];
            step.x=points[order[c.l]].x;
            if(t){
                step.max_y=ys[t-1];
                for(int i=c.l;i<c.r&&points[order[i]].y<=*step.max_y;++i)take[order[i]]=true;
            }
        }
        for(int i=0;i<n;++i)if(take[i])out.included.push_back(i);
        return out;
    }
};

} // namespace eez::fast
