namespace yamada {
namespace yamadaAdaptorImpl {

struct _ChunkBy {
	template <class F>
	auto operator<<(F&& f) const { return views::chunk_by(f); }
};

struct _DropWhile {
	template<class F>
	auto operator<<(F&& f) const {
		return views::drop_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct _Filter {
	template<class F>
	auto operator<<(F&& f) const {
		return views::filter([f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct _Map {
	template<class F>
	auto operator<<(F&& f) const {
		return views::transform([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct _Slice : ranges::range_adaptor_closure<_Slice> {
	long long a, b;
	explicit _Slice(long long a, long long b) : a(a), b(b) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return forward<R>(r) | views::take(b) | views::drop(a); }
};

template <class F = ranges::less>
struct _Sorted : ranges::range_adaptor_closure<_Sorted<F>> {
	F f;
	constexpr _Sorted() requires default_initializable<F> = default;
	constexpr explicit _Sorted(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans, f);
		return ans;
	}
	template <class G>
	auto operator<<(G&& g) const { return _Sorted<decay_t<G>>(forward<G>(g)); }
};

struct _TakeWhile{
	template<class F>
	auto operator<<(F&& f) const {
		return views::take_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct _Uniqued : ranges::range_adaptor_closure<_Uniqued> {
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans);
		ans.erase(ranges::unique(ans).begin(), ans.end());
		return ans;
	}
};

} // namespace adaptorImpl
auto Slice(long long x, long long y) { return yamadaAdaptorImpl::_Slice(x, y); }

inline constexpr yamadaAdaptorImpl::_ChunkBy ChunkBy{};
inline constexpr yamadaAdaptorImpl::_DropWhile DropWhile{};
inline constexpr yamadaAdaptorImpl::_Filter Filter{};
inline constexpr yamadaAdaptorImpl::_Map Map{};
inline constexpr yamadaAdaptorImpl::_Sorted Sorted{};
inline constexpr yamadaAdaptorImpl::_TakeWhile TakeWhile{};
inline constexpr yamadaAdaptorImpl::_Uniqued Uniqued{};

template <int K>
constexpr auto Adjacent = views::adjacent<K>;
constexpr auto Chunk = views::chunk;
constexpr auto Drop = views::drop;
constexpr auto Enumerate = views::enumerate;
constexpr auto Iota = views::iota;
constexpr auto Join = views::join;
constexpr auto Product = views::cartesian_product;
constexpr auto Reversed = views::reverse;
constexpr auto RLE = views::chunk_by(ranges::equal_to{});
constexpr auto Slide = views::slide;
constexpr auto Stride = views::stride;
constexpr auto Take = views::take;
constexpr auto Zip = views::zip;

} // namespace yamada
