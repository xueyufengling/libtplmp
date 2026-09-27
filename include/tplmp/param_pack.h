#ifndef _TPLMP_PARAMPACK
#define _TPLMP_PARAMPACK

#include "if.h"

namespace tplmp
{
/**
 * @brief 参数列表的大小
 */
template<typename ..._Types>
struct _sizeof
{
	static const size_t value = sizeof...(_Types);

	typedef _int<value> type;
};

//***** 参数包访问 *****

/**
 * @brief 无效索引统一标识符。
 * 		  注意，由于invalid_index是-1，其实际值为size_t的最大正数值。
 * 		  在写到idx > 0时需要注意invalid_index > 0恒成立。
 */
constexpr size_t invalid_index = SIZE_MAX;

inline static constexpr bool is_index_valid(size_t idx)
{
	return idx != invalid_index;
}

inline static constexpr bool is_index_valid(size_t idx, size_t length)
{
	return is_index_valid(idx) && idx < length;
}

/**
 * @brief 获取指定索引的参数类型，索引从0开始
 * 		  如果索引越界则返回::tplmp::invalid_t。
 */
template<size_t _Idx, typename ... _Types>
struct type_at;

template<size_t _Idx, typename _FirstTp, typename ... _RestTypes>
struct type_at<_Idx, _FirstTp, _RestTypes...>
{
	typedef typename if_else<is_index_valid(_Idx, sizeof...(_RestTypes) + 1)>
	::resolve_t<
			typename type_at<_Idx - 1, _RestTypes...>::type,
			invalid_t
	>::type type;
};

template<typename _FirstTp, typename ... _RestTypes>
struct type_at<0, _FirstTp, _RestTypes...>
{
	typedef _FirstTp type;
};

template<size_t _Idx>
struct type_at<_Idx>
{
	typedef invalid_t type;
};

/**
 * @brief 获取指定索引的参数值，索引从0开始
 * 		  如果索引越界则直接抛出编译错误。
 */
template<typename _Tp, size_t _Idx, _Tp ... _Values>
struct at;

template<typename _Tp, size_t _Idx, _Tp _FirstValue, _Tp ... _RestValues>
struct at<_Tp, _Idx, _FirstValue, _RestValues...>
{
	static const _Tp value = at<_Tp, _Idx - 1, _RestValues...>::value;
};

template<typename _Tp, _Tp _FirstValue, _Tp ... _RestValues>
struct at<_Tp, 0, _FirstValue, _RestValues...>
{
	static const _Tp value = _FirstValue;
};

#define __def_at_alias__(at_name, type)\
	template<size_t _Idx, type ..._Values>\
	using at_name = ::tplmp::at<type, _Idx, _Values...>;

__def_at_alias__(int_at, int)
__def_at_alias__(size_t_at, size_t)

// 从变长参数列表中取值

template<size_t _Idx, typename _FirstTp, typename ..._RestTypes>
struct __at_impl
{
	inline static auto value(_FirstTp first, _RestTypes ...rest) noexcept -> decltype(__at_impl<_Idx, _RestTypes...>::value(rest...))
	{
		return __at_impl<_Idx, _RestTypes...>::value(rest...);
	}
};

template<typename _FirstTp, typename ..._RestTypes>
struct __at_impl<0, _FirstTp, _RestTypes...>
{
	inline static _FirstTp value(_FirstTp first, _RestTypes ...rest) noexcept
	{
		return first;
	}
};

/**
 * @brief 模板变长实参包取值
 */
template<size_t _Idx, typename ... _ParamTypes>
inline auto val_at(_ParamTypes ...params) noexcept -> decltype(__at_impl<_Idx, _ParamTypes...>::value(params...))
{
	return __at_impl<_Idx, _ParamTypes...>::value(params...);
}

}

#endif//_TPLMP_PARAMPACK
