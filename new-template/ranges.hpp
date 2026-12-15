namespace yamada {
namespace yamadaAdaptorImpl {

template <class F = identity>
struct t_All : ranges::range_adaptor_closure<t_All<F>> {
	F f;
	constexpr t_All() requires default_initializable<F> = default;
	constexpr explicit t_All(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::all_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_All<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Any : ranges::range_adaptor_closure<t_Any<F>> {
	F f;
	constexpr t_Any() requires default_initializable<F> = default;
	constexpr explicit t_Any(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::any_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Any<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_BinarySearch : ranges::range_adaptor_closure<t_BinarySearch<T>> {
	T x;
	explicit t_BinarySearch(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::binary_search(forward<R>(r), x); }
};

template <class F = identity>
struct t_BSearch : ranges::range_adaptor_closure<t_BSearch<F>> {
	F f;
	constexpr t_BSearch() requires default_initializable<F> = default;
	constexpr explicit t_BSearch(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::partition_point(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return !invoke(f, forward<decltype(t)>(t));
			else return !apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_BSearch<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_Contains : ranges::range_adaptor_closure<t_Contains<T>> {
	T x;
	explicit t_Contains(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::contains(forward<R>(r), x); }
};

template <class T>
struct t_Count : ranges::range_adaptor_closure<t_Count<T>> {
	T x;
	explicit t_Count(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::count(forward<R>(r), x); }
};

template <class F = identity>
struct t_CountIf : ranges::range_adaptor_closure<t_CountIf<F>> {
	F f;
	constexpr t_CountIf() requires default_initializable<F> = default;
	constexpr explicit t_CountIf(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::count_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_CountIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Each : ranges::range_adaptor_closure<t_Each<F>> {
	F f;
	constexpr t_Each() requires default_initializable<F> = default;
	constexpr explicit t_Each(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::for_each(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Each<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_Find : ranges::range_adaptor_closure<t_Find<T>> {
	T x;
	explicit t_Find(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find(forward<R>(r), x); }
};

template <class F = identity>
struct t_FindIf : ranges::range_adaptor_closure<t_FindIf<F>> {
	F f;
	constexpr t_FindIf() requires default_initializable<F> = default;
	constexpr explicit t_FindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_FindIf<decay_t<G>>(forward<G>(g)); }
};

struct t_IsSorted : ranges::range_adaptor_closure<t_IsSorted> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted(forward<R>(r)); }
};

struct t_IsSortedUntil : ranges::range_adaptor_closure<t_IsSortedUntil> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted_until(forward<R>(r)); }
};

struct t_Len : ranges::range_adaptor_closure<t_Len> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::size(forward<R>(r)); }
};

template <class F = identity>
struct t_Max : ranges::range_adaptor_closure<t_Max<F>> {
	F f;
	constexpr t_Max() requires default_initializable<F> = default;
	constexpr explicit t_Max(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::max(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Max<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct t_MaxElement : ranges::range_adaptor_closure<t_MaxElement<F>> {
	F f;
	constexpr t_MaxElement() requires default_initializable<F> = default;
	constexpr explicit t_MaxElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::max_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return t_MaxElement<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Min : ranges::range_adaptor_closure<t_Min<F>> {
	F f;
	constexpr t_Min() requires default_initializable<F> = default;
	constexpr explicit t_Min(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::min(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Min<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct t_MinElement : ranges::range_adaptor_closure<t_MinElement<F>> {
	F f;
	constexpr t_MinElement() requires default_initializable<F> = default;
	constexpr explicit t_MinElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::min_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return t_MinElement<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_rFind : ranges::range_adaptor_closure<t_rFind<T>> {
	T x;
	explicit t_rFind(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find_last(forward<R>(r), x); }
};

template <class F = identity>
struct t_rFindIf : ranges::range_adaptor_closure<t_rFindIf<F>> {
	F f;
	constexpr t_rFindIf() requires default_initializable<F> = default;
	constexpr explicit t_rFindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_last_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_rFindIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Sum : ranges::range_adaptor_closure<t_Sum<F>> {
	F f;
	constexpr t_Sum() requires default_initializable<F> = default;
	constexpr explicit t_Sum(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::fold_left(v, ranges::range_value_t<decltype(v)>{}, plus<>{});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Sum<decay_t<G>>(forward<G>(g)); }
};

} // namespace yamadaAdaptorImpl

template <class T> auto BinarySearch(T x) { return yamadaAdaptorImpl::t_BinarySearch(x); }
template <class T> auto Contains(T x) { return yamadaAdaptorImpl::t_Contains(x); }
template <class T> auto Count(T x) { return yamadaAdaptorImpl::t_Count(x); }
template <class T> auto Find(T x) { return yamadaAdaptorImpl::t_Find(x); }
template <class T> auto rFind(T x) { return yamadaAdaptorImpl::t_rFind(x); }
inline constexpr yamadaAdaptorImpl::t_All All{};
inline constexpr yamadaAdaptorImpl::t_Any Any{};
inline constexpr yamadaAdaptorImpl::t_BSearch BSearch{};
inline constexpr yamadaAdaptorImpl::t_CountIf CountIf{};
inline constexpr yamadaAdaptorImpl::t_Each Each{};
inline constexpr yamadaAdaptorImpl::t_FindIf FindIf{};
inline constexpr yamadaAdaptorImpl::t_IsSorted IsSorted{};
inline constexpr yamadaAdaptorImpl::t_IsSortedUntil IsSortedUntil{};
inline constexpr yamadaAdaptorImpl::t_Len Len{};
inline constexpr yamadaAdaptorImpl::t_Max Max{};
inline constexpr yamadaAdaptorImpl::t_MaxElement MaxElement{};
inline constexpr yamadaAdaptorImpl::t_Min Min{};
inline constexpr yamadaAdaptorImpl::t_MinElement MinElement{};
inline constexpr yamadaAdaptorImpl::t_rFindIf rFindIf{};
inline constexpr yamadaAdaptorImpl::t_Sum Sum{};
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
