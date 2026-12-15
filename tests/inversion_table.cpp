#include "../fast/data-structure/InversionTable.hpp"
#include <array>
#include <cassert>
#include <random>

struct M {
    std::array<int,4> a;
    M(int x=0):a{x,0,0,x}{}
    explicit M(std::array<int,4> f):a(f){}
    M operator+(M b) const {
        M c;
        for(int j=0;j<4;++j)c.a[j]=(a[j]+b.a[j])%13;
        return c;
    }
    M operator-(M b) const {
        M c;
        for(int j=0;j<4;++j)c.a[j]=(a[j]+13-b.a[j])%13;
        return c;
    }
    M operator*(M b) const {
        M c;
        for(int i=0;i<2;++i)for(int j=0;j<2;++j)
            c.a[i*2+j]=(a[i*2]*b.a[j]+a[i*2+1]*b.a[2+j])%13;
        return c;
    }
    bool operator==(const M&) const=default;
};
int main(){
    std::mt19937 gen(6234);
    auto random=[&] {
        std::array<int,4> a{};
        for(int& x:a)x=gen()%13;
        return M(a);
    };
    for(int t=0;t<1300;++t) {
        int n=gen()%40;
        std::vector<int> key(n);
        std::vector<M> left(n),right(n);
        for(int i=0;i<n;++i) {
            key[i]=int(gen()%(1+t%51))-25;
            left[i]=random();
            right[i]=random();
        }
        auto less=[&](int a,int b){return t%2?a<b:a>b;};
        int B=t%7==0?INT_MAX:1+int(gen()%50);
        eez::fast::InversionTable<M> table(key,left,right,B,10000,less);
        for(int q=0;q<35;++q) {
            std::array<int,4> p;
            for(int& x:p)x=gen()%(n+1);
            std::sort(p.begin(),p.end());
            auto [a,b,c,d]=p;
            M inv=0,cross=0;
            for(int i=a;i<d;++i)for(int j=i+1;j<d;++j)if(less(key[j],key[i])){
                M z=left[i]*right[j];
                inv=inv+z;
                if(i<b&&j>=c)cross=cross+z;
            }
            assert(table.query(a,d)==inv);
            assert(table.cross(a,b,c,d)==cross);
        }
    }
    using D=eez::fast::InversionTable<int>;
    std::vector<int> x{4,3,2,1},w(4,1);
    bool threw=false;
    try {D d(x,w,w,2,14);}catch(const std::length_error&){threw=true;}
    assert(threw);
    D d(x,w,w,2,15);
    assert(d.query(0,4)==6&&d.cross(0,2,2,4)==4);
    threw=false;
    try { d.cross(0,3,2,4); } catch(const std::out_of_range&){threw=true;}
    assert(threw);
    threw=false;
    try { D y(x,w,w,0); } catch(const std::invalid_argument&){threw=true;}
    assert(threw);
}
