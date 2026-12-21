#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestTreeColor.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/NearestTreeColor.hpp.html
#include "CentroidDecomposition.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct NearestTreeColorMatch { int vertex,distance; };

template<std::totally_ordered Color=int>
class NearestTreeColor {
    struct Record { Color color; int distance,vertex; };
    CentroidDecomposition centroid_;
    std::vector<std::vector<Record>> records_;

    static int checked_size(std::size_t n) {
        if(n>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("nearest tree color size");
        return static_cast<int>(n);
    }
    void check(int v) const {
        if(v<0 || static_cast<std::size_t>(v)>=records_.size())
            throw std::out_of_range("nearest tree color vertex");
    }

public:
    NearestTreeColor(std::span<const Color> colors,std::span<const std::pair<int,int>> edges)
        :centroid_(checked_size(colors.size()),edges,true),records_(colors.size()) {
        for(int v=0;v<static_cast<int>(colors.size());++v)
            for(int c=v;c>=0;c=centroid_.parent[c])
                records_[c].push_back({colors[v],centroid_.dist[v][centroid_.level[c]],v});
        for(auto& row:records_) {
            std::sort(row.begin(),row.end(),[](const Record& a,const Record& b) {
                if(a.color!=b.color) return a.color<b.color;
                return std::pair{a.distance,a.vertex}<std::pair{b.distance,b.vertex};
            });
            std::size_t out=0;
            for(std::size_t i=0;i<row.size();) {
                std::size_t end=i+1;
                while(end<row.size() && row[end].color==row[i].color) ++end;
                const std::size_t keep_end=std::min(end,i+2);
                for(;i<keep_end;++i,++out) if(i!=out) row[out]=std::move(row[i]);
                i=end;
            }
            row.erase(row.begin()+out,row.end());
        }
    }

    std::optional<NearestTreeColorMatch> nearest(int v,const Color& color,
                                                std::optional<int> excluded=std::nullopt) const {
        check(v);
        if(excluded) check(*excluded);
        std::pair<std::int64_t,int> best{std::numeric_limits<std::int64_t>::max(),-1};
        for(int c=v;c>=0;c=centroid_.parent[c]) {
            const auto& row=records_[c];
            auto it=std::lower_bound(row.begin(),row.end(),color,
                                    [](const Record& a,const Color& b){return a.color<b;});
            if(it!=row.end() && it->color==color && excluded && it->vertex==*excluded) ++it;
            if(it==row.end() || it->color!=color) continue;
            const std::int64_t d=std::int64_t(it->distance)+centroid_.dist[v][centroid_.level[c]];
            best=std::min(best,std::pair{d,it->vertex});
        }
        if(best.second<0) return std::nullopt;
        return NearestTreeColorMatch{best.second,static_cast<int>(best.first)};
    }
};
}  // namespace eez::daily
