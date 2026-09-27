#ifndef _TPLMP_TYPELIST
#define _TPLMP_TYPELIST

#include "constexpr.h"
#include "if.h"
#include "iterate.h"

namespace tplmp
{
// ***** 类型参数包迭代 *****
namespace iterate
{
/**
 * @brief 迭代中收集当前类型到目标type_list<>末尾
 */
template<typename _CurrentIter, typename _CollectedList>
struct append_iter_type_op
{
	typedef typename _CollectedList::append<typename _CurrentIter::type>::type type; //在当前收集的类型的末尾添加当前迭代器的类型
};

/**
 * @brief 迭代中收集_Op的不变参数类型到目标type_list<>末尾
 */
template<typename _CurrentIter, typename _CollectedList, typename ...OpParams>
struct append_param_type_op
{
	typedef typename _CollectedList::append<OpParams...>::type type; //在当前收集的类型的末尾添加当前迭代器的类型
};

/**
 * @brief 迭代中收集迭代器的索引_constexpr<>类型到目标type_list<>末尾
 */
template<typename _CurrentIter, typename _CollectedList>
struct append_iter_index_op
{
	typedef typename _CollectedList::append<typename _CurrentIter::type>::type type;
};
}

// ***** 类型参数包 *****

template<template<typename ...> typename _Tpl, typename _Tp, size_t _Nm>
struct tpl_list_of_t;

/**
 * @brief 类型参数包，用于保存模板参数而不展开，对于值参数，需要使用_constexpr<>将值封装为类型
 * @param _Tpl 模板类型，必须是继承自__type_list_impl_base的派生类。
 * @param _Types 储存的类型列表
 */
template<template<typename ...> typename _Tpl, typename ..._Types>
struct tpl_list
{
	/**
	 * @brief 参数包长度
	 */
	static const size_t size = sizeof...(_Types);

	template<typename ..._TplTypes>
	using tmpl = _Tpl<_TplTypes...>;

	/**
	 * @brief 将参数包用作成员函数参数类型并获取成员函数指针的类型
	 */
	template<typename _Class, typename _RetTp>
	struct func_type
	{
		typedef _Class decl_class;
		typedef _RetTp (_Class::*type)(_Types ...);
		typedef _RetTp return_type;
	};

	/**
	 * @brief 将参数包用作函数参数类型并获取函数指针的类型
	 */
	template<typename _RetTp>
	struct func_type<void, _RetTp>
	{
		typedef void decl_class;
		typedef _RetTp (*type)(_Types ...);
		typedef _RetTp return_type;
	};

	/**
	 * @brief 在类型列表最前方添加新类型
	 */
	template<typename ... _PrependTypes>
	struct prepend
	{
		typedef tmpl<_PrependTypes..., _Types...> type;
	};

	template<typename _PrependList>
	struct prepend_list
	{
		__assert_not_impl__(prepend_list<_PrependList>)
	};

	/**
	 * @brief 在开头添加单个参数包
	 */
	template<typename ... _PrependTypes>
	struct prepend_list<tmpl<_PrependTypes...> >
	{
		typedef typename tmpl<_Types...>::prepend<_PrependTypes...>::type type;
	};

	/**
	 * @brief 在类型列表最后方添加新类型
	 */
	template<typename ... _AppendTypes>
	struct append
	{
		typedef tmpl<_Types..., _AppendTypes...> type;
	};

	template<typename _AppendList>
	struct append_list
	{
		__assert_not_impl__(append_list<_AppendList>)
		;
	};

	/**
	 * @brief 在末尾添加单个参数包
	 */
	template<typename ... _AppendTypes>
	struct append_list<tmpl<_AppendTypes...> >
	{
		typedef typename tmpl<_Types...>::append<_AppendTypes...>::type type;
	};

	/**
	 * @brief 指定索引的类型
	 */
	template<size_t _Idx>
	struct at
	{
		typedef typename type_at<_Idx, _Types...>::type type;
	};

	typedef typename at<0>::type front;
	typedef typename at<size - 1>::type back;

	/**
	 * @brief 指定索引的迭代器
	 */
	template<size_t _Idx>
	using iterator_at = iterator<_Idx, _Types...>;

	using begin = begin_iterator<_Types...>; //正向第一个元素的迭代器
	using end = end_iterator<_Types...>;//正向迭代递归终止，必须通过对迭代器参数类型偏特化为end来终止递归，否则将无限递归直到报错

	using rbegin = rbegin_iterator<_Types...>;
	using rend = rend_iterator<_Types...>;

	/**
	 * @brief 获取索引为[_BeginIdx, _EndIdx)的类型中指定类型正向第_Count次出现时的索引
	 */
	template<typename _Tp, size_t _BeginIdx, size_t _EndIdx, size_t _Count>
	struct find_in
	{
		static const size_t value = forward_iterate<
		iterator_at<_BeginIdx>,
		iterator_at<_EndIdx>,
		iterate::until_appear_cond,
		iterate::until_appear_op,
		invalid_counter<_Count - 1>,
		_Tp
		>::type::index;
	};

	template<typename _Tp, size_t _Count>
	using find = find_in<_Tp, begin::index, end::index, _Count>;

	template<typename _Tp>
	using find_first = find<_Tp, 1>;

	/**
	 * @brief 获取索引为[_BeginIdx, _EndIdx)的类型中指定类型逆向第_Count次出现时的索引
	 */
	template<typename _Tp, size_t _BeginIdx, size_t _EndIdx, size_t _Count>
	struct rfind_in
	{
		static const size_t value = inverse_iterate<
		iterator_at<_BeginIdx>,
		iterator_at<_EndIdx>,
		iterate::until_appear_cond,
		iterate::until_appear_op,
		invalid_counter<_Count - 1>,
		_Tp
		>::type::index;
	};

	template<typename _Tp, size_t _Count>
	using rfind = rfind_in<_Tp, rbegin::index, rend::index, _Count>;

	template<typename _Tp>
	using rfind_first = rfind<_Tp, 1>;

	template<typename _Tp>
	using find_last = rfind_first<_Tp>;

	template<typename _Tp>
	using rfind_last = find_first<_Tp>;

	/**
	 * @brief 提取索引为[_BeginIdx, _EndIdx)的数组切片
	 */
	template<size_t _BeginIdx, size_t _EndIdx>
	struct slice
	{
		typedef typename forward_iterate<
		iterator_at<_BeginIdx>,
		iterator_at<_EndIdx>,
		iterate::always,
		iterate::append_iter_type_op,
		tmpl<>
		>::type type;
	};

	/**
	 * @brief 提取索引为[_BeginIdx, _EndIdx)的反向数组切片
	 */
	template<size_t _BeginIdx, size_t _EndIdx>
	struct rslice
	{
		typedef typename inverse_iterate<
		iterator_at<_BeginIdx>,
		iterator_at<_EndIdx>,
		iterate::always,
		iterate::append_iter_type_op,
		tmpl<>
		>::type type;
	};

	/**
	 * @brief 所有类型反序
	 */
	using inverse = rslice<rbegin::index, rend::index>;

	/**
	 * @brief 左侧_Nm个类型
	 */
	template<size_t _Nm>
	using left = slice<begin::index, _Nm>;

	/**
	 * @brief 右侧_Nm个类型
	 */
	template<size_t _Nm>
	using right = slice<size - _Nm, end::index>;

	/**
	 * @brief 在_InsertIdx处插入新类型
	 */
	template<size_t _InsertIdx, typename ... _InsertTypes>
	struct insert
	{
		typedef typename left<_InsertIdx>::type::append<_InsertTypes...>::type::append_list<typename tmpl<_Types...>::slice<_InsertIdx, end::index>::type>::type type;
	};

	/**
	 * @brief 移除索引为[_BeginIdx, _EndIdx)的元素
	 */
	template<size_t _BeginIdx, size_t _EndIdx>
	struct erase
	{
		typedef typename left<_BeginIdx>::type::append_list<typename tmpl<_Types...>::slice<_EndIdx, end::index>::type>::type type;
	};

	template<size_t _Idx>
	using erase_at = erase<_Idx, _Idx + 1>;

	using erase_first = erase_at<0>;

	using erase_last = erase_at<size - 1>;

	/**
	 * @brief 设置指定索引的类型
	 */
	template<size_t _Idx, typename _Tp>
	struct put
	{
		typedef typename left<_Idx>::type::append<_Tp>::type::append_list<typename tmpl<_Types...>::slice<_Idx + 1, end::index>::type>::type type;
	};

	/**
	 * @brief 调整tmpl<>的大小，如果目标_Size小于当前则只保留前_Size个元素，如果大于当前则后面扩容的部分用_FillTp进行填充
	 */
	template<size_t _Size, typename _FillTp>
	struct resize
	{
		typedef typename if_else<(_Size == size)>
		::resolve_t<
		tmpl<_Types...>, //size无变化直接返回本身
		typename if_else<(_Size > size)>
		::resolve_t<
		typename append_list<typename tpl_list_of_t<tmpl, _FillTp, _Size - size>::type>::type,
		typename left<_Size>::type
		>::type
		>::type type;
	};
};

template<typename ..._Types>
struct type_list: tpl_list<type_list, _Types...>
{
};

/**
 * @brief 构造一个长度为_Nm且全部元素为_Tp的type_list<>
 */
template<template<typename ...> typename _Tpl, typename _Tp, size_t _Nm>
struct tpl_list_of_t
{
	typedef typename forward_iterate<
	size_t_iterator<0>,
	size_t_iterator<_Nm>,
	iterate::always,
	iterate::append_param_type_op,
	_Tpl<>,
	_Tp
	>::type type;
};

template<typename _Tp, size_t _Nm>
struct type_list_of_t: tpl_list_of_t<type_list, _Tp, _Nm>
{
};

/**
 * @brief 多个type_list<>拼接，参数必须全是type_list<>。
 */
template<template<typename ...> typename _Tpl, typename ... _Lists>
struct cat_tpl_list
{
private:
	template<typename _CurrentIter, typename _List>
	struct __cat_pack_op
	{
		typedef typename _List::append_pack<typename _CurrentIter::type>::type type;
	};

public:
	typedef _Tpl<_Lists...> packs;

	typedef typename forward_iterate<
	typename packs::begin,
	typename packs::end,
	iterate::always,
	__cat_pack_op, _Tpl<>
	>::type type;
};

template<typename ... _Lists>
struct cat_type_list: cat_tpl_list<type_list, _Lists...>
{
};

/**
 * _constexpr<>类型序列，需要通过偏特化接收type_list<_constexpr<_Tp, _Values> ...>类型参数，从该type_list<>类型参数还原成_Tp ..._Values
 */
template<typename _Tp, _Tp ..._Values>
using constexpr_sequence = type_list<_constexpr<_Tp, _Values> ...>;

#define __def_constexpr_sequence__(sequence_name, type)\
	template<type ..._Indexes>\
	using sequence_name = ::tplmp::constexpr_sequence<type, _Indexes...>;

__def_constexpr_sequence__(int_sequence, int)
__def_constexpr_sequence__(size_t_sequence, size_t)

/**
 * 连续的索引数列生成，其结果type本质也是个constexpr_sequence
 */
template<typename _IntTp, _IntTp _Start, _IntTp _Nm>
struct index_sequence
{
	typedef typename forward_iterate<
			integer_iterator<_IntTp, _Start>,
			integer_iterator<_IntTp, _Start + _Nm>,
			iterate::always,
			iterate::append_iter_index_op,
			type_list<>
	>::type type;
};

template<typename _IntTp, _IntTp _Start, _IntTp _Nm>
using index_sequence_t = typename index_sequence<_IntTp, _Start, _Nm>::type;

}

#endif//_TPLMP_TYPELIST
