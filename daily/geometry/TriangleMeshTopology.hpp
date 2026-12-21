#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleMeshTopology.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleMeshTopology.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct TriangleMeshTopology {
    static constexpr std::size_t none=std::numeric_limits<std::size_t>::max();
    struct Edge {std::size_t first,second,face0,face1;};
    std::vector<Edge> edges;
    std::vector<std::array<std::size_t,3>> face_neighbors;
    std::vector<std::vector<std::size_t>> boundary_loops;
};

// Connectivity of a consistently oriented triangular 2-manifold (coordinates not used).
inline TriangleMeshTopology triangle_mesh_topology(
    std::size_t vertices,std::span<const std::array<std::size_t,3>> faces) {
    using Id=std::size_t;
    constexpr Id none=TriangleMeshTopology::none;
    if(faces.size()>none/3)throw std::length_error("triangle mesh too large");
    const Id corners=3*faces.size();
    struct Side{Id u,v,f,k;};
    std::vector<Side> sides;
    sides.reserve(corners);
    std::vector<std::array<Id,3>> sorted_faces;
    sorted_faces.reserve(faces.size());
    for(Id i=0;i<faces.size();++i){
        auto p=faces[i];
        std::sort(p.begin(),p.end());
        if(p[2]>=vertices||p[0]==p[1]||p[1]==p[2])throw std::invalid_argument("invalid triangle");
        sorted_faces.push_back(p);
        for(Id k=0;k<3;++k){
            const auto u=faces[i][k],v=faces[i][(k+1)%3];
            sides.push_back({std::min(u,v),std::max(u,v),i,k});
        }
    }
    std::sort(sorted_faces.begin(),sorted_faces.end());
    if(std::adjacent_find(sorted_faces.begin(),sorted_faces.end())!=sorted_faces.end())
        throw std::invalid_argument("duplicate triangle");
    std::sort(sides.begin(),sides.end(),[](auto a,auto b){
        return std::tie(a.u,a.v,a.f,a.k)<std::tie(b.u,b.v,b.f,b.k);
    });
    std::vector<Id> parent(corners),rank(corners);
    std::iota(parent.begin(),parent.end(),Id(0));
    const auto find=[&](Id x){
        while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}
        return x;
    };
    const auto join=[&](Id a,Id b){
        a=find(a);b=find(b);
        if(a==b)return;
        if(rank[a]<rank[b])std::swap(a,b);
        parent[b]=a;
        if(rank[a]==rank[b])++rank[a];
    };
    TriangleMeshTopology out;
    out.face_neighbors.assign(faces.size(),{none,none,none});
    std::vector<Id> next(vertices,none);
    for(Id i=0;i<sides.size();){
        Id j=i+1;
        while(j<sides.size()&&sides[j].u==sides[i].u&&sides[j].v==sides[i].v)++j;
        auto a=sides[i];
        if(j-i>2)throw std::invalid_argument("nonmanifold edge");
        if(j-i==2){
            auto b=sides[i+1];
            if(faces[a.f][a.k]==faces[b.f][b.k])throw std::invalid_argument("inconsistent face orientation");
            out.edges.push_back({a.u,a.v,a.f,b.f});
            out.face_neighbors[a.f][a.k]=b.f;out.face_neighbors[b.f][b.k]=a.f;
            join(3*a.f+a.k,3*b.f+(b.k+1)%3);
            join(3*a.f+(a.k+1)%3,3*b.f+b.k);
        }else{
            auto v=faces[a.f][a.k],w=faces[a.f][(a.k+1)%3];
            if(next[v]!=none)throw std::invalid_argument("nonmanifold boundary vertex");
            next[v]=w;
            out.edges.push_back({a.u,a.v,a.f,none});
        }
        i=j;
    }
    std::vector<Id> first(vertices,none);
    for(Id f=0;f<faces.size();++f)for(Id k=0;k<3;++k){
        auto v=faces[f][k], component=find(3*f+k);
        if(first[v]==none)first[v]=component;
        else if(first[v]!=component)throw std::invalid_argument("disconnected vertex fan");
    }
    for(Id i=0;i<vertices;++i)if(next[i]!=none){
        auto& ring=out.boundary_loops.emplace_back();
        auto j=i;
        do{
            auto k=next[j];
            if(k==none)throw std::invalid_argument("open mesh boundary");
            ring.push_back(j);
            next[j]=none;
            j=k;
        }while(j!=i);
    }
    return out;
}

} // namespace eez::daily
