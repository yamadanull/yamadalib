#include "../../template/multitest-template.hpp"
#include "../../shortest-path/bfs01.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,M,S=--LL,A=LL*N);
	auto f=graph(N,M);
	WeightedGraph<ll> g(N);
	rep(u,N)each(v,f[u]){
		if(A[v]<=A[u])g[u].eb(v,1);
		if(A[u]<=A[v])g[v].eb(u,1);
	}
	rep(u,N){
		ll h=A[u];
		int n=len(f[u]);
		Sort(f[u],[&](auto v0,auto v1){return A[v0]<A[v1];});
		auto B=f[u]|MAP(v){return A[v];}|rtov;

		auto us1=Iota(len(g),len(g)+n)|rtov;
		g.resize(len(g)+n);
		auto us2=Iota(len(g),len(g)+n)|rtov;
		g.resize(len(g)+n);

		each(v0,v1,v2,Zip(f[u],us1,us2)){
			if(A[v0]>=h)g[v0].eb(v1,0);
			g[v2].eb(v0,0);
		}
		each(a,b,us2|Adjacent<2>)g[b].eb(a,0);
		rep(ei,n){
			ll ej=ub(B,B[ei]*2-h)-1;
			if(ej>=0)g[us1[ei]].eb(us2[ej],1);
		}
	}
	out=bfs01(g,S)|Take(N);
}
