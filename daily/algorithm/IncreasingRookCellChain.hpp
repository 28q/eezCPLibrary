// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingRookCellChain.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingRookCellChain.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> increasing_rook_cell_chain(const Matrix& g){
    auto [h,w]=detail::shape(g);int n=h*w;if(n==0)return {};
    std::vector<int> idx(n),dist(n),pre(n,-1),row(h,-1),col(w,-1);
    for(int p=0;p<n;++p)idx[p]=p;
    auto val=[&](int p){return g[p/w][p%w];};
    std::sort(idx.begin(),idx.end(),[&](int a,int b){return val(a)<val(b);});
    auto best=[&](int a,int b){return a<0?b:b<0?a:dist[a]>=dist[b]?a:b;};
    int finish=-1;
    for(int i=0;i<n;){int j=i+1;while(j<n&&val(idx[j])==val(idx[i]))++j;
        for(int k=i;k<j;++k){int p=idx[k];pre[p]=best(row[p/w],col[p%w]);dist[p]=1+(pre[p]<0?0:dist[pre[p]]);}
        for(int k=i;k<j;++k){int p=idx[k];row[p/w]=best(row[p/w],p);col[p%w]=best(col[p%w],p);finish=best(finish,p);}
        i=j;
    }
    std::vector<Cell> path;for(int p=finish;p>=0;p=pre[p])path.push_back({p/w,p%w});std::reverse(path.begin(),path.end());return path;
}
} // namespace eez::daily::board
