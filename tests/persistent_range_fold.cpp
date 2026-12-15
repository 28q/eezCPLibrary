#include "../daily/data-structure/PersistentRangeFold.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <random>

using eez::daily::PersistentRangeFold;
struct Matrix {
    std::array<int,4> a{};
    friend bool operator==(const Matrix&,const Matrix&)=default;
};
static constexpr int p=1009;
static constexpr Matrix id{{1,0,0,1}};
static Matrix mul(const Matrix& a,const Matrix& b) {
    Matrix c;
    for(int i=0;i<2;++i) for(int j=0;j<2;++j) for(int k=0;k<2;++k)
        c.a[2*i+j]=(c.a[2*i+j]+a.a[2*i+k]*b.a[2*k+j])%p;
    return c;
}
struct Action { Matrix a,inverse; }; // no equality/default tag required
static Action compose(const Action& newer,const Action& older) {
    return {mul(newer.a,older.a),mul(older.inverse,newer.inverse)};
}
static Matrix map(const Action& x,const Matrix& a,int) {
    return mul(mul(x.a,a),x.inverse);
}
using Tree=PersistentRangeFold<Matrix,Action,decltype(&mul),decltype(&map),decltype(&compose)>;
int main() {
    std::mt19937 rng(983811);
    for(int t=0;t<350;++t) {
        const int n=rng()%45;
        auto x=[&](int z) {
            int a=int(rng()%p);
            if(z%2) return Action{Matrix{{1,a,0,1}},Matrix{{1,(p-a)%p,0,1}}};
            return Action{Matrix{{1,0,a,1}},Matrix{{1,0,(p-a)%p,1}}};
        };
        std::vector<std::vector<Matrix>> oracle(1,std::vector<Matrix>(n));
        for(auto& v:oracle[0]) for(auto& z:v.a) z=rng()%p;
        Tree tree(oracle[0],id,mul,map,compose);
        for(int q=0;q<150;++q) {
            auto from=rng()%oracle.size(),to=rng()%oracle.size();
            int l=rng()%(n+1),r=rng()%(n+1);
            if(l>r) std::swap(l,r);
            if(q%12<3) {l=0;r=n;}
            if(q%12==3) {l=n/4;r=n-n/4;}
            auto a=oracle[to];
            std::size_t v,nodes=tree.storage_nodes();
            if(q%12<3 || q%3==1) {
                auto f=x(q);
                v=tree.apply(to,l,r,f);
                for(int i=l;i<r;++i) a[i]=map(f,a[i],1);
            } else {
                if(q%12==3) from=oracle.size()-1; // donor may hold full-range lazy tag
                v=tree.splice(to,from,l,r);
                std::copy(oracle[from].begin()+l,oracle[from].begin()+r,a.begin()+l);
            }
            if(l==r) assert(tree.storage_nodes()==nodes);
            assert(v==oracle.size());
            oracle.push_back(std::move(a));
            nodes=tree.storage_nodes();
            for(auto target:{v,from,to}) {
                int a0=rng()%(n+1),b=rng()%(n+1);
                if(a0>b) std::swap(a0,b);
                auto expected=id;
                for(int i=a0;i<b;++i) expected=mul(expected,oracle[target][i]);
                assert(tree.fold(target,a0,b)==expected);
            }
            assert(tree.storage_nodes()==nodes);
        }
        auto before=tree.storage_nodes();
        auto v=tree.splice(0,0,0,n);
        assert(tree.storage_nodes()==before && tree.fold(v,0,n)==tree.fold(0,0,n));
    }
    const std::vector<Matrix> empty;
    Tree zero(empty,id,mul,map,compose);
    assert(zero.fold(0,0,0)==id);
    bool invalid=false;
    try {zero.fold(2,0,0);} catch(const std::out_of_range&) {invalid=true;}
    assert(invalid);
    invalid=false;
    try {zero.apply(0,0,1,{id,id});} catch(const std::out_of_range&) {invalid=true;}
    assert(invalid);
}
