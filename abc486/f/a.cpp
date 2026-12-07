#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	i128 N,K; in(N,K);
	vc<pair<i128,i128>>AB(N); in(AB);
	each(a,b,AB)a=-a;
	Sort(AB);

	// [操作回数、種類数]
	auto count=[&](i128 D)->pair<i128,i128>{
		vc<pair<i128,i128>> stk;
		i128 ans=0;
		i128 bns=0;
		rep(i,N){
			auto[a,b]=AB[i];
			i128 pos=a+1;
			while(!stk.empty()){
				i128 npos=stk.back().se;
				if(a-npos>D)break;
				if(b<pos-npos)break;
				ans+=(pos-npos)*(a-pos+1+a-npos)/2;
				b-=pos-npos;
				pos=stk.back().fi;
				stk.pop_back();
			}
			// 区間衝突の心配がなくなった
			if(pos>a-D && b>0){
				i128 npos=max(pos-b,a-D);
				ans+=(pos-npos)*(a-pos+1+a-npos)/2;
				b-=pos-npos;
				pos=npos;
			}
			bns+=AB[i].se-b;
			stk.eb(pos,a+1);
		}
		return{ans,bns};
	};
	auto check=[&](i128 D)->bool{
		return count(D).fi<=K;
	};
	i128 D=bsearch<i128>(0,infLL,check);
	auto[ans,bns]=count(D);
	err(D,ans,bns);
	bns+=(K-ans)/(D+1);
	out(bns);
}
