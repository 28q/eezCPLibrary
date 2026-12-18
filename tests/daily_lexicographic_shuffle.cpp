#include "../daily/string/LexicographicShuffle.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;

static std::string oracle(const std::vector<std::string_view>& w) {
    std::vector<std::size_t> stride(w.size());
    std::size_t states=1;
    for(std::size_t i=0;i<w.size();++i) {
        stride[i]=states;
        states*=w[i].size()+1;
    }
    std::vector<std::string> dp(states);
    for(std::size_t s=states-1;s-->0;) {
        bool first=true;
        for(std::size_t i=0;i<w.size();++i) {
            const auto p=s/stride[i]%(w[i].size()+1);
            if(p==w[i].size()) continue;
            auto candidate=w[i][p]+dp[s+stride[i]];
            if(first||candidate<dp[s]) { dp[s]=std::move(candidate); first=false; }
        }
    }
    return dp[0];
}

static void check(const std::vector<std::string_view>& w) {
    const auto ans=lexicographic_shuffle(w,true);
    assert(ans.text==oracle(w));
    assert(ans.source.size()==ans.text.size());
    std::vector<std::size_t> next(w.size());
    for(std::size_t i=0;i<ans.text.size();++i) {
        std::size_t s=ans.source[i];
        assert(s<w.size() && next[s]<w[s].size() && w[s][next[s]++]==ans.text[i]);
    }
    for(std::size_t i=0;i<w.size();++i) assert(next[i]==w[i].size());
}

int main() {
    assert(lexicographic_shuffle(std::array<std::string_view,2>{"JACK","DANIEL"}).text=="DAJACKNIEL");
    assert(lexicographic_shuffle(std::array<std::string_view,2>{"ABACABA","ABACABA"}).text=="AABABACABACABA");
    assert(lexicographic_shuffle(std::array<std::string_view,2>{"ACA","BCF"}).text=="ABCACF");
    const auto eq=lexicographic_shuffle(std::array<std::string_view,4>{"A","","A","A"},true);
    assert((eq.source==std::vector<std::size_t>{0,2,3}));
    check({});
    check({"","",""});
    std::vector<std::string> binary;
    for(unsigned mask=1;mask<16;++mask) {
        std::string s;
        for(unsigned x=mask;x>1;x>>=1) s.push_back((x&1)?'b':'a');
        binary.push_back(s);
    }
    for(const auto& a:binary) for(const auto& b:binary) for(const auto& c:binary)
        check({a,b,c});
    std::mt19937 rng(144072);
    constexpr std::array<unsigned char,6> symbols={0,1,33,127,128,255};
    for(int k=0;k<11000;++k) {
        std::array<std::string,5> pool;
        std::vector<std::string_view> w;
        const unsigned n=rng()%6;
        for(unsigned i=0;i<n;++i) {
            const unsigned len=rng()%5;
            for(unsigned j=0;j<len;++j) pool[i].push_back(static_cast<char>(symbols[rng()%symbols.size()]));
            w.push_back(pool[i]);
        }
        check(w);
    }
    const std::string same(48000,'c');
    const std::array<std::string_view,3> long_inputs{same,same,same};
    const auto large=lexicographic_shuffle(long_inputs);
    assert(large.text==std::string(144000,'c') && large.source.empty());
}
