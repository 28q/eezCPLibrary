#include "../daily/string/SuffixIndex.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <string>

using eez::daily::SuffixIndex;

template<class I> static void check(const SuffixIndex& s,std::span<const I> a,bool desc) {
    auto cmp=[&](I x,I y){return desc?x>y:x<y;};
    int n=int(a.size());
    assert(s.size()==n && int(s.suffix_array().size())==n);
    assert(int(s.adjacent_lcp().size())==std::max(0,n-1));
    std::vector<int> order(n);
    std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int i,int j){
        return std::lexicographical_compare(a.begin()+i,a.end(),a.begin()+j,a.end(),cmp);
    });
    for(int k=0;k<n;++k) {
        assert(s.suffix_array()[k]==order[k]);
        assert(s.rank(order[k])==k && s.inverse_ranks()[order[k]]==k);
    }
    assert(s.rank(n)==-1);
    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {
        int k=0;
        while(x+k<n && y+k<n && a[x+k]==a[y+k]) ++k;
        assert(s.lce(x,y)==k);
    }
    for(int k=0;k+1<n;++k)
        assert(s.adjacent_lcp()[k]==s.lce(order[k],order[k+1]));
    std::mt19937 rng(unsigned(417521+n));
    for(int i=0;i<1600;++i) {
        int l=rng()%(n+1),r=rng()%(n+1),a0=rng()%(n+1),b=rng()%(n+1);
        if(l>r) std::swap(l,r);
        if(a0>b) std::swap(a0,b);
        int expected=int(std::lexicographical_compare(a.begin()+a0,a.begin()+b,a.begin()+l,a.begin()+r,cmp))
                    -int(std::lexicographical_compare(a.begin()+l,a.begin()+r,a.begin()+a0,a.begin()+b,cmp));
        assert(s.compare(l,r,a0,b)==expected);
    }
}
int main() {
    std::mt19937_64 rng(420117);
    for(int t=0;t<510;++t) {
        int n=t<140?t:int(rng()%79);
        std::vector<long long> signed_values(n);
        std::vector<unsigned long long> wide(n);
        std::vector<unsigned char> bytes(n);
        std::string text(n,'\0');
        for(int i=0;i<n;++i) {
            auto x=rng()%8;
            signed_values[i]=x==0?LLONG_MIN:x==1?LLONG_MAX:static_cast<long long>(x)-5;
            wide[i]=x==0?ULLONG_MAX:x==1?0:static_cast<unsigned long long>(x)<<61;
            bytes[i]=t%3?static_cast<unsigned char>(rng()) : static_cast<unsigned char>(32*x);
            text[i]=char(bytes[i]);
        }
        for(bool desc:{false,true}) {
            SuffixIndex a(std::span<const long long>(signed_values),desc);
            SuffixIndex b(std::span<unsigned long long>(wide),desc);
            SuffixIndex c(std::string_view(text.data(),text.size()),desc);
            check(a,std::span<const long long>(signed_values),desc);
            check(b,std::span<const unsigned long long>(wide),desc);
            check(c,std::span<const unsigned char>(bytes),desc);
        }
    }
    for(int n:{63,64,65,127,128,129,257,500000}) {
        std::string s(n,'\xff');
        SuffixIndex x(s,true);
        for(int k=0;k<n;++k) {
            assert(x.suffix_array()[k]==n-1-k);
            assert(x.lce(k,k/3)==n-k);
        }
    }
    {
        std::string text(24000,'a'),tile(513,'a');
        for(char& c:tile) c=char('a'+rng()%6);
        for(std::size_t i=0;i<text.size();++i)
            text[i]=i%1013==0?'z':tile[i%tile.size()];
        SuffixIndex s(text);
        for(int q=0;q<24000;++q) {
            int n=int(text.size()),a=rng()%n;
            int b=q%2?int(rng()%n):(a+513*int(rng()%40))%n;
            int l=0;
            while(a+l<n && b+l<n && text[a+l]==text[b+l]) ++l;
            assert(s.lce(a,b)==l);
        }
    }
    std::vector<int> up(80000);
    std::iota(up.begin(),up.end(),0);
    SuffixIndex monotone{std::span<int>(up)};
    SuffixIndex descending(std::span<int>(up),true);
    assert(monotone.rank(0)==0 && descending.rank(up.size()-1)==0);
    bool threw=false;
    try { monotone.compare(3,2,2,3); } catch(const std::out_of_range&) { threw=true; }
    assert(threw);
}
