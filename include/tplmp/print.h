#ifndef _TPLMP_PRINT
#define _TPLMP_PRINT

/**
 * 编译时通过编译器错误信息打印类型，用于调试
 */

namespace tplmp
{
template<bool _AssertCond, typename ..._Types>
struct __ce_print_types_t
{
	typedef void see_the_following_list;
};

template<typename ..._Types>
struct __ce_print_types_t<false, _Types...>
{
private:
	/**
	 * @brief 使编译器在错误信息中打印_Types...参数包的实际推导类型
	 */
	template<typename ...>
	struct __deduced_type_list
	{
	};

public:
	typedef typename __deduced_type_list<_Types...>::see_the_following_list _;
};

/**
 * @brief 断言_AssertCond，断言失败则在错误信息中打印后面传入的全部类型
 */
//需要在namespace中声明
#define __ce_print_types__(_AssertCond, ...) template class ::tplmp::__ce_print_types_t<_AssertCond, ##__VA_ARGS__>;
/**
 * @brief 在类内打印编译错误信息，需要在类体内声明。
 * 		  GCC中格式为error: 'see_the_following_list' in 'struct tplmp::__ce_print_types_t<false, type1, type2, type3...>' does not name a type
 */
#define __ce_print_types_in__(_AssertCond, ...) typedef ::tplmp::__ce_print_types_t<_AssertCond, ##__VA_ARGS__>::see_the_following_list _;
}

#endif//_TPLMP_PRINT
