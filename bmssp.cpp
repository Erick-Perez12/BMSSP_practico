#include "bmssp.h"
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <cassert>
#include <limits>
#include <iostream>

using ll = long long;
static const ll INF = BMSSP_INF;

class RadixHeap {
    using Key = unsigned long long;
    static inline int bsrll(Key x) {
        return x ? 63 - __builtin_clzll(x) : -1;
    }
    Key last;
    std::vector<std::vector<std::pair<Key,int>>> buckets;
    std::vector<Key> bucket_min;
public:
    RadixHeap(): last(0) {
        buckets.resize(65);
        bucket_min.assign(65, std::numeric_limits<Key>::max());
    }
    bool empty() const {
        for (auto &b : buckets) if (!b.empty()) return false;
        return true;
    }
    void push(Key key, int val) {
        Key diff = key ^ last;
        int idx = diff ? bsrll(diff)+1 : 0;
        buckets[idx].emplace_back(key,val);
        if (key < bucket_min[idx]) bucket_min[idx] = key;
    }
    std::pair<Key,int> pop() {
        int i=0;
        while(i<65 && buckets[i].empty()) i++;
        if(i==65) return {std::numeric_limits<Key>::max(),-1};
        if(i>0){
            Key new_last = std::numeric_limits<Key>::max();
            for(auto &p:buckets[i]) if(p.first<new_last) new_last=p.first;
            for(auto &p:buckets[i]){
                Key diff=p.first^new_last;
                int idx=diff?bsrll(diff)+1:0;
                buckets[idx].push_back(p);
                if(p.first<bucket_min[idx]) bucket_min[idx]=p.first;
            }
            buckets[i].clear();
            bucket_min[i]=std::numeric_limits<Key>::max();
            last=new_last;
            i=0;
            while(i<65 && buckets[i].empty()) i++;
        }
        auto p=buckets[0].back();
        buckets[0].pop_back();
        if(buckets[0].empty()) bucket_min[0]=std::numeric_limits<Key>::max();
        last=p.first;
        return p;
    }
};

static int compute_k(int n) {
    double L = std::max(2.0, std::log((double)std::max(2, n)));
    return std::max(1, (int)std::floor(std::pow(L, 1.0/3.0)));
}
static int compute_t(int n) {
    double L = std::max(2.0, std::log((double)std::max(2, n)));
    return std::max(1, (int)std::floor(std::pow(L, 2.0/3.0)));
}

static std::pair<ll,std::vector<int>> BaseCase(
    const Graph& G, std::vector<ll>& dist, ll B,
    const std::vector<int>& S, int k)
{
    assert(S.size()==1);
    int s=S[0];
    if(dist[s]>=B) return {B,{}};
    RadixHeap pq;
    pq.push((unsigned long long)dist[s],s);
    std::vector<int> seen;
    std::vector<char> vis(G.V,0);

    while(!pq.empty() && (int)seen.size()<k+1){
        auto [d,u]=pq.pop();
        if(d!=dist[u]||d>=B) continue;
        if(vis[u]) continue;
        vis[u]=1; seen.push_back(u);
        for(const auto&e:G.G[u]){
            ll cand=d+e.cost;
            if(cand<dist[e.node] && cand<B){
                dist[e.node]=cand;
                pq.push((unsigned long long)cand,e.node);
            }
        }
    }
    if((int)seen.size()<=k) return {B,seen};
    ll Bp=*std::max_element(seen.begin(),seen.end(),
        [&](int a,int b){return dist[a]<dist[b];});
    std::vector<int> U;
    for(int v:seen) if(dist[v]<dist[Bp]) U.push_back(v);
    return {dist[Bp],U};
}

static void FindPivots(
    const Graph& G, std::vector<ll>& dist, ll B,
    const std::vector<int>& S, int k,
    std::vector<int>& outP, std::vector<int>& outW)
{
    outP.clear(); outW.clear();
    std::vector<char> inW(G.V,0);
    std::vector<int> frontier=S;
    for(int s:S) inW[s]=1;
    for(int it=0;it<k;it++){
        std::vector<int> next;
        for(int u:frontier){
            if(dist[u]>=B) continue;
            for(const auto&e:G.G[u]){
                ll cand=dist[u]+e.cost;
                if(cand<dist[e.node] && cand<B){
                    dist[e.node]=cand;
                    if(!inW[e.node]){ inW[e.node]=1; next.push_back(e.node); }
                }
            }
        }
        if(next.empty()) break;
        frontier.swap(next);
    }
    for(int v=0;v<G.V;v++) if(inW[v]) outW.push_back(v);
    for(int s:S) if(inW[s]) outP.push_back(s);
}

static std::pair<ll,std::vector<int>> BMSSP_rec(
    const Graph& G,int l,ll B,const std::vector<int>& S,
    std::vector<ll>& dist,int k,int t)
{
    if(l<=0) return BaseCase(G,dist,B,S,k);
    std::vector<int> P,W;
    FindPivots(G,dist,B,S,k,P,W);
    RadixHeap pq;
    for(int x:P) if(dist[x]<B) pq.push(dist[x],x);
    std::vector<int> U_total;
    while(!pq.empty()){
        auto [key,u]=pq.pop();
        if(dist[u]!=key) continue;
        auto [Bpi,Ui]=BaseCase(G,dist,B,{u},k); 
        for(int v:Ui) U_total.push_back(v);
        for(int v:Ui){
            for(const auto&e:G.G[v]){
                ll cand=dist[v]+e.cost;
                if(cand<dist[e.node] && cand<B) {
                    dist[e.node]=cand;
                    pq.push(cand,e.node);
                }
            }
        }
    }
    return {B,U_total};
}

std::vector<ll> bmssp(const Graph& graph,int source){
    int n=graph.V;
    std::vector<ll> dist(n,INF);
    dist[source]=0;
    int k=compute_k(n);
    int t=compute_t(n);
    int l=std::max(1,(int)std::ceil(std::log2(std::max(2,n))));
    if(l>20) l=20;
    BMSSP_rec(graph,l,INF,{source},dist,k,t);

    RadixHeap pq;
    for(int i=0;i<n;i++) if(dist[i]<INF) pq.push(dist[i],i);
    std::vector<char> vis(n,0);
    while(!pq.empty()){
        auto [d,u]=pq.pop();
        if(d!=dist[u]) continue;
        if(vis[u]) continue;
        vis[u]=1;
        for(const auto&e:graph.G[u]){
            ll cand=d+e.cost;
            if(cand<dist[e.node]){
                dist[e.node]=cand;
                pq.push(cand,e.node);
            }
        }
    }
    return dist;
}
