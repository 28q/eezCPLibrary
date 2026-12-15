#include "../fast/dp/SubunitMongeProduct.hpp"
#include <cassert>
#include <numeric>
#include <random>

using V = std::vector<int>;
using M = std::vector<V>;
using eez::fast::subunit_monge_product;

M explicit_matrix(const V& density, int columns) {
    M a(density.size()+1,V(columns+1));
    for(int i=int(density.size());i-->0;)
        for(int j=0;j<=columns;++j)
            a[i][j]=a[i+1][j]+(0<=density[i] && density[i]<j);
    return a;
}

void check(const V& p,const V& q,int columns) {
    const int n=p.size(), m=q.size();
    const M a=explicit_matrix(p,m),b=explicit_matrix(q,columns);
    const V product=subunit_monge_product(p,q,columns);
    assert(product.size()==p.size());
    V used(columns);
    for(int j:product) {
        assert(-1<=j && j<columns);
        if(j>=0)assert(!used[j]++);
    }
    const M got=explicit_matrix(product,columns);
    for(int i=0;i<=n;++i) for(int j=0;j<=columns;++j) {
        int value=n+m+columns+1;
        for(int t=0;t<=m;++t)value=std::min(value,a[i][t]+b[t][j]);
        assert(got[i][j]==value);
    }
}

std::vector<V> all(int rows, int cols) {
    std::vector<V> result;
    V p(rows,-1);
    auto visit=[&](auto&& self,int i,unsigned mask)->void {
        if(i==rows){result.push_back(p);return;}
        p[i]=-1;
        self(self,i+1,mask);
        for(int j=0;j<cols;++j)if(!((mask>>j)&1)){
            p[i]=j;
            self(self,i+1,mask | (1u<<j));
        }
    };
    visit(visit,0,0);
    return result;
}

int main() {
    for(int n=0;n<=3;++n)for(int m=0;m<=3;++m)for(int c=0;c<=3;++c)
        for(const auto& p:all(n,m))for(const auto& q:all(m,c))check(p,q,c);

    std::mt19937 rng(901393);
    auto random=[&](int rows,int cols,int holes) {
        V r(rows), v(cols), p(rows,-1);
        std::iota(r.begin(),r.end(),0);
        std::iota(v.begin(),v.end(),0);
        std::shuffle(r.begin(),r.end(),rng);
        std::shuffle(v.begin(),v.end(),rng);
        for(int i=0;i<std::min(rows,cols);++i)
            if(int(rng()%100)>=holes)p[r[i]]=v[i];
        return p;
    };
    for(int t=0;t<540;++t) {
        const int n=rng()%66,m=rng()%80,c=rng()%67;
        const int holes=t%5*20;
        check(random(n,m,holes),random(m,c,holes),c);
    }
    for(int n:{15,16,17,31,32,33,63,64,65}) {
        V p(n),q(n);
        std::iota(p.begin(),p.end(),0);
        q=p;
        std::reverse(q.begin(),q.end());
        check(p,q,n);
        check(q,q,n);
        check(q,p,n);
        check({-1,-1},q,n+6);
        check(q,V(n,-1),0);
    }
    assert(subunit_monge_product({1,0},{1,0},2)==V({1,0}));
    assert(subunit_monge_product({1,-1,0},{0,1},2)==V({1,-1,0}));

    auto fail=[](auto f) {
        try {f();} catch(const std::invalid_argument&) {return;}
        assert(false);
    };
    fail([] { subunit_monge_product({},{},-1); });
    fail([] { subunit_monge_product({-2},{0},1); });
    fail([] { subunit_monge_product({1},{0},1); });
    fail([] { subunit_monge_product({0,0},{0},1); });
    fail([] { subunit_monge_product({0},{0,0},1); });
    fail([] { subunit_monge_product({0},{0},0); });
    fail([] { subunit_monge_product({},{-2},1); });
}
