#include "../fast/data-structure/BitSegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <random>
#include <string>
#include <string_view>
#include <vector>

struct Word {
    std::string s;
    Word()=delete;
    explicit Word(std::string a):s(std::move(a)){}
};
Word cat(const Word& x,const Word& y){return Word(x.s+y.s);}
Word empty(){return Word("");}
constexpr unsigned P=998244353;
struct Affine {unsigned a,b; bool operator==(const Affine&)const=default;};
Affine concat(Affine f,Affine g){
    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};
}
Affine one(){return {1,0};}
using W=eez::fast::BitSegmentTree<Word,cat,empty>;
using A=eez::fast::BitSegmentTree<Affine,concat,one>;

int main(){
    std::mt19937 rng(20261218);
    W zero;assert(zero.prod(0,0).s.empty());
    auto ok=[](const Word& x){return x.s.empty();};
    assert(zero.max_right(0,ok)==0&&zero.min_left(0,ok)==0);
    try{ W bad(-1); assert(false); }catch(const std::length_error&){}
    try{ W bad((1<<29)+1); assert(false); }catch(const std::length_error&){}
    for(int n : {0,1,2,3,7,8,9,15,16,17,31,32,33,63,64,65,257,511,512,513,1023,1024,1025}){
        for(int rep=0;rep<14;++rep){
            std::string s(n,'a');
            std::vector<Word> v;
            std::vector<Affine> a;
            for(char& x:s){
                x='a'+rng()%4;v.emplace_back(std::string(1,x));
                a.push_back({static_cast<unsigned>(rng()%P),static_cast<unsigned>(rng()%P)});
            }
            W t(v);A u(a);
            for(int k=0;k<500;++k){
                unsigned l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);
                if(n&&k%4==0){
                    unsigned i=rng()%n;
                    s[i]='a'+rng()%4;t.set(i,Word(std::string(1,s[i])));
                    a[i]={k%16?static_cast<unsigned>(rng()%P):0u,static_cast<unsigned>(rng()%P)};
                    u.set(i,a[i]);assert(t.get(i).s[0]==s[i]&&u.get(i)==a[i]);
                }
                assert(t.all_prod().s==s&&t.prod(l,r).s==s.substr(l,r-l));
                auto f=u.prod(l,r);
                for(unsigned arg:{0u,1u,73u}){
                    unsigned y=arg;
                    for(unsigned i=l;i<r;++i)y=(1ull*a[i].a*y+a[i].b)%P;
                    assert((1ull*f.a*arg+f.b)%P==y);
                }
                const unsigned len=1+rng()%13;
                std::string p=s.substr(l,len),q=s.substr(r-std::min<unsigned>(r,len),std::min<unsigned>(r,len));
                if(!p.empty()&&k%3==0)p[rng()%p.size()]='z';
                if(!q.empty()&&k%3==0)q[rng()%q.size()]='z';
                const auto pr=[&](const Word& z){return p.starts_with(z.s);};
                const auto pl=[&](const Word& z){return q.ends_with(z.s);};
                unsigned x=l,y=r;
                while(x<static_cast<unsigned>(n)&&x-l<p.size()&&s[x]==p[x-l])++x;
                while(y&&r-y<q.size()&&s[y-1]==q[q.size()-1-(r-y)])--y;
                assert(t.max_right(l,pr)==static_cast<int>(x));
                assert(t.min_left(r,pl)==static_cast<int>(y));
            }
        }
    }
}
