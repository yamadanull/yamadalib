#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,M,S=--LL,A=LL*N,UV=PR(--LL,--LL)[M]);
	vvp g(N);
	err("A");
	rep(ei,M){
		auto[u,v]=UV[ei];
		err(u,v);
		g[u].eb(ei,v);
		g[v].eb(ei,u);
	}
	err("A");
	vl dp(M,infLL);
	minpq<pl>q;
	each(ei,v,g[S]){
		q.emplace(1,ei);
		dp[ei]=1;
	}
	while(q.size()){
		auto[d,ei]=q.top(); q.pop();
		if(dp[ei]!=d)continue;
		auto[u,v]=UV[ei];
		rep(2){
			swap(u,v);
			each(ej,k,g[v]){
				ll add=A[k]-A[u]>A[u]-A[v];
				if(amin(dp[ej],d+add)){
					q.emplace(d+add,ej);
				}
			}
		}
	}
	vl ans(N,infLL);
	each(uv,d,Zip(UV,dp)){
		auto[u,v]=uv;
		amin(ans[u],d);
		amin(ans[v],d);
	}
	ans[S]=0;
	out=ans|MAP(d)->ll{return d<infLL?d:-1;}|rtov;
}
