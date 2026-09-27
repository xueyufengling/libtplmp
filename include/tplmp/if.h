#ifndef _TPLMP_IF
#define _TPLMP_IF

#include "type.h"

namespace tplmp
{
/**
 * @brief 条件判断和相关功能
 */
template<bool _Cond>
struct if_else
{
};

template<>
struct if_else<true>
{
	static const bool value = true;

	/**
	 * @brief 先实例化两个模板参数，再选择分支。
	 * 		  判断_Cond是否为true，如果是则type类型为_TrueTp，否则为_FalseTp
	 */
	template<typename _TrueTp, typename _FalseTp>
	struct resolve_t
	{
		typedef _TrueTp type;
	};

	/**
	 * @brief 先选择分支，再实例化选中分支的模板参数。
	 */
	template<typename _TrueTp, typename _FalseTp>
	struct lazy_resolve_t
	{
		typedef typename type_t<_TrueTp>::type type;
	};

	/**
	 * @brief 作用同std::enable_if<>
	 * if_else<_Cond>::def<_Tp>中，_Cond或_Tp必须至少有一个依赖于SFINAE候选模板的模板参数，强制编译器类型推导。
	 * 如果两个参数都不依赖于候选模板的模板参数，则def<>的类型是完全确定的无需推导，此时_Cond为false将直接导致编译硬错误。
	 */
	template<typename _Tp = void>
	struct __def_impl
	{
		typedef _Tp type;
	};

	template<typename _Tp = void>
	using def = typename __def_impl<_Tp>::type;

	template<typename _TrueTp, typename _FalseTp>
	__attribute__((always_inline)) inline static constexpr _TrueTp&& _return(_TrueTp&& true_val, _FalseTp&& false_val) noexcept
	{
		return true_val;
	}
};

template<>
struct if_else<false>
{
	static const bool value = false;

	template<typename _TrueTp, typename _FalseTp>
	struct resolve_t
	{
		typedef _FalseTp type;
	};

	template<typename _TrueTp, typename _FalseTp>
	struct lazy_resolve_t
	{
		typedef typename type_t<_FalseTp>::type type;
	};

	template<typename _Tp = void>
	struct __def_impl
	{
	};

	template<typename _Tp = void>
	using def = typename __def_impl<_Tp>::type;

	template<typename _TrueTp, typename _FalseTp>
	__attribute__((always_inline)) inline static constexpr _FalseTp&& _return(_TrueTp&& true_val, _FalseTp&& false_val) noexcept
	{
		return false_val;
	}
};

}

#endif //_TPLMP_IF