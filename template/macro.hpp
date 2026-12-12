#define OVERLOAD3(a, b, c, d, ...) d
#define OVERLOAD4(a, b, c, d, e, ...) e
#define OVERLOAD5(a, b, c, d, e, f, ...) f
#define OVERLOAD6(a, b, c, d, e, f, g, ...) g
#define OVERLOAD7(a, b, c, d, e, f, g, h, ...) h

#define ALL1(x) All << [&](auto x)
#define ALL2(x, y) All << [&](auto x, auto y)
#define ALL3(x, y, z) All << [&](auto x, auto y, auto z)
#define ALL4(x, y, z, u) All << [&](auto x, auto y, auto z, auto u)
#define ALL5(x, y, z, u, v) All << [&](auto x, auto y, auto z, auto u, auto v)
#define ALL6(x, y, z, u, v, w) All << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define ALL(...) OVERLOAD6(__VA_ARGS__, ALL6, ALL5, ALL4, ALL3, ALL2, ALL1)(__VA_ARGS__)

#define ANY1(x) Any << [&](auto x)
#define ANY2(x, y) Any << [&](auto x, auto y)
#define ANY3(x, y, z) Any << [&](auto x, auto y, auto z)
#define ANY4(x, y, z, u) Any << [&](auto x, auto y, auto z, auto u)
#define ANY5(x, y, z, u, v) Any << [&](auto x, auto y, auto z, auto u, auto v)
#define ANY6(x, y, z, u, v, w) Any << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define ANY(...) OVERLOAD6(__VA_ARGS__, ANY6, ANY5, ANY4, ANY3, ANY2, ANY1)(__VA_ARGS__)

#define COUNT1(x) CountIf << [&](auto x)
#define COUNT2(x, y) CountIf << [&](auto x, auto y)
#define COUNT3(x, y, z) CountIf << [&](auto x, auto y, auto z)
#define COUNT4(x, y, z, u) CountIf << [&](auto x, auto y, auto z, auto u)
#define COUNT5(x, y, z, u, v) CountIf << [&](auto x, auto y, auto z, auto u, auto v)
#define COUNT6(x, y, z, u, v, w) CountIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define COUNT(...) OVERLOAD6(__VA_ARGS__, COUNT6, COUNT5, COUNT4, COUNT3, COUNT2, COUNT1)(__VA_ARGS__)

#define DROP1(x) DropWhile << [&](auto x)
#define DROP2(x, y) DropWhile << [&](auto x, auto y)
#define DROP3(x, y, z) DropWhile << [&](auto x, auto y, auto z)
#define DROP4(x, y, z, u) DropWhile << [&](auto x, auto y, auto z, auto u)
#define DROP5(x, y, z, u, v) DropWhile << [&](auto x, auto y, auto z, auto u, auto v)
#define DROP6(x, y, z, u, v, w) DropWhile << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define DROP(...) OVERLOAD6(__VA_ARGS__, DROP6, DROP5, DROP4, DROP3, DROP2, DROP1)(__VA_ARGS__)

#define EACH1(x) Each << [&](auto x)
#define EACH2(x, y) Each << [&](auto x, auto y)
#define EACH3(x, y, z) Each << [&](auto x, auto y, auto z)
#define EACH4(x, y, z, u) Each << [&](auto x, auto y, auto z, auto u)
#define EACH5(x, y, z, u, v) Each << [&](auto x, auto y, auto z, auto u, auto v)
#define EACH6(x, y, z, u, v, w) Each << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define EACH(...) OVERLOAD6(__VA_ARGS__, EACH6, EACH5, EACH4, EACH3, EACH2, EACH1)(__VA_ARGS__)

#define FILTER1(x) Filter << [&](auto x)
#define FILTER2(x, y) Filter << [&](auto x, auto y)
#define FILTER3(x, y, z) Filter << [&](auto x, auto y, auto z)
#define FILTER4(x, y, z, u) Filter << [&](auto x, auto y, auto z, auto u)
#define FILTER5(x, y, z, u, v) Filter << [&](auto x, auto y, auto z, auto u, auto v)
#define FILTER6(x, y, z, u, v, w) Filter << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define FILTER(...) OVERLOAD6(__VA_ARGS__, FILTER6, FILTER5, FILTER4, FILTER3, FILTER2, FILTER1)(__VA_ARGS__)

#define INDEX1(x) IndexIf << [&](auto x)
#define INDEX2(x, y) IndexIf << [&](auto x, auto y)
#define INDEX3(x, y, z) IndexIf << [&](auto x, auto y, auto z)
#define INDEX4(x, y, z, u) IndexIf << [&](auto x, auto y, auto z, auto u)
#define INDEX5(x, y, z, u, v) IndexIf << [&](auto x, auto y, auto z, auto u, auto v)
#define INDEX6(x, y, z, u, v, w) IndexIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define INDEX(...) OVERLOAD6(__VA_ARGS__, INDEX6, INDEX5, INDEX4, INDEX3, INDEX2, INDEX1)(__VA_ARGS__)

#define MAP1(x) Map << [&](auto x)
#define MAP2(x, y) Map << [&](auto x, auto y)
#define MAP3(x, y, z) Map << [&](auto x, auto y, auto z)
#define MAP4(x, y, z, u) Map << [&](auto x, auto y, auto z, auto u)
#define MAP5(x, y, z, u, v) Map << [&](auto x, auto y, auto z, auto u, auto v)
#define MAP6(x, y, z, u, v, w) Map << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAP(...) OVERLOAD6(__VA_ARGS__, MAP6, MAP5, MAP4, MAP3, MAP2, MAP1)(__VA_ARGS__)

#define MAX1(x) Max << [&](auto x)
#define MAX2(x, y) Max << [&](auto x, auto y)
#define MAX3(x, y, z) Max << [&](auto x, auto y, auto z)
#define MAX4(x, y, z, u) Max << [&](auto x, auto y, auto z, auto u)
#define MAX5(x, y, z, u, v) Max << [&](auto x, auto y, auto z, auto u, auto v)
#define MAX6(x, y, z, u, v, w) Max << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAX(...) OVERLOAD6(__VA_ARGS__, MAX6, MAX5, MAX4, MAX3, MAX2, MAX1)(__VA_ARGS__)

#define MAXID1(x) MaxIndex << [&](auto x)
#define MAXID2(x, y) MaxIndex << [&](auto x, auto y)
#define MAXID3(x, y, z) MaxIndex << [&](auto x, auto y, auto z)
#define MAXID4(x, y, z, u) MaxIndex << [&](auto x, auto y, auto z, auto u)
#define MAXID5(x, y, z, u, v) MaxIndex << [&](auto x, auto y, auto z, auto u, auto v)
#define MAXID6(x, y, z, u, v, w) MaxIndex << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAXID(...) OVERLOAD6(__VA_ARGS__, MAXID6, MAXID5, MAXID4, MAXID3, MAXID2, MAXID1)(__VA_ARGS__)

#define MIN1(x) Min << [&](auto x)
#define MIN2(x, y) Min << [&](auto x, auto y)
#define MIN3(x, y, z) Min << [&](auto x, auto y, auto z)
#define MIN4(x, y, z, u) Min << [&](auto x, auto y, auto z, auto u)
#define MIN5(x, y, z, u, v) Min << [&](auto x, auto y, auto z, auto u, auto v)
#define MIN6(x, y, z, u, v, w) Min << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MIN(...) OVERLOAD6(__VA_ARGS__, MIN6, MIN5, MIN4, MIN3, MIN2, MIN1)(__VA_ARGS__)

#define MINID1(x) MinIndex << [&](auto x)
#define MINID2(x, y) MinIndex << [&](auto x, auto y)
#define MINID3(x, y, z) MinIndex << [&](auto x, auto y, auto z)
#define MINID4(x, y, z, u) MinIndex << [&](auto x, auto y, auto z, auto u)
#define MINID5(x, y, z, u, v) MinIndex << [&](auto x, auto y, auto z, auto u, auto v)
#define MINID6(x, y, z, u, v, w) MinIndex << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MINID(...) OVERLOAD6(__VA_ARGS__, MINID6, MINID5, MINID4, MINID3, MINID2, MINID1)(__VA_ARGS__)

#define RINDEX1(x) rIndexIf << [&](auto x)
#define RINDEX2(x, y) rIndexIf << [&](auto x, auto y)
#define RINDEX3(x, y, z) rIndexIf << [&](auto x, auto y, auto z)
#define RINDEX4(x, y, z, u) rIndexIf << [&](auto x, auto y, auto z, auto u)
#define RINDEX5(x, y, z, u, v) rIndexIf << [&](auto x, auto y, auto z, auto u, auto v)
#define RINDEX6(x, y, z, u, v, w) rIndexIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define RINDEX(...) OVERLOAD6(__VA_ARGS__, RINDEX6, RINDEX5, RINDEX4, RINDEX3, RINDEX2, RINDEX1)(__VA_ARGS__)

#define SORTED(a, b) Sorted << [&](auto a, auto b)

#define SUM1(x) Sum << [&](auto x)
#define SUM2(x, y) Sum << [&](auto x, auto y)
#define SUM3(x, y, z) Sum << [&](auto x, auto y, auto z)
#define SUM4(x, y, z, u) Sum << [&](auto x, auto y, auto z, auto u)
#define SUM5(x, y, z, u, v) Sum << [&](auto x, auto y, auto z, auto u, auto v)
#define SUM6(x, y, z, u, v, w) Sum << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define SUM(...) OVERLOAD6(__VA_ARGS__, SUM6, SUM5, SUM4, SUM3, SUM2, SUM1)(__VA_ARGS__)

#define TAKE1(x) TakeWhile << [&](auto x)
#define TAKE2(x, y) TakeWhile << [&](auto x, auto y)
#define TAKE3(x, y, z) TakeWhile << [&](auto x, auto y, auto z)
#define TAKE4(x, y, z, u) TakeWhile << [&](auto x, auto y, auto z, auto u)
#define TAKE5(x, y, z, u, v) TakeWhile << [&](auto x, auto y, auto z, auto u, auto v)
#define TAKE6(x, y, z, u, v, w) TakeWhile << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define TAKE(...) OVERLOAD6(__VA_ARGS__, TAKE6, TAKE5, TAKE4, TAKE3, TAKE2, TAKE1)(__VA_ARGS__)

#define FORE1(x, v) for (auto&& x : v)
#define FORE2(x, y, v) for (auto&& [x, y] : v)
#define FORE3(x, y, z, v) for (auto&& [x, y, z] : v)
#define FORE4(x, y, z, u, v) for (auto&& [x, y, z, u] : v)
#define FORE5(x, y, z, t, u, v) for (auto&& [x, y, z, t, u] : v)
#define FORE6(x, y, z, s, t, u, v) for (auto&& [x, y, z, s, t, u] : v)
#define each(...) OVERLOAD7(__VA_ARGS__, FORE6, FORE5, FORE4, FORE3, FORE2, FORE1)(__VA_ARGS__)

#define FOR1(a) for (long long _ = 0; _ < (long long)(a); ++_)
#define FOR2(i, a) for (long long i = 0; i < (long long)(a); ++i)
#define FOR3(i, a, b) for (long long i = a; i < (long long)(b); ++i)
#define FOR4(i, a, b, c) for (long long i = a; i < (long long)(b); i += c)
#define rep(...) OVERLOAD4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)

#define FOR_R1(a) for (long long i = (long long)(a)-1; i >= 0LL; --i)
#define FOR_R2(i, a) for (long long i = (long long)(a)-1; i >= 0LL; --i)
#define FOR_R3(i, a, b) for (long long i = (long long)(b)-1; i >= (long long)(a); --i)
#define repr(...) OVERLOAD3(__VA_ARGS__, FOR_R3, FOR_R2, FOR_R1)(__VA_ARGS__)

#define eb emplace_back
#define pb push_back
#define fi first
#define se second

#define VV(type, name, h, ...) \
	vector<vector<type>> name(h, vector<type>(__VA_ARGS__))
#define VVV(type, name, h, w, ...) \
	vector<vector<vector<type>>> name( \
			h, vector<vector<type>>(w, vector<type>(__VA_ARGS__)))
#define VVVV(type, name, a, b, c, ...) \
	vector<vector<vector<vector<type>>>> name( \
			a, vector<vector<vector<type>>>( \
				b, vector<vector<type>>(c, vector<type>(__VA_ARGS__))))

#define DIE(...) do { yamada::out(__VA_ARGS__); return; } while (0)
