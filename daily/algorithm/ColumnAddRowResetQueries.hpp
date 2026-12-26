// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnAddRowResetQueries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnAddRowResetQueries.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../data-structure/FenwickTree.hpp"
namespace eez::daily::board {
struct MatrixEdit {
    enum class Kind{add,reset,get};Kind kind;int i,j;std::int32_t value;
    static MatrixEdit add(int l,int r,std::int32_t v){return {Kind::add,l,r,v};}
    static MatrixEdit reset(int row,std::int32_t v){return {Kind::reset,row,0,v};}
    static MatrixEdit get(int row,int col){return {Kind::get,row,col,0};}
};
inline std::vector<std::int64_t> column_add_row_reset_queries(int h,int w,const std::vector<MatrixEdit>& ops){
    using K=MatrixEdit::Kind;
    if(h<=0||w<=0||ops.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()-1))throw std::invalid_argument("invalid shape or event count");
    int n=static_cast<int>(ops.size());std::vector<int> latest(h,-1),slot(n,-1);
    std::vector<std::vector<int>> at(n);std::vector<std::int64_t> ans;
    for(int q=0;q<n;++q){
        auto [k,i,j,v]=ops[q];(void)v;
        if(k==K::add){if(i<0||i>j||j>w)throw std::invalid_argument("column range");continue;}
        if(i<0||i>=h)throw std::invalid_argument("row");
        if(k==K::reset){latest[i]=q;continue;}
        if(k!=K::get||j<0||j>=w)throw std::invalid_argument("column");
        if(latest[i]>=0)at[latest[i]].push_back(q);
        slot[q]=static_cast<int>(ans.size());ans.push_back(0);
    }
    eez::daily::FenwickTree<std::int64_t> bit(w);
    for(int q=0;q<n;++q){
        auto [k,i,j,v]=ops[q];
        if(k==K::add){if(i<j){bit.add(i,v);if(j<w)bit.add(j,-std::int64_t(v));}}
        else if(k==K::reset){for(int z:at[q])ans[slot[z]]=v-bit.prefix_sum(ops[z].j+1);}
        else ans[slot[q]]+=bit.prefix_sum(j+1);
    }
    return ans;
}
} // namespace eez::daily::board
