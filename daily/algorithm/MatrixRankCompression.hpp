// https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRankCompression.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRankCompression.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../data-structure/UnionFind.hpp"
namespace eez::daily::board {
inline Matrix matrix_rank_compression(const Matrix& a){
    auto [h,w]=detail::shape(a);int n=h*w;Matrix out(h,std::vector<std::int32_t>(w));if(!n)return out;
    std::vector<int> idx(n),rr(h),cc(w),fr(h,-1),fc(w,-1),rank(n);
    for(int i=0;i<n;++i)idx[i]=i;
    auto val=[&](int i){return a[i/w][i%w];};
    std::sort(idx.begin(),idx.end(),[&](int i,int j){return val(i)<val(j);});eez::daily::UnionFind uf(n);
    for(int l=0;l<n;){
        int end=l+1;while(end<n&&val(idx[end])==val(idx[l]))++end;
        for(int p=l;p<end;++p){
            int i=idx[p],r=i/w,c=i%w;
            if(fr[r]>=0)uf.merge(i,fr[r]);
            if(fc[c]>=0)uf.merge(i,fc[c]);
            fr[r]=i;fc[c]=i;
        }
        for(int p=l;p<end;++p){int i=idx[p],t=uf.leader(i);rank[t]=std::max(rank[t],1+std::max(rr[i/w],cc[i%w]));}
        for(int p=l;p<end;++p){int i=idx[p],r=i/w,c=i%w,t=rank[uf.leader(i)];
            out[r][c]=t;rr[r]=std::max(rr[r],t);cc[c]=std::max(cc[c],t);fr[r]=fc[c]=-1;
        }
        l=end;
    }
    return out;
}
} // namespace eez::daily::board
