#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ExactCoverDLX.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/ExactCoverDLX.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class ExactCoverDLX {
    using I=std::size_t;
    struct Link { I l,r,u,d,col,row; };
    std::vector<Link> link_;
    std::vector<I> size_;

    struct Search {
        std::vector<Link> a;
        std::vector<I> size, path;

        void cover(I c) {
            a[a[c].l].r=a[c].r; a[a[c].r].l=a[c].l;
            for(I i=a[c].d;i!=c;i=a[i].d)
                for(I j=a[i].r;j!=i;j=a[j].r) {
                    a[a[j].u].d=a[j].d; a[a[j].d].u=a[j].u;
                    --size[a[j].col];
                }
        }

        void uncover(I c) {
            for(I i=a[c].u;i!=c;i=a[i].u)
                for(I j=a[i].l;j!=i;j=a[j].l) {
                    a[a[j].u].d=j; a[a[j].d].u=j;
                    ++size[a[j].col];
                }
            a[a[c].l].r=c; a[a[c].r].l=c;
        }

        template<class Visit>
        bool dfs(Visit& visit) {
            if(!a[0].r) return visit(std::span<const I>(path));
            auto c=a[0].r;
            for(auto j=a[c].r;j;j=a[j].r) if(size[j]<size[c]) c=j;
            if(!size[c]) return true;
            cover(c);
            for(I i=a[c].d;i!=c;i=a[i].d) {
                path.push_back(a[i].row);
                for(I j=a[i].r;j!=i;j=a[j].r) cover(a[j].col);
                if(!dfs(visit)) return false;
                for(I j=a[i].l;j!=i;j=a[j].l) uncover(a[j].col);
                path.pop_back();
            }
            uncover(c);
            return true;
        }
    };

public:
    // Columns [0,primary) must occur exactly once; others at most once.
    // Every input row must include a primary column.
    ExactCoverDLX(I columns,I primary,const std::vector<std::vector<I>>& rows) {
        if(primary>columns || columns==std::numeric_limits<I>::max())
            throw std::invalid_argument("invalid exact cover column count");
        size_.resize(columns+1);
        link_.reserve(columns+1);
        for(I c=0;c<=columns;++c) {
            const auto l=c<=primary?(c?c-1:primary):c;
            const auto r=c<primary?c+1:(c==primary?0:c);
            link_.push_back({l,r,c,c,c,0});
        }
        std::vector<I> prev(columns,std::numeric_limits<I>::max());
        for(I i=0;i<rows.size();++i) {
            bool required=false;
            const auto first=link_.size();
            for(auto j:rows[i]) {
                if(j>=columns || prev[j]==i) throw std::invalid_argument("invalid exact cover row");
                prev[j]=i;
                required|=j<primary;
                const auto c=j+1,k=link_.size(),u=link_[c].u;
                link_.push_back({k,k,u,c,c,i});
                link_[u].d=k; link_[c].u=k; ++size_[c];
                if(k!=first) {
                    const auto tail=link_[first].l;
                    link_[tail].r=k; link_[first].l=k;
                    link_[k].l=tail; link_[k].r=first;
                }
            }
            if(!required) throw std::invalid_argument("exact cover row without primary column");
        }
    }

    // Visit receives a transient span of row IDs, returning false to stop enumeration.
    template<class Visit>
    bool enumerate(Visit&& visit) const {
        Search s{link_,size_,{}};
        return s.dfs(visit);
    }

    std::optional<std::vector<I>> first_solution() const {
        std::optional<std::vector<I>> ans;
        enumerate([&](std::span<const I> ids){ ans.emplace(ids.begin(),ids.end()); return false; });
        return ans;
    }
};
}  // namespace eez::daily
