namespace yamada {
namespace yamadaAdaptorImpl {

template <class F = identity>
struct _All : ranges::range_adaptor_closure<_All<F>> {
	F f;
	constexpr _All() requires default_initializable<F> = default;
	constexpr explicit _All(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::all_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _All<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Any : ranges::range_adaptor_closure<_Any<F>> {
	F f;
	constexpr _Any() requires default_initializable<F> = default;
	constexpr explicit _Any(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::any_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Any<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _BinarySearch : ranges::range_adaptor_closure<_BinarySearch<T>> {
	T x;
	explicit _BinarySearch(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::binary_search(forward<R>(r), x); }
};

template <class F = identity>
struct _BSearch : ranges::range_adaptor_closure<_BSearch<F>> {
	F f;
	constexpr _BSearch() requires default_initializable<F> = default;
	constexpr explicit _BSearch(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::partition_point(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return !invoke(f, forward<decltype(t)>(t));
			else return !apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _BSearch<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _Contains : ranges::range_adaptor_closure<_Contains<T>> {
	T x;
	explicit _Contains(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::contains(forward<R>(r), x); }
};

template <class T>
struct _Count : ranges::range_adaptor_closure<_Count<T>> {
	T x;
	explicit _Count(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::count(forward<R>(r), x); }
};

template <class F = identity>
struct _CountIf : ranges::range_adaptor_closure<_CountIf<F>> {
	F f;
	constexpr _CountIf() requires default_initializable<F> = default;
	constexpr explicit _CountIf(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::count_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _CountIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Each : ranges::range_adaptor_closure<_Each<F>> {
	F f;
	constexpr _Each() requires default_initializable<F> = default;
	constexpr explicit _Each(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::for_each(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Each<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _Find : ranges::range_adaptor_closure<_Find<T>> {
	T x;
	explicit _Find(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find(forward<R>(r), x); }
};

template <class F = identity>
struct _FindIf : ranges::range_adaptor_closure<_FindIf<F>> {
	F f;
	constexpr _FindIf() requires default_initializable<F> = default;
	constexpr explicit _FindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _FindIf<decay_t<G>>(forward<G>(g)); }
};

struct _IsSorted : ranges::range_adaptor_closure<_IsSorted> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted(forward<R>(r)); }
};

struct _IsSortedUntil : ranges::range_adaptor_closure<_IsSortedUntil> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted_until(forward<R>(r)); }
};

struct _Len : ranges::range_adaptor_closure<_Len> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::size(forward<R>(r)); }
};

template <class F = identity>
struct _Max : ranges::range_adaptor_closure<_Max<F>> {
	F f;
	constexpr _Max() requires default_initializable<F> = default;
	constexpr explicit _Max(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::max(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return _Max<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct _MaxElement : ranges::range_adaptor_closure<_MaxElement<F>> {
	F f;
	constexpr _MaxElement() requires default_initializable<F> = default;
	constexpr explicit _MaxElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::max_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return _MaxElement<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Min : ranges::range_adaptor_closure<_Min<F>> {
	F f;
	constexpr _Min() requires default_initializable<F> = default;
	constexpr explicit _Min(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::min(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return _Min<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct _MinElement : ranges::range_adaptor_closure<_MinElement<F>> {
	F f;
	constexpr _MinElement() requires default_initializable<F> = default;
	constexpr explicit _MinElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::min_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return _MinElement<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _rFind : ranges::range_adaptor_closure<_rFind<T>> {
	T x;
	explicit _rFind(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find_last(forward<R>(r), x); }
};

template <class F = identity>
struct _rFindIf : ranges::range_adaptor_closure<_rFindIf<F>> {
	F f;
	constexpr _rFindIf() requires default_initializable<F> = default;
	constexpr explicit _rFindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_last_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _rFindIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Sum : ranges::range_adaptor_closure<_Sum<F>> {
	F f;
	constexpr _Sum() requires default_initializable<F> = default;
	constexpr explicit _Sum(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::fold_left(v, ranges::range_value_t<decltype(v)>{}, plus<>{});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Sum<decay_t<G>>(forward<G>(g)); }
};

} // namespace yamadaAdaptorImpl

template <class T> auto BinarySearch(T x) { return yamadaAdaptorImpl::_BinarySearch(x); }
template <class T> auto Contains(T x) { return yamadaAdaptorImpl::_Contains(x); }
template <class T> auto Count(T x) { return yamadaAdaptorImpl::_Count(x); }
template <class T> auto Find(T x) { return yamadaAdaptorImpl::_Find(x); }
template <class T> auto rFind(T x) { return yamadaAdaptorImpl::_rFind(x); }
inline constexpr yamadaAdaptorImpl::_All All{};
inline constexpr yamadaAdaptorImpl::_Any Any{};
inline constexpr yamadaAdaptorImpl::_BSearch BSearch{};
inline constexpr yamadaAdaptorImpl::_CountIf CountIf{};
inline constexpr yamadaAdaptorImpl::_Each Each{};
inline constexpr yamadaAdaptorImpl::_FindIf FindIf{};
inline constexpr yamadaAdaptorImpl::_IsSorted IsSorted{};
inline constexpr yamadaAdaptorImpl::_IsSortedUntil IsSortedUntil{};
inline constexpr yamadaAdaptorImpl::_Len Len{};
inline constexpr yamadaAdaptorImpl::_Max Max{};
inline constexpr yamadaAdaptorImpl::_MaxElement MaxElement{};
inline constexpr yamadaAdaptorImpl::_Min Min{};
inline constexpr yamadaAdaptorImpl::_MinElement MinElement{};
inline constexpr yamadaAdaptorImpl::_rFindIf rFindIf{};
inline constexpr yamadaAdaptorImpl::_Sum Sum{};
constexpr auto Ofs(const int K = 1) { return views::transform(bind(plus(), placeholders::_1, K)); }

constexpr auto Fill = ranges::fill;
constexpr auto Rotate = ranges::rotate;
constexpr auto Reverse = ranges::reverse;
constexpr auto Sort = ranges::sort;

constexpr auto rtov = ranges::to<vector>();
constexpr auto rtos = ranges::to<string>();

constexpr auto Fold = ranges::fold_left;
constexpr auto rFold = ranges::fold_right;

} // namespace yamada
