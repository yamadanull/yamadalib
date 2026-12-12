#include "../../template/template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,K,A=LL*N);
	auto count=[&](ll x)->ll{ // x+1未満の区間
		auto B=mkrui(A|MAP(a){return a-x-1;}|rtov);
		sum_segtree<ll> cnt(N+1);
		ll ans=Iota(0,N+1)|SORTED(i,j){return B[i]!=B[j]?B[i]<B[j]:i<j;}|SUM(i){
			cnt.set(i,cnt[i]+1);
			return cnt(i+1,N+1);
		};
		err(x,ans);
		return ans;
	};
	out=bisect<ll>([&](ll x){return count(x)>=K;});
}
