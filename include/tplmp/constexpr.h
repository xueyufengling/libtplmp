#ifndef _TPLMP_CONSTEXPR
#define _TPLMP_CONSTEXPR

#include <ppmp/linguistic.h>

namespace tplmp
{
/**
 * @brief 将常量值打包成类型。
 * 		  模板元编程的一等公民。
 */
template<typename _Tp, _Tp _Value>
struct _constexpr
{
	typedef _Tp type;
	static constexpr type value = _Value;
};

/**
 * @brief 判断目标是否是_constexpr<>
 */
template<typename _Constexpr>
struct is_constexpr
{
	typedef void type;
	static constexpr bool value = false;
};

template<typename _Tp, _Tp _Value>
struct is_constexpr<_constexpr<_Tp, _Value> >
{
	typedef typename _constexpr<_Tp, _Value>::type type;
	static constexpr bool value = true;
};

/**
 * @brief 从_constexpr<>提取值，目标类型不为_constexpr<>则结果是默认值
 */
template<typename _Constexpr, typename _DftTp, _DftTp _DftValue>
struct constexpr_val
{
	typedef _DftTp type;
	static constexpr _DftTp value = _DftValue;
};

template<typename _Tp, _Tp _Value, typename _DftTp, _DftTp _DftValue>
struct constexpr_val<_constexpr<_Tp, _Value>, _DftTp, _DftValue>
{
	typedef _Tp type;
	static constexpr _Tp value = _Value;
};

#define __constexpr__(value) ::tplmp::_constexpr<decltype(value), (value)>

/**
 * @brief 将值列表转换成::tplmp::_constexpr<decltype(value), value>列表
 */
#define __constexpr_list_op__(i, begin_idx, end_idx, const_params, value)\
	__append_to_list_step__(i, end_idx, __constexpr__(value))
#define __constexpr_list__(expand_id, ...)\
	__for_each__(expand_id)(__constexpr_list_op__, , __VA_ARGS__)

/**
 * @brief 生成列表：::tplmp::_constexpr<_Tp0, _Value0>, ::tplmp::_constexpr<_Tp1, _Value1>, ..., ::tplmp::_constexpr<_Tp(n-1), _Value(n-1)>
 * 		  用于模板偏特化。
 */
#define __construct_constexpr_list_op__(i, begin_idx, end_idx, type_prefix, value_prefix, ...)\
	__append_to_list_step__(i, end_idx, ::tplmp::_constexpr<__cat_2__(type_prefix, i), __cat_2__(value_prefix, i)>)
#define __construct_constexpr_list__(expand_id, n, type_prefix, value_prefix)\
	__for__(expand_id)(0, n, __construct_constexpr_list_op__, __pack_list__(type_prefix, value_prefix),)

/**
 * @brief 生成列表：typename _Tp0, _Tp0 _Value0, typename _Tp1, _Tp1 _Value1, ...
 * 		  用于模板偏特化。
 */
#define __constexpr_partial_specialization_param_list_op__(i, begin_idx, end_idx, type_prefix, value_prefix, ...)\
	__append_to_list_step__(i, end_idx, typename __cat_2__(type_prefix, i), __cat_2__(type_prefix, i) __cat_2__(value_prefix, i))
#define __constexpr_partial_specialization_param_list__(expand_id, n, type_prefix, value_prefix)\
	__for__(expand_id)(0, n, __constexpr_partial_specialization_param_list_op__, __pack_list__(type_prefix, value_prefix),)

/**
 * @brief 生成列表：_Tp0, _Tp1, ...
 * 		  用于模板偏特化。
 */
#define __constexpr_partial_specialization_type_list__(expand_id, n, type_prefix, value_prefix)\
	__construct_name_list__(expand_id, 0, n, type_prefix)

/**
 * @brief 生成列表：_Value0, _Value1, ...
 * 		  用于模板偏特化。
 */
#define __constexpr_partial_specialization_value_list__(expand_id, n, type_prefix, value_prefix)\
	__construct_name_list__(expand_id, 0, n, value_prefix)

/**
 * @brief _constexpr<>类型算子实现定义。
 * @param op_name 算子名称，定义为结构体名称
 * @param op_ary 算子的操作数个数
 * @param ... 算子运算符列表，运算符的个数为(op_ary+1)，从第一个操作数前开始，每个操作数之间填入给定的对应位置的运算符，没有则运算符留空。
 */
#define __def_constexpr_operator__(expand_id, op_name, op_ary, ...)\
	template<typename... _Operands>\
	struct op_name;\
	template<__constexpr_partial_specialization_param_list__(expand_id, op_ary, _Tp, _Operand)>\
	struct op_name<__construct_constexpr_list__(expand_id, op_ary, _Tp, _Operand)>\
	{\
		typedef __constexpr__(__construct_expr__(expand_id, (__VA_ARGS__),\
				__constexpr_partial_specialization_value_list__(expand_id, op_ary, _Tp, _Operand)\
				)) type;\
	};

// 逻辑非
__def_constexpr_operator__(0, _not, 1, !,)

// 逻辑与
__def_constexpr_operator__(0, _and, 2,, &&,)

// 逻辑或
__def_constexpr_operator__(0, _or, 2,, ||,)

// 等于
__def_constexpr_operator__(0, _eq, 2,, ==,)

// 不等于
__def_constexpr_operator__(0, _ne, 2,, !=,)

// 小于
__def_constexpr_operator__(0, _lt, 2,, <,)

// 大于
__def_constexpr_operator__(0, _gt, 2,, >,)

// 小于等于
__def_constexpr_operator__(0, _le, 2,, <=,)

// 大于等于
__def_constexpr_operator__(0, _ge, 2,, >=,)

// 按位非
__def_constexpr_operator__(0, _bitnot, 1, ~,)

// 按位与
__def_constexpr_operator__(0, _bitand, 2,, &,)

// 按位或
__def_constexpr_operator__(0, _bitor, 2,, |,)

// 按位异或
__def_constexpr_operator__(0, _bitxor, 2,, ^,)

// 左移
__def_constexpr_operator__(0, _shl, 2,, <<,)

// 右移
__def_constexpr_operator__(0, _shr, 2,, >>,)

// 加法
__def_constexpr_operator__(0, _add, 2,, +,)

// 减法
__def_constexpr_operator__(0, _sub, 2,, -,)

// 乘法
__def_constexpr_operator__(0, _mul, 2,, *,)

// 除法
__def_constexpr_operator__(0, _div, 2,, /,)

// 取模
__def_constexpr_operator__(0, _mod, 2,, %,)

// 条件运算符
__def_constexpr_operator__(0, _cond, 3,, ?, :,)

/**
 * @brief 为_constexpr<>定义别名
 */
#define __def_constexpr_alias__(constexpr_name, constexpr_type)\
	template<constexpr_type _Value>\
	using constexpr_name = ::tplmp::_constexpr<constexpr_type, _Value>;

__def_constexpr_alias__(_bool, bool)
__def_constexpr_alias__(_char, char)
__def_constexpr_alias__(_signed_char, signed char)
__def_constexpr_alias__(_unsigned_char, unsigned char)
__def_constexpr_alias__(_wchar_t, wchar_t)
__def_constexpr_alias__(_char16_t, char16_t)
__def_constexpr_alias__(_char32_t, char32_t)
__def_constexpr_alias__(_short, short)
__def_constexpr_alias__(_unsigned_short, unsigned short)
__def_constexpr_alias__(_int, int)
__def_constexpr_alias__(_unsigned_int, unsigned int)
__def_constexpr_alias__(_long, long)
__def_constexpr_alias__(_unsigned_long, unsigned long)
__def_constexpr_alias__(_long_long, long long)
__def_constexpr_alias__(_unsigned_long_long, unsigned long long)
__def_constexpr_alias__(_nullptr_t, decltype(nullptr))

/**
 * @brief bool类型常量
 */
using _true = _bool<true>;
using _false = _bool<false>;
}

#endif//_TPLMP_CONSTEXPR
