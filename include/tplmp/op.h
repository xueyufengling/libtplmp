#ifndef _TPLMP_OP
#define _TPLMP_OP

#include "assert.h"
#include "constexpr.h"
#include "if.h"

namespace tplmp
{
template<typename _Constexpr1, typename _Constexpr2>
struct max
{
	__assert_not_impl__(max<_Constexpr1, _Constexpr2>)
};

template<typename _Tp1, _Tp1 _N1, typename _Tp2, _Tp2 _N2>
struct max<_constexpr<_Tp1, _N1>, _constexpr<_Tp2, _N2> >
{
	static constexpr typename if_else<(_N1 > _N2)>::resolve_t<_Tp1, _Tp2>::type value = if_else<(_N1 > _N2)>::_return(_N1, _N2);
};

template<typename _Constexpr1, typename _Constexpr2>
struct min
{
	__assert_not_impl__(min<_Constexpr1, _Constexpr2>)
};

template<typename _Tp1, _Tp1 _N1, typename _Tp2, _Tp2 _N2>
struct min<_constexpr<_Tp1, _N1>, _constexpr<_Tp2, _N2> >
{
	static constexpr
	typename if_else<(_N1 < _N2)>::resolve_t<_Tp1, _Tp2>::type value = if_else<(_N1 < _N2)>::_return(_N1, _N2);
};
}

#endif//_TPLMP_OP
