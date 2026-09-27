#ifndef _TPLMP_ARRAY
#define _TPLMP_ARRAY

#include "type_list.h"

namespace tplmp
{

/**
 * @brief [begin, begin + _Length)子定长数组引用
 */
//@formatter:off
template<size_t _Length, typename _T, size_t _Size>
inline constexpr _T (& slice(_T (&arr)[_Size], size_t begin) noexcept)[_Length]
{
	static_assert(_Length >= 0 && _Length <= _Size, "invalid slice size");
	return (_T (&)[_Length])*(((_T*)&arr) + begin);
}
//@formatter:on
/**
 * (expr, 0)是逗号表达式，将从左至右依次计算值，最后一个值是返回值，这里返回值无用故直接设0。expr必须是能展开的参数包表达式。
 * 这样会在函数体内初始化一个int expr_eval[]数组，该数组无实际作用，仅用于expr_eval[]初始化时对expr求值。在开启优化时，init_expr[]将直接优化只保留赋值语句。
 * 如果展开过多导致生成二进制码容量超过CPU cache line容量，则展开是负优化。
 */
#define __eval_pack_expr__(eval_name, expr)\
	{\
		int eval_name[] = {(expr, 0)...};\
		(void)eval_name;\
	}

#define __eval_array_assign_expr__(eval_name, arr, indexes_tp, init_expr)\
	__eval_pack_expr__(eval_name, arr[indexes_tp] = init_expr)

/**
 * 定义数组赋值初始化函数宏
 * 传入的变长参数列表奖初始化数组的前面元素，后续元素都是以传入的最后一个元素赋初值。
 */
#define __def_array_assign__(size, type, indexes_tp, param_types, array_init_name, init_expr, params)\
template<size_t size, typename type, size_t ...indexes_tp, typename ...param_types>\
inline void __##array_init_name##_fetch_impl(type (&arr)[size], ::tplmp::size_t_sequence<indexes_tp ...>, param_types... params) noexcept\
{\
	__eval_array_assign_expr__(__expr_eval, arr, indexes_tp, init_expr)\
}\
template<size_t size, typename type, size_t ...indexes_tp>\
inline void __##array_init_name##_fill_impl(type (&arr)[size], ::tplmp::size_t_sequence<indexes_tp ...>, type default_val) noexcept\
{\
	__eval_array_assign_expr__(__expr_eval, arr, indexes_tp, default_val)\
}\
template<size_t size, typename type, typename ...param_types>\
inline void array_init_name(type (&arr)[size], param_types... params) noexcept\
{\
	constexpr size_t pass_val_num = sizeof...(param_types);\
	__##array_init_name##_fetch_impl(arr, ::tplmp::index_sequence_t<size_t, 0, pass_val_num>(), params...);\
	__##array_init_name##_fill_impl(arr, ::tplmp::index_sequence_t<size_t, pass_val_num, size>(), ::tplmp::at<pass_val_num - 1>(params...));\
}

__def_array_assign__(_Size, _Tp, _Indexes, _Types, fill_array, params, params)

}

#endif//_TPLMP_ARRAY
