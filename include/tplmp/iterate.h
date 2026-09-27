#ifndef _TPLMP_ITERATE
#define _TPLMP_ITERATE

#include "assert.h"
#include "constexpr.h"
#include "if.h"
#include "param_pack.h"

namespace tplmp
{
/**
 * @brief 整数迭代器
 */
template<typename _IntTp, _IntTp _Idx>
struct integer_iterator
{
	static const size_t index = _Idx;

	typedef _constexpr<_IntTp, index> type;

	template<_IntTp _Stride>
	struct prev_n
	{
		typedef integer_iterator<_IntTp, index - _Stride> type;
	};

	template<_IntTp _Stride>
	struct next_n
	{
		typedef integer_iterator<_IntTp, index + _Stride> type;
	};

	typedef typename prev_n<1>::type prev; //上一个迭代器
	typedef typename next_n<1>::type next; //下一个迭代器

	static const bool has_prev = true;
	static const bool has_next = true;
};

#define __def_integer_iterator_alias__(iterator_name, int_type)\
	template<int_type _Idx>\
	using iterator_name = ::tplmp::integer_iterator<int_type, _Idx>;

__def_integer_iterator_alias__(char_iterator, char)
__def_integer_iterator_alias__(unsigned_char_iterator, unsigned char)
__def_integer_iterator_alias__(short_iterator, short)
__def_integer_iterator_alias__(unsigned_short_iterator, unsigned short)
__def_integer_iterator_alias__(int_iterator, int)
__def_integer_iterator_alias__(unsigned_int_iterator, unsigned int)
__def_integer_iterator_alias__(long_iterator, long)
__def_integer_iterator_alias__(unsigned_long_iterator, unsigned long)
__def_integer_iterator_alias__(long_long_iterator, long long)
__def_integer_iterator_alias__(unsigned_long_long_iterator, unsigned long long)
__def_integer_iterator_alias__(size_t_iterator, size_t)

constexpr size_t rend_index = SIZE_MAX; // 等价于有符号类型的-1

inline static constexpr bool is_iter_valid(size_t idx, size_t length)
{
	return idx == rend_index || idx <= length;
}

// 索引比较大小，由于特殊索引-1的存在，为了正确比较大小需要两个索引都+1再进行快速直接比较。
inline static constexpr bool iter_gt(size_t idx1, size_t idx2)
{
	return ++idx1 > ++idx2;
}

inline static constexpr bool iter_lt(size_t idx1, size_t idx2)
{
	return ++idx1 < ++idx2;
}

/**
 * @brief 类型参数包迭代器
 */
template<size_t _Idx, typename ... _Types>
struct iterator;

struct __iterator_impl_base
{
protected:
	// 超出索引且不是end迭代器的无效迭代器
	struct __iterator_impl_oob
	{
		static const size_t index = invalid_index;

		typedef invalid_t type;

		typedef __iterator_impl_oob prev;
		typedef __iterator_impl_oob next; //下一个还是本类

		static const bool has_prev = false;
		static const bool has_next = false;
	};

	template<size_t _Idx, typename ... _Types>
	struct __iterator_impl
	{
		static const size_t index = _Idx;

		__assert_list_index_valid__(index, _Types) //检查边界

		typedef typename type_at<_Idx, _Types...>::type type;

		typedef iterator<index - 1, _Types...> prev; //上一个迭代器
		typedef iterator<index + 1, _Types...> next; //下一个迭代器

		static const bool has_prev = true;
		static const bool has_next = true;
	};

	//正向迭代最后一个元素之后的下一个迭代器，即end迭代器
	template<typename ... _Types>
	struct __iterator_impl<sizeof...(_Types), _Types...>
	{
		static const size_t index = sizeof...(_Types);

		typedef invalid_t type;

		typedef iterator<index - 1, _Types...> prev; //上一个迭代器是最后一个元素
		typedef __iterator_impl_oob next;

		static const bool has_prev = sizeof...(_Types) == 0 ? false : true;
		static const bool has_next = false;
	};

	//逆向迭代时，参数包第一个元素之前的下一个迭代器，即rend迭代器
	template<typename ..._Types>
	struct __iterator_impl<rend_index, _Types...>
	{
		static const size_t index = rend_index;

		typedef invalid_t type;

		typedef __iterator_impl_oob prev;
		typedef iterator<index + 1, _Types...> next;

		static const bool has_prev = false;
		static const bool has_next = sizeof...(_Types) == 0 ? false : true;
	};
};

/**
 * @brief 参数包类型迭代器。
 * 		  正向迭代时需要使用next进行迭代，逆向迭代时需要使用prev进行迭代
 */
template<size_t _Idx, typename ... _Types>
struct iterator: __iterator_impl_base,
		if_else<is_iter_valid(_Idx, sizeof...(_Types))>
		::resolve_t<
				__iterator_impl_base:: __iterator_impl <_Idx, _Types...>,
				__iterator_impl_base:: __iterator_impl_oob
				>::type
{
};

//正向迭代起始迭代器
template<typename ..._Types>
using begin_iterator = iterator<0, _Types...>;

//正向迭代终止迭代器
template<typename ..._Types>
using end_iterator = iterator<sizeof...(_Types), _Types...>;

//逆向迭代起始迭代器
template<typename ..._Types>
using rbegin_iterator = iterator<sizeof...(_Types) - 1, _Types...>;

//逆向迭代终止迭代器
template<typename ..._Types>
using rend_iterator = iterator<rend_index, _Types...>;

// 存有迭代索引的_constexpr<>
template<size_t _Idx, typename _Tp, _Tp _Value>
struct indexed_constexpr: _constexpr<_Tp, _Value>
{
	static const size_t index = _Idx;
};

// 带索引的计数器，通常index储存算法得到的索引结果，_Value用作算法所需的参数。
template<size_t _Idx, size_t _Value = 0>
using indexed_counter = indexed_constexpr<_Idx, size_t, _Value>;

// 无效索引的计数器，例如算法查找失败。
template<size_t _Value = 0>
using invalid_counter = indexed_counter<invalid_index, _Value>;

//***** 迭代算法 *****

template<typename _BeginIter, typename _EndIter, template<typename, typename, typename ...> typename _Cond,
template<typename, typename, typename ...> typename _Op,
typename _Result,
typename ..._OpParams>
struct forward_iterate;

template<typename _BeginIter, typename _EndIter, template<typename, typename, typename ...> typename _Cond,
template<typename, typename, typename ...> typename _Op,
typename _Result,
typename ..._OpParams>
struct inverse_iterate;

struct __iterate_impl_base
{
protected:
	template<typename _Result>
	struct __iterate_impl_end
	{
		typedef _Result type; //迭代未开始或提前结束时的最终结果
	};

	// _Cond 迭代进行的条件
	// _Op 迭代结果计算模板，迭代结果为_Op<_CurrentIter, _Result, _OpParams...>
	template<
			typename _CurrentIter,
			typename _EndIter,
			template<typename, typename, typename ...> typename _Cond,
	template<typename, typename, typename ...> typename _Op,
	typename _Result,
	typename ..._OpParams
	>
	struct __forward_iterate_impl
	{
		typedef typename forward_iterate<
		typename _CurrentIter::next,
		_EndIter,
		_Cond,
		_Op,
		typename _Op<_CurrentIter, _Result, _OpParams...>::type, //每次迭代时都将本次_Op处理_CurrentIter得到的结果传入下一次迭代
		_OpParams...
		>::type type;
	};

	template<
	typename _CurrentIter,
	typename _EndIter,
	template<typename, typename, typename ...> typename _Cond,
	template<typename, typename, typename ...> typename _Op,
	typename _Result,
	typename ..._OpParams
	>
	struct __inverse_iterate_impl
	{
		typedef typename inverse_iterate<
		typename _CurrentIter::prev,
		_EndIter,
		_Cond,
		_Op,
		typename _Op<_CurrentIter, _Result, _OpParams...>::type,
		_OpParams...
		>::type type;
	};
};

/**
 * @brief 正向迭代，迭代包含_BeginIter但不包含_EndIter。
 * 		  参数_Op、_Cond必须是模板，其中：
 * 		  接收的第一个类型参数必须是当前迭代器，接收的第二个参数必须是上一次（或初始）的结果，在此之后可以有任意多个其他参数，这些参数在迭代过程中保持不变。
 * 		  _Op必须定义'type'作为当前迭代结果；
 * 		  _Cond必须定义static const bool value;用于决定是否迭代下一个元素，如果为false则终止迭代。
 * 		  如果在一次迭代中要返回多个值，则需要将多个值打包到_Result中。
 */
template<typename _BeginIter, typename _EndIter, template<typename, typename, typename ...> typename _Cond,
template<typename, typename, typename ...> typename _Op,
typename _Result,
typename ..._OpParams>
struct forward_iterate: __iterate_impl_base, public if_else<iter_lt(_BeginIter::index, _EndIter::index)>
::resolve_t<
typename if_else<_Cond<_BeginIter, _Result, _OpParams...>::value> //当前迭代器能进行下一次迭代且下一个迭代器不是end迭代器
::resolve_t<
__iterate_impl_base::__forward_iterate_impl<_BeginIter, _EndIter, _Cond, _Op, _Result, _OpParams...>,
//如果使用_Op<_BeginIter, _Result, _OpParams...>::type则会引发该_Op<>的初始化，一旦_BeginIter不是有效的元素迭代器就会导致_Op访问无效元素
//因此此处使用lazy_tpl<>且不直接访问lazy_tpl<>::type，进行延迟实例化，防止_Op<>直接实例化
lazy_tpl<_Op, _BeginIter, _Result, _OpParams...>
>::type,//将当前结果作为迭代结果并终止迭代
__iterate_impl_base::__iterate_impl_end<_Result>
>::type
{
};

/**
 * @brief 逆向迭代
 */
template<typename _BeginIter, typename _EndIter, template<typename, typename, typename ...> typename _Cond,
template<typename, typename, typename ...> typename _Op,
typename _Result,
typename ..._OpParams>
struct inverse_iterate: __iterate_impl_base, public if_else<iter_gt(_BeginIter::index, _EndIter::index)>
::resolve_t<
typename if_else<_Cond<_BeginIter, _Result, _OpParams...>::value>
::resolve_t<
__iterate_impl_base::__inverse_iterate_impl<_BeginIter, _EndIter, _Cond, _Op, _Result, _OpParams...>,
lazy_tpl<_Op, _BeginIter, _Result, _OpParams...>
>::type,
__iterate_impl_base::__iterate_impl_end<_Result>
>::type
{
};

namespace iterate
{
/**
 * @brief 始终迭代下一个
 */
template<typename _CurrentIter, typename _Result, typename ...>
struct always
{
	static const bool value = true;
};

/**
 * @brief 始终不迭代下一个
 */
template<typename _CurrentIter, typename _Result, typename ...>
struct never
{
	static const bool value = false;
};

/**
 * @brief 查找直到计数为0
 */
template<typename _CurrentIter, typename _Counter, typename _Tp>
struct until_appear_cond
{
	static const bool value = (_Counter::value > 0) || (_Counter::value == 0 && !type_equal<typename _CurrentIter::type, _Tp>::value); //计数器>0或等于0但类型不相同则继续迭代下一个元素
};

/**
 * @brief 迭代中更新计数
 */
template<typename _CurrentIter, typename _Counter, typename _Tp>
struct until_appear_op
{
	static const bool equal = type_equal<typename _CurrentIter::type, _Tp>::value; //类内初始化为编译期内联常量，不会进入编译后的二进制文件

	// indexed_counter的index字段用于储存查找结果，若未查找到则是-1UL
	typedef typename if_else<(_Counter::value > 0)> // 计数器值大于0
	::resolve_t<
			indexed_counter<_Counter::index, equal ? _Counter::value - 1 : _Counter::value>, //计数不为0则减少计数，保持结果索引不变
			indexed_counter<equal ? _CurrentIter::index : _Counter::index> //计数器为0，判断当前类型是否与给定目标类型相同，相同则更新结果索引为当前索引，不同则结果索引不变
	>::type type;
};

}
}

#endif//_TPLMP_ITERATE
