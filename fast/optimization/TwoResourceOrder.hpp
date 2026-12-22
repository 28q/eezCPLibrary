#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/TwoResourceOrder.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/TwoResourceOrder.hpp.html
#include "../../daily/data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

class TwoResourceOrder {
public:
    using I=std::int64_t;
    using Count=std::uint64_t;
    using Wide=__int128_t;
    using WideCount=__uint128_t;
    struct Job { I x_begin,x_end,y_begin,y_end,weight; };
    struct Rules {
        bool x_touch=false,y_touch=false;
        Count x_gap=0,y_gap=0;
    };
    struct Analysis {
        Wide weight=0;
        std::vector<int> chain;
        int longest=0;
        std::vector<int> level;
    };
    struct Link { int from,to; Count amount; };
    struct Cover {
        WideCount number=0;
        std::vector<Count> starts,ends;
        std::vector<Link> links;
    };

private:
    struct Event { Wide x,y;int id;bool finish; };
    struct Best { Wide weight=0;int prev=-1,depth=0; };
    static std::vector<Event> events(std::span<const Job> jobs,Rules rules) {
        if(jobs.size()>=std::size_t(std::numeric_limits<int>::max())/2)
            throw std::length_error("too many two resource jobs");
        std::vector<Event> out;
        out.reserve(2*jobs.size());
        for(int i=0;i<static_cast<int>(jobs.size());++i){
            const auto j=jobs[i];
            if(j.x_begin>j.x_end||j.y_begin>j.y_end)
                throw std::invalid_argument("reversed two resource interval");
            const Wide x=Wide(j.x_end)+rules.x_gap,y=Wide(j.y_end)+rules.y_gap;
            if(rules.x_touch&&rules.y_touch&&x==j.x_begin&&y==j.y_begin)
                throw std::invalid_argument("two resource job can precede itself");
            out.push_back({j.x_begin,j.y_begin,i,false});
            out.push_back({x,y,i,true});
        }
        std::sort(out.begin(),out.end(),[&](Event a,Event b){
            if(a.x!=b.x)return a.x<b.x;
            if(rules.x_touch&&a.y!=b.y)return a.y<b.y;
            if(a.finish!=b.finish)return rules.x_touch&&rules.y_touch?a.finish:!a.finish;
            return a.id<b.id;
        });
        return out;
    }

public:
    // level is the 0-based longest-chain rank of each job, and partitions jobs into antichains.
    static Analysis analyze(std::span<const Job> jobs,Rules rules) {
        const auto schedule=events(jobs,rules);
        std::vector<Wide> ends;
        ends.reserve(jobs.size());
        for(Event e:schedule)if(e.finish)ends.push_back(e.y);
        std::sort(ends.begin(),ends.end());
        ends.erase(std::unique(ends.begin(),ends.end()),ends.end());
        const auto merge=[](Best a,Best b){
            const int d=std::max(a.depth,b.depth);
            if(b.weight>a.weight||(b.weight==a.weight&&b.prev<a.prev))a=b;
            a.depth=d;
            return a;
        };
        eez::daily::SegmentTree<Best,decltype(merge)> tree(ends.size(),Best{},merge);
        Analysis out;
        out.level.resize(jobs.size());
        std::vector<int> pred(jobs.size(),-1);
        std::vector<Wide> dp(jobs.size());
        for(Event e:schedule){
            const auto m=std::lower_bound(ends.begin(),ends.end(),e.y);
            const auto i=std::size_t(m-ends.begin());
            if(e.finish){
                const Best here{dp[e.id],e.id,out.level[e.id]+1};
                tree.set(i,merge(tree.get(i),here));
            }else{
                const auto r=i+(rules.y_touch&&m!=ends.end()&&*m==e.y);
                const auto best=tree.fold(0,r);
                dp[e.id]=best.weight+jobs[e.id].weight;
                pred[e.id]=best.prev;
                out.level[e.id]=best.depth;
            }
        }
        const auto best=tree.all_fold();
        out.weight=best.weight;
        out.longest=best.depth;
        for(int i=best.prev;i>=0;i=pred[i])out.chain.push_back(i);
        std::reverse(out.chain.begin(),out.chain.end());
        return out;
    }
    static Analysis analyze(std::span<const Job> jobs) {return analyze(jobs,Rules{});}

    // Multiplicities are not expanded. omit copies to cover one copy of each job.
    static Cover minimum_chain_cover(std::span<const Job> jobs,std::span<const Count> copies,Rules rules) {
        if(!copies.empty()&&copies.size()!=jobs.size())
            throw std::invalid_argument("two resource copy count size");
        const auto schedule=events(jobs,rules);
        Cover out;
        out.starts.resize(jobs.size(),1);
        if(!copies.empty())std::copy(copies.begin(),copies.end(),out.starts.begin());
        out.ends=out.starts;
        for(auto c:out.starts)out.number+=c;
        std::set<std::pair<Wide,int>> open;
        for(Event e:schedule){
            if(e.finish){
                if(out.ends[e.id])open.emplace(e.y,e.id);
                continue;
            }
            auto& need=out.starts[e.id];
            while(need){
                auto i=rules.y_touch?open.upper_bound({e.y,std::numeric_limits<int>::max()}):
                                     open.lower_bound({e.y,-1});
                if(i==open.begin())break;
                --i;
                const int from=i->second;
                auto& supply=out.ends[from];
                const Count take=std::min(supply,need);
                out.links.push_back({from,e.id,take});
                supply-=take;need-=take;out.number-=take;
                if(!supply)open.erase(i);
            }
        }
        return out;
    }
    static Cover minimum_chain_cover(std::span<const Job> jobs,std::span<const Count> copies={}) {
        return minimum_chain_cover(jobs,copies,Rules{});
    }
};

} // namespace eez::fast
