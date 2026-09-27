#ifndef _TPLMP_SWITCH
#define _TPLMP_SWITCH

#include "assert.h"
#include "type_list.h"

namespace tplmp
{

template<typename _Value>
struct _switch
{
	template<typename ... _Cases>
	struct _case
	{
		typedef type_list<_Cases...> cases;

		static const size_t value = cases::template find_first<_Value>::value;

		template<typename _DftTp, typename ... _Types>
		struct resolve_t
		{
			__assert_size_equal__(_Cases, _Types)

			typedef typename if_else<is_index_valid(value, cases::size)>::resolve_t<typename type_at<value, _Types...>::type, _DftTp>::type type;
		};
	};
};

}

#endif//_TPLMP_SWITCH
