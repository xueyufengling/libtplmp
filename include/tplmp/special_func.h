#ifndef _TPLMP_SPECIALFUNC
#define _TPLMP_SPECIALFUNC

#include "type.h"

namespace tplmp
{
/**
 * @brief 构造函数，亦包含拷贝构造函数和移动构造函数
 */
template<typename _Tp, typename ..._Types>
inline constexpr _Tp* construct(void* dest, _Types&& ...args) noexcept(noexcept(new (dest) _Tp(forward<_Types>(args)...)))
{
	return new (dest) _Tp(forward<_Types>(args)...);
}

template<typename _Tp, typename ..._Types>
struct construct_t
{
	typedef _Tp* (type)(void*, _Types...);
};

/**
 * @brief 拷贝构造函数。
 * 		  _Tp的类型可以有4种类型，对应4种重载：
 * 		  _Tp(_Tp&)
 * 		  _Tp(const _Tp&)
 * 		  _Tp(volatile _Tp&)
 * 		  _Tp(const volatile _Tp&)
 * 		  返回类型始终是_Tp*，不带CV修饰符。
 */
template<typename _Tp>
inline constexpr typename rm_cv<_Tp>::type* copy_construct(void* dest, const void* src) noexcept(noexcept(construct<typename rm_cv<_Tp>::type, _Tp&>(dest, (_Tp&)(*(_Tp*)src))))
{
	return construct<typename rm_cv<_Tp>::type, _Tp&>(dest, (_Tp&)(*(_Tp*)src));
}

template<typename _Tp>
struct copy_construct_t
{
	typedef typename construct_t<_Tp, const _Tp&>::type type;
};

/**
 * @brief 移动构造函数。
 * 		  _Tp的类型可以有4种类型，对应4种重载：
 * 		  _Tp(_Tp&&)
 * 		  _Tp(const _Tp&&)
 * 		  _Tp(volatile _Tp&&)
 * 		  _Tp(const volatile _Tp&&)
 * 		  返回类型始终是_Tp*，不带CV修饰符。
 */
template<typename _Tp>
inline constexpr typename rm_cv<_Tp>::type* move_construct(void* dest, const void* src) noexcept(noexcept(construct<typename rm_cv<_Tp>::type, _Tp&&>(dest, (_Tp&&)(*(_Tp*)src))))
{
	return construct<typename rm_cv<_Tp>::type, _Tp&&>(dest, (_Tp&&)(*(_Tp*)src));
}

template<typename _Tp>
struct move_construct_t
{
	typedef typename construct_t<_Tp, _Tp&&>::type type;
};

/**
 * @brief 析构函数
 */
template<typename _Tp>
inline constexpr void destruct(void* dest) noexcept(noexcept(((_Tp*)dest)->~_Tp()))
{
	((_Tp*)dest)->~_Tp();
}

template<typename _Tp>
struct destruct_t
{
	typedef void* (type)(void*);
};

}

#endif//_TPLMP_SPECIALFUNC
