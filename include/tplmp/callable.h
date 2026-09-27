#ifndef _TPLMP_CALLABLE
#define _TPLMP_CALLABLE

#include "type.h"
#include "tuple.h"

namespace tplmp
{
/**
 * @brief 函数包装
 */
template<typename _FuncTp>
struct callable
{
	_FuncTp _callable;

	__attribute__((always_inline)) inline callable(_FuncTp&& c) noexcept(noexcept(_FuncTp(forward<_FuncTp>(c)))) :
			_callable(forward<_FuncTp>(c))
	{
	}

	template<typename ..._ArgTypes>
	__attribute__((always_inline)) inline auto operator()(_ArgTypes&& ... args) const
			noexcept(noexcept(_callable(forward<_ArgTypes>(args)...)))
	-> decltype(_callable(forward<_ArgTypes>(args)...))
	{
		return _callable(forward<_ArgTypes>(args)...);
	}

	template<typename ..._ArgTypes>
	__attribute__((always_inline)) inline auto call(tuple<_ArgTypes&&...>& args) const
			noexcept(noexcept(_callable(forward<_ArgTypes>(args)...)))
	-> decltype(_callable(forward<_ArgTypes>(args)...))
	{
		return _callable(forward<_ArgTypes>(args)...);
	}
};

/**
 * @brief 占位符
 */
template<size_t _Index, typename _MappingFunc = void>
struct placeholder: public callable<_MappingFunc>
{
	static constexpr size_t index = _Index;
};

template<size_t _Index>
struct placeholder<_Index, void>
{
	static constexpr size_t index = _Index;

	template<typename _ArgTp>
	__attribute__((always_inline)) inline _ArgTp&& operator()(_ArgTp&& arg) const noexcept
	{
		return forward<_ArgTp>(arg);
	}

	static const placeholder<_Index> value;

	/**
	 * @brief 创建一个映射占位符
	 * @param m_func 参数映射，形式必须是_ArgTp(*)(_ArgTp)，传入占位符对应的call参数，返回映射后的最终参数
	 */
	template<typename _MappingFunc>
	__attribute__((always_inline)) inline placeholder<_Index, _MappingFunc> map(_MappingFunc&& m_func) noexcept
	{
		return placeholder<_Index, _MappingFunc>(forward<_MappingFunc>(m_func));
	}
};

template<size_t _Index>
const placeholder<_Index, void> placeholder<_Index, void>::value{};

/**
 * 返回值的占位符，由于只有一个返回值故取0
 */
using placeholder_ret = placeholder<0, void>;

template<typename _T>
struct __is_placeholder_impl
{
	static constexpr bool value = false;
};

template<size_t _Index, typename _MappingFunc>
struct __is_placeholder_impl<placeholder<_Index, _MappingFunc> >
{
	static constexpr bool value = true;
};

template<typename _T>
struct is_placeholder_t
{
	static constexpr bool value = __is_placeholder_impl<typename decay_type<_T>::type>::value;
};

template<typename _T>
constexpr bool is_placeholder(_T) noexcept
{
	return __is_placeholder_impl<typename decay_type<_T>::type>::value;
}

/**
 * 连续的默认占位符序列生成
 */
template<typename _IntTp, _IntTp _Start, _IntTp _Num>
struct placeholder_sequence
{
protected:
	template<typename _CurrentIter, typename _CollectedPack>
	struct append_iter_index_placeholder_op
	{
		typedef typename _CollectedPack::append<placeholder<_CurrentIter::type::value> >::type type;
	};

public:
	typedef typename forward_iterate<integer_iterator<_IntTp, _Start>, integer_iterator<_IntTp, _Start + _Num>, append_iter_index_placeholder_op, iterate_cond::always, type_pack<> >::type type;
};

//避免模板多次重复实例化
template<typename ..._BoundArgTypes>
struct __bound_args_callable_impl_base
{
public:
	typedef type_pack<_BoundArgTypes...> bound_arg_types;

protected:
	template<size_t _Index>
	struct __fetch_arg_bound_impl
	{
		template<typename ... _ForwardCallTypes>
		__attribute__((always_inline)) inline static typename _const<typename bound_arg_types::at<_Index>::type>::type&
		value(const tuple<_BoundArgTypes...>& bound_args, const tuple<_ForwardCallTypes...>& call_args) noexcept
		{
			return bound_args.template at<_Index>();
		}
	};

	template<size_t _Index>
	struct __fetch_arg_call_impl
	{
		//bound_types::template at<_Index>::type类型为placeholder<>
		template<typename ... _ForwardCallTypes>
		__attribute__((always_inline)) inline static typename type_pack<_ForwardCallTypes...>::at<
				decay_type<typename bound_arg_types::template at<_Index>::type>::type::index
		>::type
		value(const tuple<_BoundArgTypes...>& bound_args, const tuple<_ForwardCallTypes...>& call_args) noexcept
		{
			using placeholder_type = typename decay_type<typename bound_arg_types::template at<_Index>::type>::type;
			//是占位符则返回占位符索引对应的call_arg，并在映射后返回
			return bound_args.template at<_Index>()(
					call_args.template at<placeholder_type::index>()
					);
		}
	};

	template<size_t _Index>
	struct fetch_arg:
			public if_else<is_placeholder_t<typename bound_arg_types::at<_Index>::type>::value>
			::resolve_t<__fetch_arg_call_impl <_Index>, __fetch_arg_bound_impl <_Index> >::type
	{
	};
};

/**
 * @brief 绑定参数映射的函数
 */
template<typename _FuncTp, typename ..._BoundArgTypes>
struct __bound_args_callable_impl: public __bound_args_callable_impl_base<_BoundArgTypes...>
{
	//绑定的参数值，数量与原函数一致，参数类型要么与_FuncTp对应位置类型相同，要么必须是tplmp::placeholder<>
	tuple<_BoundArgTypes...> bound_args;

	__attribute__((always_inline)) inline __bound_args_callable_impl(_BoundArgTypes&& ...args) noexcept(noexcept(tuple<_BoundArgTypes...>(args...))) :
			bound_args(args...)
	{
	}

	//利用编译器对函数的类型自动推导从type_pack<>中提取_Indexes
	template<size_t ..._Indexes, typename ..._CallTypes>
	__attribute__((always_inline)) inline auto __call_impl(_FuncTp&& _callable, size_t_sequence<_Indexes ...>, _CallTypes&& ... call_args) const
			noexcept(
			noexcept(tuple<_CallTypes...>(forward<_CallTypes>(call_args)...)) &&
					noexcept(
							_callable(__bound_args_callable_impl_base<_BoundArgTypes...>::template fetch_arg<_Indexes>::template value(bound_args, decl<tuple<_CallTypes...> >::ref())...)
							)
			)
	-> decltype(
			_callable(__bound_args_callable_impl_base<_BoundArgTypes...>::template fetch_arg<_Indexes>
					::template value(bound_args, decl<tuple<_CallTypes...> >::ref())...
			)
	)
	{
		tuple<_CallTypes...> call_args_t(forward<_CallTypes>(call_args)...);
		//为每个_Indexes展开一个fetch_arg<>()调用并形成参数包
		return _callable(__bound_args_callable_impl_base<_BoundArgTypes...>::template fetch_arg<_Indexes>::template value(bound_args, call_args_t)...);
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline auto call(_FuncTp&& _callable, _CallTypes&& ... call_args) const
			noexcept(
			noexcept(__call_impl(forward<_FuncTp>(_callable), index_sequence_t<size_t, 0, sizeof...(_BoundArgTypes)>(), forward<_CallTypes>(call_args)...))
			)
	-> decltype(
			__call_impl(forward<_FuncTp>(_callable), index_sequence_t<size_t, 0, sizeof...(_BoundArgTypes)>(), forward<_CallTypes>(call_args)...)
	)
	{
		return __call_impl(forward<_FuncTp>(_callable), index_sequence_t<size_t, 0, sizeof...(_BoundArgTypes)>(), forward<_CallTypes>(call_args)...);
	}
};

/**
 * @brief 绑定返回值映射的函数
 */
template<typename _FuncTp, typename _BoundRetTp>
struct __bound_ret_callable_impl
{
	_BoundRetTp bound_ret;

	typedef _BoundRetTp ret_type;

	__attribute__((always_inline)) inline __bound_ret_callable_impl(_BoundRetTp&& ret) noexcept(noexcept(_BoundRetTp(forward<_BoundRetTp>(ret)))) :
			bound_ret(ret)
	{
	}

	template<typename _RetTp>
	__attribute__((always_inline)) inline _BoundRetTp _return(_RetTp&& ret) const noexcept
	{
		return bound_ret;
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline _BoundRetTp call(_FuncTp&& _callable, _CallTypes&& ... call_args) const
			noexcept(noexcept(_callable(forward<_CallTypes>(call_args)...)))
	{
		_callable(forward<_CallTypes>(call_args)...);
		return bound_ret;
	}
};

template<typename _FuncTp>
struct __bound_ret_callable_impl<_FuncTp, void>
{
	template<typename _RetTp>
	__attribute__((always_inline)) inline void _return(_RetTp&& ret) const noexcept
	{
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline void call(_FuncTp&& _callable, _CallTypes&& ... call_args) const
			noexcept(noexcept(_callable(forward<_CallTypes>(call_args)...)))
	{
		_callable(forward<_CallTypes>(call_args)...);
	}
};

template<typename _FuncTp, size_t _RetIndex, typename _RetMappingFunc>
struct __bound_ret_callable_impl<_FuncTp, placeholder<_RetIndex, _RetMappingFunc> >
{
	typedef placeholder<_RetIndex, _RetMappingFunc> placeholder_type;

	placeholder_type bound_ret;

	__attribute__((always_inline)) inline __bound_ret_callable_impl(const placeholder_type& ret_m) noexcept :
			bound_ret(ret_m)
	{
	}

	template<typename _RetTp>
	__attribute__((always_inline)) inline auto _return(_RetTp&& ret) const
			noexcept(noexcept(bound_ret(forward<_RetTp>(ret))))
	-> decltype(bound_ret(forward<_RetTp>(ret)))
	{
		return bound_ret(forward<_RetTp>(ret));
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline auto call(_FuncTp&& _callable, _CallTypes&& ... call_args) const
			noexcept(noexcept(_return(_callable(forward<_CallTypes>(call_args)...))))
	-> decltype(_return(_callable(forward<_CallTypes>(call_args)...)))
	{
		return _return(_callable(forward<_CallTypes>(call_args)...));
	}
};

// ----- 绑定固定返回值、参数映射的特化 -----
template<typename _FuncTp, typename _BoundRetTp, typename ..._BoundArgTypes>
struct bound_callable:
		public callable<_FuncTp>,
		public __bound_ret_callable_impl<_FuncTp, _BoundRetTp>,
		public if_else<sizeof...(_BoundArgTypes)>
		::resolve_t<
				__bound_args_callable_impl <_FuncTp, _BoundArgTypes...>,
				empty_t<>
		>::type
{
	typedef __bound_ret_callable_impl <_FuncTp, _BoundRetTp> ret_callable_base;
	typedef __bound_args_callable_impl <_FuncTp, _BoundArgTypes...> args_callable_base_impl;
	typedef typename if_else<sizeof...(_BoundArgTypes)>
	::resolve_t<
			args_callable_base_impl,
			empty_t<>
	>::type args_callable_base;

	static const size_t bound_args_num = sizeof...(_BoundArgTypes);
	static constexpr bool has_bound_args = bound_args_num;

	using callable<_FuncTp>::_callable;

	bound_callable(_FuncTp&& c, _BoundRetTp&& ret, _BoundArgTypes&& ...args)
			noexcept(noexcept(callable<_FuncTp>(forward<_FuncTp>(c))) &&
					noexcept(ret_callable_base(forward<_BoundRetTp>(ret))) &&
					noexcept(args_callable_base(forward<_BoundArgTypes>(args)...))
			) :
			callable<_FuncTp>(forward<_FuncTp>(c)),
					ret_callable_base(forward<_BoundRetTp>(ret)),
					args_callable_base(forward<_BoundArgTypes>(args)...)
	{
	}

	//bound_ret是可变的，因此函数不加const修饰符
	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline typename if_else<sizeof...(_CallTypes) <= bound_args_num && has_bound_args>::def<_BoundRetTp> operator()(_CallTypes&& ... call_args)
			noexcept(noexcept(args_callable_base_impl::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...)))
	{
		//参数包call_args是左值，直接展开所有值都变成左值，需要套一层forward函数将右值属性保留
		args_callable_base_impl::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...);
		return ret_callable_base::bound_ret;
	}

	//sizeof...(_CallTypes) >= bound_args_num实际上恒成立，但为了让if_else<>模板参数依赖于_CallTypes以强制编译器进行类型推导，故添加前置条件
	//如果直接写typename if_else<!has_bound_args>::def<_BoundRetTp>，由于has_bound_args是已知编译期常量无需推导，则def<>类型就是完全确定的无需推导，此时会引发编译硬错误而非SFINAE
	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline typename if_else<sizeof...(_CallTypes) >= bound_args_num && !has_bound_args>::def<_BoundRetTp> operator()(_CallTypes&& ... call_args)
			noexcept(noexcept(_callable(forward<_CallTypes>(call_args)...)))
	{
		_callable(forward<_CallTypes>(call_args)...);
		return ret_callable_base::bound_ret;
	}
};

// ----- 去除函数返回值、绑定参数映射的特化 -----
template<typename _FuncTp, typename ..._BoundArgTypes>
struct bound_callable<_FuncTp, void, _BoundArgTypes...> :
		public callable<_FuncTp>,
		public if_else<sizeof...(_BoundArgTypes)>
		::resolve_t<
				__bound_args_callable_impl <_FuncTp, _BoundArgTypes...>,
				empty_t<>
		>::type
{
	typedef typename if_else<sizeof...(_BoundArgTypes)>
	::resolve_t<
			__bound_args_callable_impl <_FuncTp, _BoundArgTypes...>,
			empty_t<>
	>::type args_callable_base;

	static const size_t bound_args_num = sizeof...(_BoundArgTypes);
	static constexpr bool has_bound_args = bound_args_num;

	using callable<_FuncTp>::_callable;

	bound_callable(_FuncTp&& c, _BoundArgTypes&& ...args)
			noexcept(
			noexcept(callable<_FuncTp>(forward<_FuncTp>(c))) &&
					noexcept(args_callable_base(forward<_BoundArgTypes>(args)...))
			) :
			callable<_FuncTp>(forward<_FuncTp>(c)),
					args_callable_base(forward<_BoundArgTypes>(args)...)
	{
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline typename if_else<sizeof...(_CallTypes) <= bound_args_num && has_bound_args>::def<void> operator()(_CallTypes&& ... call_args) const
			noexcept(noexcept(args_callable_base::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...)))
	{
		args_callable_base::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...);
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline typename if_else<sizeof...(_CallTypes) >= bound_args_num && !has_bound_args>::def<void> operator()(_CallTypes&& ... call_args) const
			noexcept(noexcept(_callable(forward<_CallTypes>(call_args)...)))
	{
		_callable(forward<_CallTypes>(call_args)...);
	}
};

// ----- 绑定返回值映射、参数映射的特化 -----
template<typename _FuncTp, size_t _Index, typename _MappingFunc, typename ..._BoundArgTypes>
struct bound_callable<_FuncTp, placeholder<_Index, _MappingFunc>, _BoundArgTypes...> :
		public callable<_FuncTp>,
		public __bound_ret_callable_impl<_FuncTp, placeholder<_Index, _MappingFunc> >,
		public if_else<sizeof...(_BoundArgTypes)>
		::resolve_t<
				__bound_args_callable_impl <_FuncTp, _BoundArgTypes...>,
				empty_t<>
		>::type
{
	typedef placeholder<_Index, _MappingFunc> placeholder_type;
	typedef __bound_ret_callable_impl <_FuncTp, placeholder_type> ret_callable_base;
	typedef __bound_args_callable_impl <_FuncTp, _BoundArgTypes...> args_callable_base_impl;
	typedef typename if_else<sizeof...(_BoundArgTypes)>
	::resolve_t<
			args_callable_base_impl,
			empty_t<>
	>::type args_callable_base;

	static const size_t bound_args_num = sizeof...(_BoundArgTypes);
	static constexpr bool has_bound_args = bound_args_num;

	using callable<_FuncTp>::_callable;

	//与bound_callable<_FuncTp, _BoundRetTp, ._BoundArgTypes...>构造函数保持同一形式，如此可以统一调用
	bound_callable(_FuncTp&& c, const placeholder_type& ret, _BoundArgTypes&& ...args)
			noexcept(
			noexcept(callable<_FuncTp>(forward<_FuncTp>(c))) &&
					noexcept(ret_callable_base(ret)) &&
					noexcept(args_callable_base(forward<_BoundArgTypes>(args)...))
			) :
			callable<_FuncTp>(forward<_FuncTp>(c)),
					ret_callable_base(ret),
					args_callable_base(forward<_BoundArgTypes>(args)...)
	{
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline auto operator()(_CallTypes&& ... call_args)
			noexcept(
			noexcept(ret_callable_base::_return(args_callable_base_impl::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...)))
			)
	->
	typename if_else<sizeof...(_CallTypes) <= bound_args_num && has_bound_args>::def<decltype(
			ret_callable_base::_return(args_callable_base_impl::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...))
	)>
	{
		return ret_callable_base::_return(args_callable_base_impl::call(forward<_FuncTp>(_callable), forward<_CallTypes>(call_args)...));
	}

	template<typename ..._CallTypes>
	__attribute__((always_inline)) inline auto operator()(_CallTypes&& ... call_args)
			noexcept(
			noexcept(ret_callable_base::_return(_callable(forward<_CallTypes>(call_args)...)))
			)
	->
	typename if_else<sizeof...(_CallTypes) >= bound_args_num && !has_bound_args>::def<decltype(
			ret_callable_base::_return(_callable(forward<_CallTypes>(call_args)...))
	)>
	{
		return ret_callable_base::_return(_callable(forward<_CallTypes>(call_args)...));
	}
};

template<typename _FuncTp, typename ..._BoundArgTypes>
struct bound_callable<_FuncTp, const placeholder_ret&, _BoundArgTypes...> : public bound_callable<_FuncTp, placeholder_ret, _BoundArgTypes...>
{
	using bound_callable<_FuncTp, placeholder_ret, _BoundArgTypes...>::bound_callable;
};

template<typename _FuncTp, typename _BoundRetTp, typename ..._BoundArgTypes>
inline bound_callable<_FuncTp, _BoundRetTp, _BoundArgTypes...> bind(_FuncTp&& c, _BoundRetTp&& bound_ret, _BoundArgTypes&& ...bound_args)
		noexcept(noexcept(bound_callable<_FuncTp, _BoundRetTp, _BoundArgTypes...>(forward<_FuncTp>(c), forward<_BoundRetTp>(bound_ret), forward<_BoundArgTypes>(bound_args)...)))
{
	return bound_callable<_FuncTp, _BoundRetTp, _BoundArgTypes...>(forward<_FuncTp>(c), forward<_BoundRetTp>(bound_ret), forward<_BoundArgTypes>(bound_args)...);
}

template<typename _FuncTp, typename ..._BoundArgTypes>
inline bound_callable<_FuncTp, placeholder_ret, _BoundArgTypes...> bind_args(_FuncTp&& c, _BoundArgTypes&& ...bound_args)
		noexcept(noexcept(bind(forward<_FuncTp>(c), placeholder_ret::value, forward<_BoundArgTypes>(bound_args)...)))
{
	return bind(forward<_FuncTp>(c), placeholder_ret::value, forward<_BoundArgTypes>(bound_args)...);
}

template<typename _FuncTp, typename _BoundRetTp>
inline bound_callable<_FuncTp, _BoundRetTp> bind_ret(_FuncTp&& c, _BoundRetTp&& bound_ret)
		noexcept(noexcept(bound_callable<_FuncTp, _BoundRetTp>(forward<_FuncTp>(c), forward<_BoundRetTp>(bound_ret))))
{
	return bound_callable<_FuncTp, _BoundRetTp>(forward<_FuncTp>(c), forward<_BoundRetTp>(bound_ret));
}

template<typename _FuncTp>
inline bound_callable<_FuncTp, void> bind_ret(_FuncTp&& c)
		noexcept(noexcept(bound_callable<_FuncTp, void>(forward<_FuncTp>(c))))
{
	return bound_callable<_FuncTp, void>(forward<_FuncTp>(c));
}

}

#endif //_TPLMP_CALLABLE
