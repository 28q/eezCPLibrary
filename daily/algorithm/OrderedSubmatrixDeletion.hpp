#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSubmatrixDeletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSubmatrixDeletion.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct SubmatrixEmbedding {std::vector<int> rows,columns;};
// Delete whole rows and columns, retaining the relative order on both axes.
inline std::optional<SubmatrixEmbedding> ordered_submatrix_deletion(const Matrix& p,const Matrix& q){
    auto [h,w]=detail::shape(p);auto [r,c]=detail::shape(q);if(r>h||c>w)return {};
    auto comb=[](int n,int k){long double v=1;for(int i=1;i<=std::min(k,n-k);++i)v*=static_cast<long double>(n-i+1)/i;return v;};
    bool tr=comb(w,c)<comb(h,r);if(tr){std::swap(h,w);std::swap(r,c);}
    auto at=[&](const Matrix& a,int i,int j){return tr?a[j][i]:a[i][j];};
    std::vector<int> s(r),columns;for(int i=0;i<r;++i)s[i]=i;
    do{
        columns.clear();int next=0;for(int j=0;j<w&&next<c;++j){bool ok=true;for(int i=0;i<r&&ok;++i)ok=at(p,s[i],j)==at(q,i,next);
            if(ok){columns.push_back(j);++next;}}
        if(next==c)return tr?SubmatrixEmbedding{columns,s}:SubmatrixEmbedding{s,columns};
        int k=r-1;while(k>=0&&s[k]==h-r+k)--k;if(k<0)break;
        ++s[k];for(int i=k+1;i<r;++i)s[i]=s[i-1]+1;
    }while(true);return {};
}
}
