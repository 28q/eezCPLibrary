---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  - icon: ':warning:'
    path: daily/string/SubstringDocumentFrequency.hpp
    title: "\u90E8\u5206\u6587\u5B57\u5217\u3092\u542B\u3080\u6587\u66F8\u6570\u306E\
      \u7167\u4F1A"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/SubstringDocumentFrequency.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubstringDocumentFrequency.hpp.html\n\
    #line 2 \"daily/data-structure/WaveletMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct Level {\n        std::vector<std::size_t>\
    \ zeros;\n        std::size_t split;\n    };\n    std::vector<T> values_;\n  \
    \  std::vector<Level> levels_;\n    std::size_t n_;\n\n    std::size_t id(const\
    \ T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n\n    void validate(std::size_t l, std::size_t\
    \ r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n        (void)r;\n\
    \    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>& a) : values_(a),\
    \ n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n       \
    \ values_.erase(std::unique(values_.begin(), values_.end(),\n                \
    \                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),\n\
    \                      values_.end());\n        if (values_.size() <= 1) return;\n\
    \        std::vector<std::size_t> ids(n_), next(n_);\n        for (std::size_t\
    \ i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit = std::bit_width(values_.size()\
    \ - 1); bit-- > 0;) {\n            std::vector<std::size_t> z(n_ + 1);\n     \
    \       for (std::size_t i = 0; i < n_; ++i)\n                z[i + 1] = z[i]\
    \ + (((ids[i] >> bit) & 1) == 0);\n            const auto split = z.back();\n\
    \            std::size_t lo = 0, hi = split;\n            for (auto x : ids) next[((x\
    \ >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n            levels_.push_back({std::move(z),\
    \ split});\n        }\n    }\n\n    std::size_t size() const noexcept { return\
    \ n_; }\n\n    T kth(std::size_t l, std::size_t r, std::size_t k) const {\n  \
    \      validate(l, r);\n        assert(k < r - l);\n        std::size_t code =\
    \ 0;\n        for (const auto& [z, split] : levels_) {\n            const auto\
    \ zl = z[l], zr = z[r], count = zr - zl;\n            code <<= 1;\n          \
    \  if (k < count) {\n                l = zl;\n                r = zr;\n      \
    \      } else {\n                k -= count;\n                code |= 1;\n   \
    \             l = split + (l - zl);\n                r = split + (r - zr);\n \
    \           }\n        }\n        return values_[code];\n    }\n\nprivate:\n \
    \   std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const\
    \ {\n        if (bound >= values_.size()) return r - l;\n        std::size_t answer\
    \ = 0, bit = levels_.size();\n        for (const auto& [z, split] : levels_) {\n\
    \            const auto zl = z[l], zr = z[r];\n            if ((bound >> --bit)\
    \ & 1) {\n                answer += zr - zl;\n                l = split + (l -\
    \ zl);\n                r = split + (r - zr);\n            } else {\n        \
    \        l = zl;\n                r = zr;\n            }\n        }\n        return\
    \ answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        return less_id(l, r,\
    \ id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t r, const\
    \ T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n    \
    \    if (b == values_.size() || x < values_[b]) return 0;\n        return less_id(l,\
    \ r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t l,\
    \ std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/SuffixIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\n\
    #line 6 \"daily/string/SuffixIndex.hpp\"\n#include <concepts>\n#line 8 \"daily/string/SuffixIndex.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <string_view>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 14 \"daily/string/SubstringDocumentFrequency.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SubstringDocumentFrequency {\n    std::size_t\
    \ documents_,longest_=0;\n    std::vector<std::uint16_t> text_;\n    std::vector<int>\
    \ sa_;\n    std::optional<WaveletMatrix<int>> previous_;\n\n    int compare(std::size_t\
    \ start,std::string_view p) const {\n        for (unsigned char c:p) {\n     \
    \       if (start==text_.size()) return -1;\n            const auto x=text_[start++];\n\
    \            const auto y=unsigned(c)+1;\n            if (x!=y) return x<y?-1:1;\n\
    \        }\n        return 0;\n    }\n\npublic:\n    struct Counts { std::size_t\
    \ documents,occurrences; };\n\n    explicit SubstringDocumentFrequency(std::span<const\
    \ std::string_view> documents)\n        : documents_(documents.size()) {\n   \
    \     constexpr auto bound=std::size_t(std::numeric_limits<int>::max());\n   \
    \     std::size_t n=0;\n        for (auto s:documents) {\n            if (s.size()>=bound-1-n)\
    \ throw std::length_error(\"document corpus too large\");\n            n+=s.size()+1;\n\
    \            longest_=std::max(longest_,s.size());\n        }\n        std::vector<int>\
    \ owner;\n        text_.reserve(n); owner.reserve(n);\n        for (std::size_t\
    \ i=0;i<documents.size();++i) {\n            for (unsigned char c:documents[i])\
    \ {\n                text_.push_back(unsigned(c)+1);\n                owner.push_back(int(i));\n\
    \            }\n            text_.push_back(0); owner.push_back(-1);\n       \
    \ }\n        {\n            const SuffixIndex index{std::span(text_)};\n     \
    \       sa_.assign(index.suffix_array().begin(),index.suffix_array().end());\n\
    \        }\n        std::vector<int> prev(n,int(n));\n        std::vector<int>\
    \ last(documents_,0);\n        for (std::size_t j=0;j<n;++j) {\n            const\
    \ auto id=owner[sa_[j]];\n            if (id<0) continue;\n            prev[j]=last[id];\n\
    \            last[id]=int(j+1);\n        }\n        previous_.emplace(prev);\n\
    \    }\n    Counts query(std::string_view pattern) const {\n        if (pattern.empty())\
    \ return {documents_,text_.size()};\n        if (pattern.size()>longest_) return\
    \ {0,0};\n        const auto low=std::partition_point(sa_.begin(),sa_.end(),[&](int\
    \ i) {\n            return compare(i,pattern)<0;\n        });\n        const auto\
    \ high=std::partition_point(low,sa_.end(),[&](int i) {\n            return compare(i,pattern)<=0;\n\
    \        });\n        const auto l=std::size_t(low-sa_.begin()),r=std::size_t(high-sa_.begin());\n\
    \        return {previous_->count_less(l,r,int(l+1)),r-l};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 3 \"tests/daily_substring_document_frequency.cpp\"\
    \n#include <random>\n#include <string>\n#line 7 \"tests/daily_substring_document_frequency.cpp\"\
    \nusing namespace eez::daily;\nvoid check(const SubstringDocumentFrequency& index,std::span<const\
    \ std::string_view> corpus,std::string_view p) {\n    std::size_t docs=0,occ=0;\n\
    \    for (auto d:corpus) {\n        if (p.empty()) { ++docs; occ+=d.size()+1;\
    \ continue; }\n        bool hit=false;\n        for (auto a=d.find(p);a!=std::string_view::npos;a=d.find(p,a+1))\
    \ {\n            ++occ; hit=true;\n        }\n        docs+=hit;\n    }\n    const\
    \ auto r=index.query(p);\n    assert(r.documents==docs && r.occurrences==occ);\n\
    }\nint main() {\n    std::mt19937 rng(61443);\n    const unsigned char alphabet[]={0,5,7,128,255};\n\
    \    for (int t=0;t<3000;++t) {\n        std::vector<std::string> input(rng()%12);\n\
    \        for (auto& s:input) {\n            s.resize(rng()%25);\n            for\
    \ (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);\n            if (&s!=input.data()\
    \ && rng()%5==0) s=input[0];\n        }\n        std::vector<std::string_view>\
    \ corpus(input.begin(),input.end());\n        const SubstringDocumentFrequency\
    \ index(corpus);\n        for (int q=0;q<35;++q) {\n            if (!corpus.empty()\
    \ && q%2==0) {\n                auto s=corpus[rng()%corpus.size()];\n        \
    \        check(index,corpus,s.substr(rng()%(s.size()+1),rng()%8));\n         \
    \   } else {\n                std::string p(rng()%8,'\\0');\n                for\
    \ (auto& c:p) c=static_cast<char>(alphabet[rng()%5]);\n                check(index,corpus,p);\n\
    \            }\n        }\n    }\n    std::string bytes(256,'\\0');\n    for (int\
    \ i=0;i<256;++i) bytes[i]=static_cast<char>(i);\n    const std::vector<std::string_view>\
    \ explicit_corpus={bytes,bytes,\"ab\",\"cd\",\"\",\"x\",std::string_view(\"\\\
    0\",1)};\n    const SubstringDocumentFrequency explicit_index(explicit_corpus);\n\
    \    for (std::size_t i=0;i<256;++i) check(explicit_index,explicit_corpus,std::string_view(bytes).substr(i,3));\n\
    \    check(explicit_index,explicit_corpus,\"bc\");\n    check(explicit_index,explicit_corpus,\"\
    \");\n    check(explicit_index,explicit_corpus,std::string_view(\"\\0\",1));\n\
    \    const std::string word(120,'x');\n    const std::vector<std::string_view>\
    \ big(2400,word);\n    const SubstringDocumentFrequency rich(big);\n    const\
    \ auto r=rich.query(std::string(100,'x'));\n    assert(r.documents==2400 && r.occurrences==2400*21);\n\
    }\n"
  code: "#include \"../daily/string/SubstringDocumentFrequency.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    using namespace eez::daily;\nvoid check(const SubstringDocumentFrequency& index,std::span<const\
    \ std::string_view> corpus,std::string_view p) {\n    std::size_t docs=0,occ=0;\n\
    \    for (auto d:corpus) {\n        if (p.empty()) { ++docs; occ+=d.size()+1;\
    \ continue; }\n        bool hit=false;\n        for (auto a=d.find(p);a!=std::string_view::npos;a=d.find(p,a+1))\
    \ {\n            ++occ; hit=true;\n        }\n        docs+=hit;\n    }\n    const\
    \ auto r=index.query(p);\n    assert(r.documents==docs && r.occurrences==occ);\n\
    }\nint main() {\n    std::mt19937 rng(61443);\n    const unsigned char alphabet[]={0,5,7,128,255};\n\
    \    for (int t=0;t<3000;++t) {\n        std::vector<std::string> input(rng()%12);\n\
    \        for (auto& s:input) {\n            s.resize(rng()%25);\n            for\
    \ (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);\n            if (&s!=input.data()\
    \ && rng()%5==0) s=input[0];\n        }\n        std::vector<std::string_view>\
    \ corpus(input.begin(),input.end());\n        const SubstringDocumentFrequency\
    \ index(corpus);\n        for (int q=0;q<35;++q) {\n            if (!corpus.empty()\
    \ && q%2==0) {\n                auto s=corpus[rng()%corpus.size()];\n        \
    \        check(index,corpus,s.substr(rng()%(s.size()+1),rng()%8));\n         \
    \   } else {\n                std::string p(rng()%8,'\\0');\n                for\
    \ (auto& c:p) c=static_cast<char>(alphabet[rng()%5]);\n                check(index,corpus,p);\n\
    \            }\n        }\n    }\n    std::string bytes(256,'\\0');\n    for (int\
    \ i=0;i<256;++i) bytes[i]=static_cast<char>(i);\n    const std::vector<std::string_view>\
    \ explicit_corpus={bytes,bytes,\"ab\",\"cd\",\"\",\"x\",std::string_view(\"\\\
    0\",1)};\n    const SubstringDocumentFrequency explicit_index(explicit_corpus);\n\
    \    for (std::size_t i=0;i<256;++i) check(explicit_index,explicit_corpus,std::string_view(bytes).substr(i,3));\n\
    \    check(explicit_index,explicit_corpus,\"bc\");\n    check(explicit_index,explicit_corpus,\"\
    \");\n    check(explicit_index,explicit_corpus,std::string_view(\"\\0\",1));\n\
    \    const std::string word(120,'x');\n    const std::vector<std::string_view>\
    \ big(2400,word);\n    const SubstringDocumentFrequency rich(big);\n    const\
    \ auto r=rich.query(std::string(100,'x'));\n    assert(r.documents==2400 && r.occurrences==2400*21);\n\
    }\n"
  dependsOn:
  - daily/string/SubstringDocumentFrequency.hpp
  - daily/data-structure/WaveletMatrix.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_substring_document_frequency.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_substring_document_frequency.cpp
layout: document
redirect_from:
- /library/tests/daily_substring_document_frequency.cpp
- /library/tests/daily_substring_document_frequency.cpp.html
title: tests/daily_substring_document_frequency.cpp
---
