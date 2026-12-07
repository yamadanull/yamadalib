#include "../../template/template.hpp"
#include "../../data-structure/union-find.hpp"

void yamada::solve()
{
	vc<tuple<ll,ll,ll>>wuv;
	IN(N,BIND(X,Y)=~PR(LL,LL)[N]);
	auto Xord=Iota(0,N)|Sorted<<[&](auto i,auto j){return X[i]<X[j];};
	auto Yord=Iota(0,N)|Sorted<<[&](auto i,auto j){return Y[i]<Y[j];};
	each(i,j,Xord|Adjacent<2>){
		wuv.eb(X[j]-X[i],i,j);
	}
	each(i,j,Yord|Adjacent<2>){
		wuv.eb(Y[j]-Y[i],i,j);
	}
	Sort(wuv);
	UnionFind uf(N);
	out=wuv|Sum<<[&](auto w,auto u,auto v)->ll{
		return uf.unite(u,v)?w:0;
	};
}
