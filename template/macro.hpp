#define OVERLOAD3(a, b, c, d, ...) d
#define OVERLOAD4(a, b, c, d, e, ...) e
#define OVERLOAD5(a, b, c, d, e, f, ...) f
#define OVERLOAD6(a, b, c, d, e, f, g, ...) g
#define OVERLOAD7(a, b, c, d, e, f, g, h, ...) h

#define FORE1(x, v) for (auto&& x : v)
#define FORE2(x, y, v) for (auto&& [x, y] : v)
#define FORE3(x, y, z, v) for (auto&& [x, y, z] : v)
#define FORE4(x, y, z, u, v) for (auto&& [x, y, z, u] : v)
#define FORE5(x, y, z, t, u, v) for (auto&& [x, y, z, t, u] : v)
#define FORE6(x, y, z, s, t, u, v) for (auto&& [x, y, z, s, t, u] : v)
#define each(...) OVERLOAD7(__VA_ARGS__, FORE6, FORE5, FORE4, FORE3, FORE2, FORE1)(__VA_ARGS__)

#define MAP1(x) Map << [&](auto x)
#define MAP2(x, y) Map << [&](auto x, auto y)
#define MAP3(x, y, z) Map << [&](auto x, auto y, auto z)
#define MAP4(x, y, z, u) Map << [&](auto x, auto y, auto z, auto u)
#define MAP5(x, y, z, u, v) Map << [&](auto x, auto y, auto z, auto u, auto v)
#define MAP6(x, y, z, u, v, w) Map << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAP(...) OVERLOAD6(__VA_ARGS__, MAP6, MAP5, MAP4, MAP3, MAP2, MAP1)(__VA_ARGS__)

#define EH1(x) Each << [&](auto x)
#define EH2(x, y) Each << [&](auto x, auto y)
#define EH3(x, y, z) Each << [&](auto x, auto y, auto z)
#define EH4(x, y, z, u) Each << [&](auto x, auto y, auto z, auto u)
#define EH5(x, y, z, u, v) Each << [&](auto x, auto y, auto z, auto u, auto v)
#define EH6(x, y, z, u, v, w) Each << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define EH(...) OVERLOAD6(__VA_ARGS__, EH6, EH5, EH4, EH3, EH2, EH1)(__VA_ARGS__)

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
