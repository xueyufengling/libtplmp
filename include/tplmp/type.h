#ifndef _TPLMP_TYPE
#define _TPLMP_TYPE

#include <stdint.h>

namespace tplmp
{
/**
 * @brief 空结构体，可用作继承占位符
 * @param size_t 仅仅是占位符，用于区分不同的空结构体。例如在继承时同一个派生类不能多次继承同一个基类，此时需要人工区分保证过编译
 */
template<size_t = 0>
struct empty_t
{
	inline empty_t(...) noexcept
	{
	}
};

/**
 * @brief 对类型包装一次，可通过type_t<>::type获取储存的类型。
 * 		  此外，将类型包装为依赖类型，即值依赖于模板参数的类型。
 * 		  C++标准规定，当一个类型模板参数_Tp直接出现在模板的形参列表、返回类型、函数体中时，那么在实例化模板时，必须保证_Tp是完整类型（但不要求_Tp可能具有的模板参数类型完整）。
 * 		  在模板实例化阶段，编译器不深入解析依赖类型内部，只保留语法结构。如果模板参数为type_t<_Tp>，则不要求依赖类型_Tp实例化或有定义。
 */
template<typename _Tp>
struct type_t
{
	typedef _Tp type;
};

/**
 * @brief 无效类型
 */
struct invalid_t;

/**
 * @breif 空指针的类型是一种不同于void*的特殊基本类型
 */
typedef decltype(nullptr) nullptr_t;

/**
 * @brief 匿名类型，每次使用该类型，都视作一个不同的新类型。
 * 		  可用于多次以同样的模板参数来重复实例化一个模板，只要模板参数末尾添加typename _Anony = anonymous_t即可。
 * 		  此特性来源于__COUNTER__每次展开值都不同，对应不同的__anonymous_t<>模板实例。
 */
template<size_t>
struct __anonymous_t;
#define anonymous_t ::tplmp::__anonymous_t<__COUNTER__>

/**
 * @brief 判断两个类型是否相同
 */
template<typename _Tp1, typename _Tp2>
struct type_equal
{
	static const bool value = false;
};

template<typename _Tp>
struct type_equal<_Tp, _Tp>
{
	static const bool value = true;
};

/**
 * @brief 声明变量，val()、ref()、x()函数只有声明没有定义，只能在decltype()表达式中使用
 */
struct __decl_impl_base
{
protected:
	template<typename _Tp>
	struct __decl_impl
	{
	public:
		typedef _Tp type;

		static constexpr type val() noexcept;

		static constexpr type&& x() noexcept;

		inline static constexpr type* ptr() noexcept
		{
			return nullptr;
		}

		/**
		 * @brief 返回一个占位符值，可以赋值、传值，但不能访问
		 * 		  此函数不是constexpr，编译时如果对nullptr解引用会抛出编译错误。但此函数仍可在编译时在给static const变量赋值表达式中使用
		 */
		inline static constexpr type& ref() noexcept
		{
			return *ptr();
		}

		inline static constexpr const type& const_ref() noexcept
		{
			return *ptr();
		}
	};
};

template<typename _Tp>
struct decl: __decl_impl_base, __decl_impl_base::__decl_impl<_Tp>
{
};

// 函数类型的特化，函数类型是不可被声明的，只有函数指针可以声明，这里将函数类型转换为函数指针
template<typename _RetTp, typename ... _ArgTps>
struct decl<_RetTp(_ArgTps...)> : __decl_impl_base, __decl_impl_base::__decl_impl<_RetTp(_ArgTps...)>
{
	typedef typename __decl_impl<_RetTp (*)(_ArgTps...)>::type type;
};

/**
 * @brief 添加const修饰符
 */
template<typename _Tp>
struct _const
{
	typedef const _Tp type;
};

// 引用不能有CV修饰符，本身是const的
template<typename _Tp>
struct _const<_Tp&>
{
	typedef _Tp& type;
};

template<typename _Tp>
struct _const<_Tp&&>
{
	typedef _Tp&& type;
};

/**
 * @brief 移除const修饰符
 */
template<typename _Tp>
struct rm_const
{
	typedef _Tp type;
};

template<typename _Tp>
struct rm_const<const _Tp>
{
	typedef _Tp type;
};

/**
 * @brief 添加volatile修饰符
 */
template<typename _Tp>
struct _volatile
{
	typedef volatile _Tp type;
};

// 引用不能有CV修饰符，本身是const的
template<typename _Tp>
struct _volatile<_Tp&>
{
	typedef _Tp& type;
};

template<typename _Tp>
struct _volatile<_Tp&&>
{
	typedef _Tp&& type;
};

/**
 * @brief 移除const修饰符
 */
template<typename _Tp>
struct rm_volatile
{
	typedef _Tp type;
};

template<typename _Tp>
struct rm_volatile<volatile _Tp>
{
	typedef _Tp type;
};

/**
 * @brief 移除const和volatile修饰符
 */
template<typename _Tp>
struct rm_cv
{
	typedef typename rm_volatile<typename rm_const<_Tp>::type>::type type;
};

/**
 * @brief 去除引用
 */
template<typename _Tp>
struct rm_ref
{
	typedef _Tp type;
};

// 左值引用
template<typename _Tp>
struct rm_ref<_Tp&>
{
	typedef _Tp type;
};

// 右值引用
template<typename _Tp>
struct rm_ref<_Tp&&>
{
	typedef _Tp type;
};

/**
 * @brief 完美转发，将传入引用视作_Tp类型引用。
 * 模板参数必须显示指定，因参数是依赖_Tp的类型，无法根据参数反推_Tp
 */
template<typename _Tp, typename _RecvTp>
__attribute__((always_inline)) inline constexpr _Tp&& forward_cast(typename rm_ref<_RecvTp>::type& val) noexcept
{
	return (_Tp&&)val;
}

template<typename _Tp, typename _RecvTp>
__attribute__((always_inline)) inline constexpr _Tp&& forward_cast(typename rm_ref<_RecvTp>::type&& val) noexcept
{
	return (_Tp&&)val;
}

//非const左值引用不能绑定右值，无法匹配本函数
template<typename _Tp>
__attribute__((always_inline)) inline constexpr _Tp&& forward(typename rm_ref<_Tp>::type& val) noexcept
{
	return forward_cast<_Tp, _Tp>(val);
}

//右值重载
template<typename _Tp>
__attribute__((always_inline)) inline constexpr _Tp&& forward(typename rm_ref<_Tp>::type&& val) noexcept
{
	return forward_cast<_Tp, _Tp>(val);
}

/**
 * @brief 将模板包装为依赖类型，延迟实例化模板_LazyTp<>，用于延迟求值。
 */
template<template<typename ...> typename _LazyTp, typename ..._LazyTpParams>
struct lazy_tpl
{
	typedef typename _LazyTp<_LazyTpParams...>::type type;
};

}

#endif//_TPLMP_TYPE
