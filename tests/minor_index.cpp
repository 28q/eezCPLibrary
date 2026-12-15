#include "../fast/linear-algebra/MinorIndex.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>

template<int P>
struct Field {
    int v;
    explicit Field(int a): v((a%P+P)%P) {}
    bool operator==(const Field&) const=default;
    Field operator+(Field x)const{return Field(v+x.v);}
    Field operator-(Field x)const{return Field(v-x.v);}
    Field operator*(Field x)const{return Field(v*x.v);}
    Field inv()const{
        assert(v);
        for(int z=1;z<P;++z)if(z*v%P==1)return Field(z);
        throw std::logic_error("not a field");
    }
};

template<int P>
void run(int seed){
    using F=Field<P>;
    using I=eez::fast::MinorIndex<F>;
    std::mt19937 rng(seed);
    for(int tc=0;tc<700;++tc) {
        int n=rng()%8, m=rng()%8;
        typename I::Matrix a(n,typename I::Row(m,F(0)));
        for(auto&r:a)for(auto&v:r)v=F(int(rng()%P));
        if(n>1 && tc%3==0)a.back()=a[0];
        I s(m,a);
        auto oracle=[&](std::vector<int> x,std::vector<int> y,
                        const std::vector<typename I::Edit>& e) {
            auto t=a;
            for(auto [i,j,c]:e)t[i][j]=t[i][j]+c;
            std::vector<int> r,c;
            for(int i=0;i<n;++i)if(!std::binary_search(x.begin(),x.end(),i))r.push_back(i);
            for(int j=0;j<m;++j)if(!std::binary_search(y.begin(),y.end(),j))c.push_back(j);
            int size=r.size();assert(r.size()==c.size());
            F z(0);
            std::vector<int> p(size);std::iota(p.begin(),p.end(),0);
            do {
                F val(1);int inv=0;
                for(int i=0;i<size;++i){
                    for(int j=0;j<i;++j)inv^=p[j]>p[i];
                    val=val*t[r[i]][c[p[i]]];
                }
                z=inv?z-val:z+val;
            }while(std::next_permutation(p.begin(),p.end()));
            return z;
        };
        if(n==m)for(int i=0;i<n;++i)for(int j=0;j<n;++j){
            auto expected=oracle({j},{i},{});
            assert(s.adjugate(i,j)==((i+j)%2?F(0)-expected:expected));
        }
        auto del=[&](int l,int count) {
            std::vector<int> v(l);std::iota(v.begin(),v.end(),0);
            std::shuffle(v.begin(),v.end(),rng);v.resize(count);
            std::sort(v.begin(),v.end());return v;
        };
        for(int q=0;q<9;++q) {
            int k=rng()%(std::min(n,m)+1);auto x=del(n,n-k),y=del(m,m-k);
            std::vector<typename I::Edit> e;
            if(n && m)for(int num=rng()%9;num--;)
                e.push_back({int(rng()%n),int(rng()%m),F(int(rng()%P))});
            assert(s.minor(x,y,e)==oracle(x,y,e));
        }
    }
}
int main(){
    run<2>(2236);run<5>(3163);run<101>(7243);
    using F=Field<5>;using I=eez::fast::MinorIndex<F>;
    I a(2,I::Matrix(2,I::Row(2,F(0))));
    assert(a.rank()==0 && a.minor({}, {})==F(0) && a.adjugate(1,1)==F(0));
    assert(a.minor({}, {},{{0,0,F(1)},{1,1,F(1)}})==F(1));
    assert(a.minor({0,1},{0,1},{{0,0,F(4)}})==F(1));
    assert(I(0,{}).minor({},{})==F(1));
    assert(I(3,{}).minor({},{0,1,2})==F(1));
    assert(I(1,{{F(0)}}).adjugate(0,0)==F(1));
    int bad=0;
    try { (void)a.minor({1,0},{0,1}); } catch(const std::invalid_argument&) {++bad;}
    try { (void)a.minor({0,0},{0,1}); } catch(const std::invalid_argument&) {++bad;}
    try { (void)a.minor({1},{}); } catch(const std::invalid_argument&) {++bad;}
    try { (void)I(3,{{F(1)}}); } catch(const std::invalid_argument&) {++bad;}
    try { (void)I(2,{}).adjugate(1,1); } catch(const std::invalid_argument&) {++bad;}
    try { (void)a.minor({}, {},{{2,1,F(2)}}); } catch(const std::out_of_range&) {++bad;}
    assert(bad==6);
}
