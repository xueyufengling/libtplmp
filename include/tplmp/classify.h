#ifndef _TPLMP_CLASSIFY
#define _TPLMP_CLASSIFY

#include "constexpr.h"

namespace tplmp
{
/**
 * @brief 类型的分类，必定是以下之一
 */
enum classify_type : int
{
	classify_type_unknown = -1,
	classify_type_variable = 0, //普通变量
	classify_type_function, //普通函数
	classify_type_orid_num,
	classify_type_memb_field = classify_type_orid_num, //成员字段
	classify_type_memb_function, //成员函数
};

using classify_type_variable_t = __constexpr__(classify_type::classify_type_variable);
using classify_type_function_t = __constexpr__(classify_type::classify_type_function);
using classify_type_memb_field_t = __constexpr__(classify_type::classify_type_memb_field);
using classify_type_memb_function_t = __constexpr__(classify_type::classify_type_memb_function);

/**
 * @brief 值的种类判断
 */
template<typename _Tp>
struct classify_type_of_t
{
	static const classify_type value = classify_type::classify_type_variable;
};

template<typename _RetTp, typename ... _ArgTypes>
struct classify_type_of_t<_RetTp(_ArgTypes...)>
{
	static const classify_type value = classify_type::classify_type_function;
};

template<typename _RetTp, typename ... _ArgTypes>
struct classify_type_of_t<_RetTp (*)(_ArgTypes...)>
{
	static const classify_type value = classify_type::classify_type_function;
};

template<typename _Class, typename _Tp>
struct classify_type_of_t<_Tp _Class::*>
{
	static const classify_type value = classify_type::classify_type_memb_field;
};

template<typename _Class, typename _RetTp, typename ... _ArgTypes>
struct classify_type_of_t<_RetTp (_Class::*)(_ArgTypes...)>
{
	static const classify_type value = classify_type::classify_type_memb_function;
};

template<typename _Tp>
inline constexpr classify_type classify_type_of(_Tp*) noexcept
{
	return classify_type::classify_type_variable;
}

template<typename _RetTp, typename ... _ArgTypes>
inline constexpr classify_type classify_type_of(_RetTp (*)(_ArgTypes...)) noexcept
{
	return classify_type::classify_type_function;
}

template<typename _Class, typename _Tp>
inline constexpr classify_type classify_type_of(_Tp _Class::*) noexcept
{
	return classify_type::classify_type_memb_field;
}

template<typename _Class, typename _RetTp, typename ... _ArgTypes>
inline constexpr classify_type classify_type_of(_RetTp (_Class::*)(_ArgTypes...)) noexcept
{
	return classify_type::classify_type_memb_function;
}

inline constexpr classify_type to_orid_classification(classify_type classification) noexcept
{
	return classification > classify_type::classify_type_orid_num ? (classify_type)(classification - classify_type::classify_type_orid_num) : classification;
}

inline constexpr classify_type to_memb_classification(classify_type classification) noexcept
{
	return classification < classify_type::classify_type_orid_num ? (classify_type)(classification + classify_type::classify_type_orid_num) : classification;
}

inline constexpr bool is_memb_classification(classify_type classification) noexcept
{
	return classification == classify_type::classify_type_memb_field || classification == classify_type::classify_type_memb_function;
}
}

#endif//_TPLMP_CLASSIFY
