#include "../../template/template.hpp"
#include "../../flow/project-selection-problem.hpp"

void yamada::solve()
{
	IN(H,W,A,B,R=LL*W*H,X=LL*(W-2)*(H-2));
	ProjectSelection<ll> g(H*W);
	auto idx=[&](ll i,ll j){return i*W+j;};
	rep(i,H)rep(j,W){
		ll f=0;
		ll t=-R[i][j];
		if(i+j&1)swap(f,t);
		g.add_single_cost(idx(i,j),f,t);
	}
	rep(i,H-1)rep(j,W){
		g.add_profit00(idx(i,j),idx(i+1,j),B);
		g.add_profit11(idx(i,j),idx(i+1,j),B);
	}
	rep(i,H)rep(j,W-1){
		g.add_profit00(idx(i,j),idx(i,j+1),A);
		g.add_profit11(idx(i,j),idx(i,j+1),A);
	}
	vl DI{0,0,1,2,2};
	vl DJ{0,2,1,0,2};
	rep(i,H-2)rep(j,W-2){
		vc<int> st;
		each(di,dj,Zip(DI,DJ)){
			ll I=i+di;
			ll J=j+dj;
			st.eb(idx(I,J));
		}
		if(i+j&1)g.add_profit_all0(st,X[i][j]);
		else g.add_profit_all1(st,X[i][j]);
	}
	out=-g.solve();
	auto fn=g.reconstruct();
	rep(i,H){
		out=range(W)|MAP(j){return fn[idx(i,j)]^i&1^j&1?'R':'G';}|rtos;
	}
}
