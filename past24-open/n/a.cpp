#include "../../template/template.hpp"
#include "../../data-structure/union-find.hpp"

void yamada::solve()
{
	IN(N,M);
	// 現在のグルーピング -> 通り数、総和
	map<vc<int>,pl>mp;
	mp[vc<int>(M)]={1,0};
	vl DI{1,0};
	vl DJ{0,1};
	rep(N){
		map<vc<int>,pl>np;
		each(G,cs,mp){
			int n=G|Max;
			vvc<int>Ginv(n+1);
			rep(u,M)Ginv[G[u]].eb(u);
			rep(msk,1<<M){
				auto gbt=[&](ll i)->bool{ return i<M?msk>>i&1:G[i-M]; };
				UnionFind uf(M*2);
				each(us,Ginv)each(u,v,us|Adjacent<2>)uf.unite(u+M,v+M);
				rep(i,2)rep(j,M){
					ll u=i*M+j;
					if(!gbt(u))continue;
					each(di,dj,Zip(DI,DJ)){
						ll I=i+di;
						ll J=j+dj;
						if(I>=2||J>=M)continue;
						ll v=I*M+J;
						if(!gbt(v))continue;
						uf.unite(u,v);
					}
				}
				auto grs=uf.groups()|FILTER(gr){return gbt(gr[0])&&Min(gr)<M;}|rtov;
				each(gr,grs)Sort(gr);
				Sort(grs);

				vc<int>nv(M);
				rep(gi,len(grs))each(u,grs[gi])if(u<M)nv[u]=gi+1;
				vl fn(n,1); // 切り離されるか
				rep(i,M)if(!gbt(i)&&G[i])fn[G[i]-1]=0;

				auto[c,s]=cs;
				np[nv].fi+=c;
				np[nv].se+=c*Sum(fn)+s;
			}
		}
		mp=np;
	}
	out=mp|SUM(G,cs){
		auto[c,s]=cs;
		return s+Max(G)*c;
	};
}
