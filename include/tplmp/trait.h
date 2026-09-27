#ifndef _TPLMP_TRAIT
#define _TPLMP_TRAIT

#include "constexpr.h"
#include "type.h"

namespace tplmp
{
/**
 * @brief 变量或函数所属的类，如果不是成员则type为void
 */
template<typename _Tp>
struct decl_class
{
	typedef void type;
};

template<typename _Class, typename _Tp>
struct decl_class<_Tp _Class::*>
{
	typedef _Class type;
};

/**
 * @brief 变量或函数的声明类型，声明类型将成员指针类型转换为普通类型，成员函数丢失this参数
 */
template<typename _Tp>
struct decl_type
{
	typedef _Tp type;
};

template<typename _Class, typename _Tp>
struct decl_type<_Tp _Class::*>
{
	typedef _Tp type;
};

/**
 * @brief 可以得到CV修饰符修饰、指针、引用等的原本类型，即传入任意_Tp的原生复合类型可以得到_Tp.
 * 		  递归地获取原始类型.
 */
template<typename _Tp>
struct strip
{
	typedef _Tp type;
};

template<typename _Tp>
struct strip<const _Tp>
{
	typedef typename strip<_Tp>::type type;
};

template<typename _Tp>
struct strip<volatile _Tp>
{
	typedef typename strip<_Tp>::type type;
};

template<typename _Tp>
struct strip<_Tp*>
{
	typedef typename strip<_Tp>::type type;
};

template<typename _Tp>
struct strip<_Tp&>
{
	typedef typename strip<_Tp>::type type;
};

template<typename _Tp>
struct strip<_Tp&&>
{
	typedef typename strip<_Tp>::type type;
};

/**
 * @brief 退化，行为同函数调用时按值传递。
 * 		  顶层的CV修饰符会被移除，如果是数组元素类型或函数参数类型，则全部保留
 */
template<typename _Tp>
struct decay_type
{
	typedef _Tp type;
};

template<typename _Tp, size_t _Size>
struct decay_type<_Tp[_Size]>
{
	typedef typename decay_type<_Tp*>::type type;
};

template<typename _Tp>
struct decay_type<const _Tp>
{
	typedef typename decay_type<_Tp>::type type;
};

template<typename _Tp>
struct decay_type<volatile _Tp>
{
	typedef typename decay_type<_Tp>::type type;
};

template<typename _Tp>
struct decay_type<_Tp&>
{
	typedef typename decay_type<_Tp>::type type;
};

template<typename _Tp>
struct decay_type<_Tp&&>
{
	typedef typename decay_type<_Tp>::type type;
};

/**
 * @brief 返回目标表达式的类型
 * 		  用法例如typedef decltype(type_of_expr(x)) x_type;
 */
template<typename _Tp>
constexpr _Tp type_of_expr(_Tp) noexcept;

/**
 * @brief 对目标表达式进行求值返回结果
 */
template<typename _Tp>
constexpr _Tp eval_expr(_Tp) noexcept;

template<typename _Class, typename _Tp>
constexpr _Tp eval_expr(_Tp _Class::*) noexcept;

/**
 * @brief 对函数求值，得到函数返回值类型，由于只有声明没有定义，该函数仅能在decltype()内用作类型推导
 */
template<typename _RetTp, typename ... _ArgTps>
constexpr _RetTp eval_expr(_RetTp (*)(_ArgTps...)) noexcept;

template<typename _Class, typename _RetTp, typename ... _ArgTps>
constexpr _RetTp eval_expr(_RetTp (_Class::*)(_ArgTps...)) noexcept;

template<typename _Tp>
struct eval_type
{
	typedef decltype(eval_expr(decl<_Tp>::val())) type; //结果类型
};

template<typename _RetTp, typename ... _ArgTps>
struct eval_type<_RetTp(_ArgTps...)>
{
	typedef _RetTp type;
};

/**
 * @brief 储存类型
 */
template<typename _Tp>
struct store_type
{
	typedef _Tp type;
};

//左值保持引用
template<typename _Tp>
struct store_type<_Tp&>
{
	typedef _Tp& type;
};

//右值直接储存值类型而非引用
template<typename _Tp>
struct store_type<_Tp&&>
{
	typedef _Tp type;
};

/**
 * @brief 包装指针的类型，_Class=void则视作非成员类型，否则视作成员类型
 */
template<typename _Class, typename _Tp>
struct ptr_type
{
	typedef _Tp _Class::*type;
};

template<typename _Tp>
struct ptr_type<void, _Tp>
{
	typedef _Tp* type;
};

/**
 * @brief 可调用对象返回值类型
 */
template<typename _Callable, typename ..._ArgTps>
struct callable_ret
{
	typedef decltype(decl<_Callable>::val()(decl<_ArgTps>::val()...)) type;
};
}

#endif//_TPLMP_TRAIT
