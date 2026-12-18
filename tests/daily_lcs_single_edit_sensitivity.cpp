#include "../daily/string/LcsSingleEditSensitivity.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using Id=std::size_t;
using V=std::uint32_t;

static V lcs(std::string_view a,std::string_view b) {
    std::vector<V> row(b.size()+1);
    for (auto i=a.size();i-- >0;) {
        V diagonal=0;
        for (auto j=b.size();j-- >0;) {
            const auto old=row[j];
            if (a[i]==b[j]) row[j]=diagonal+1;
            else row[j]=std::max(row[j],row[j+1]);
            diagonal=old;
        }
    }
    return row.front();
}

static void verify(const std::string& a,const std::string& b,std::string_view candidates) {
    const LcsSingleEditSensitivity index(a,b);
    assert(index.baseline()==lcs(a,b) && index.source_size()==a.size());
    for (Id i=0;i<=a.size();++i) {
        for (const auto c:candidates) {
            auto edited=a;
            edited.insert(i,1,c);
            assert(index.after_insert(i,static_cast<unsigned char>(c))==lcs(edited,b));
        }
        if (i==a.size()) break;
        auto erased=a;
        erased.erase(i,1);
        assert(index.after_erase(i)==lcs(erased,b));
        for (const auto c:candidates) {
            auto edited=a;
            edited[i]=c;
            assert(index.after_replace(i,static_cast<unsigned char>(c))==lcs(edited,b));
        }
    }
}

int main() {
    verify("","",{});
    verify("","abc","abc");
    verify("abc","","abcd");
    verify("ac","abc","abc");
    for (unsigned u=1;u<32;++u) {
        std::string a;
        for (auto x=u;x>1;x>>=1) a.push_back('a'+(x&1));
        for (unsigned v=1;v<32;++v) {
            std::string b;
            for (auto x=v;x>1;x>>=1) b.push_back('a'+(x&1));
            verify(a,b,"abc");
        }
    }
    std::mt19937 rng(67274);
    for (int t=0;t<3700;++t) {
        const auto c=[&]() {return t%4==0 ? char(rng()%256) : char('a'+rng()%5);};
        std::string a(rng()%20,'a'),b(rng()%20,'a'),test(5,'a');
        for (auto& x:a) x=c();
        for (auto& x:b) x=c();
        for (auto& x:test) x=c();
        verify(a,b,test);
    }
    std::string all;
    for (int x=0;x<256;++x) all.push_back(static_cast<char>(x));
    auto reverse=all;
    std::reverse(reverse.begin(),reverse.end());
    verify(reverse.substr(0,11),all,std::string("\0\xff\xef",3));
    const LcsSingleEditSensitivity index("aaaa",all);
    bool threw=false;
    try { (void)index.after_replace(4,'a'); } catch (const std::out_of_range&) { threw=true; }
    assert(threw);
    threw=false;
    try { (void)index.after_insert(5,'a'); } catch (const std::out_of_range&) { threw=true; }
    assert(threw);

    const LcsSingleEditSensitivity long_text(std::string(1400,'a'),std::string(1500,'a'));
    assert(long_text.baseline()==1400 && long_text.after_insert(1400,'a')==1401);
    assert(long_text.after_erase(1337)==1399 && long_text.after_replace(728,'b')==1399);
}
