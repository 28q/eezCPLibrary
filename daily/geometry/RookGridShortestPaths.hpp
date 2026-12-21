#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RookGridShortestPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RookGridShortestPaths.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class RookGridShortestPaths {
    std::size_t h_,w_;
    std::vector<std::int32_t> dist_;
    std::vector<std::size_t> parent_;
    std::size_t cell(std::size_t r,std::size_t c)const{
        if(r>=h_||c>=w_)throw std::out_of_range("rook grid cell");
        return r*w_+c;
    }
public:
    using Cell=std::pair<std::size_t,std::size_t>;

    // True cells are passable. A move traverses any positive unobstructed axial distance.
    RookGridShortestPaths(const std::vector<std::vector<bool>>& free,std::size_t r,std::size_t c)
        :h_(free.size()),w_(free.empty()?0:free.front().size()){
        if(!h_||!w_||h_>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())/w_)
            throw std::invalid_argument("invalid rook grid dimensions");
        for(const auto& row:free)if(row.size()!=w_)throw std::invalid_argument("ragged rook grid");
        const auto start=cell(r,c);
        if(!free[r][c])throw std::invalid_argument("blocked rook grid source");
        const auto n=h_*w_;
        dist_.assign(n,-1);parent_.assign(n,n);
        struct Run{std::size_t lo,hi;};
        std::vector<Run> rows(n),cols(n);
        std::vector<std::size_t> row_next(n+1),col_next(n+1);
        row_next[n]=col_next[n]=n;
        for(std::size_t i=0;i<h_;++i)for(std::size_t lo=0;lo<w_;){
            if(!free[i][lo]){++lo;continue;}
            auto hi=lo+1;
            while(hi<w_&&free[i][hi])++hi;
            for(auto j=lo;j<hi;++j)rows[i*w_+j]={i*w_+lo,i*w_+hi};
            lo=hi;
        }
        for(std::size_t j=0;j<w_;++j)for(std::size_t lo=0;lo<h_;){
            if(!free[lo][j]){++lo;continue;}
            auto hi=lo+1;
            while(hi<h_&&free[hi][j])++hi;
            for(auto i=lo;i<hi;++i)cols[j*h_+i]={j*h_+lo,j*h_+hi};
            lo=hi;
        }
        for(auto i=n;i-->0;){
            row_next[i]=free[i/w_][i%w_]?i:row_next[i+1];
            col_next[i]=free[i%h_][i/h_]?i:col_next[i+1];
        }
        const auto find=[](auto& next,std::size_t x){
            while(next[x]!=x){next[x]=next[next[x]];x=next[x];}
            return x;
        };
        std::vector<std::size_t> q;
        const auto discover=[&](auto p,auto before,std::int32_t d){
            const auto t=(p%w_)*h_+p/w_;
            row_next[p]=find(row_next,p+1);
            col_next[t]=find(col_next,t+1);
            dist_[p]=d;parent_[p]=before;q.push_back(p);
        };
        discover(start,n,0);
        for(std::size_t a=0;a<q.size();++a){
            auto p=q[a], t=(p%w_)*h_+p/w_;
            auto [l,rh]=rows[p];
            for(auto v=find(row_next,l);v<rh;v=find(row_next,v))discover(v,p,dist_[p]+1);
            auto [u,ch]=cols[t];
            for(auto v=find(col_next,u);v<ch;v=find(col_next,v))
                discover((v%h_)*w_+v/h_,p,dist_[p]+1);
        }
    }

    std::int32_t distance(std::size_t r,std::size_t c)const{return dist_[cell(r,c)];}
    std::vector<Cell> path(std::size_t r,std::size_t c)const{
        auto p=cell(r,c);
        if(dist_[p]<0)return {};
        std::vector<Cell> ans;
        for(;p!=parent_.size();p=parent_[p])ans.emplace_back(p/w_,p%w_);
        return {ans.rbegin(),ans.rend()};
    }
};

} // namespace eez::daily
