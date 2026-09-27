#ifndef _TPLMP_ASSERT
#define _TPLMP_ASSERT

#define __assert_classification_equal__(classification1, classification2) static_assert(classification1 == classification2, "classification '" #classification1 "' and '" #classification2 "' not equal");

#define __assert_size_equal__(pack1, pack2) static_assert(sizeof...(pack1) == sizeof...(pack2), "size of '" #pack1 "' and '" #pack2 "' not equal");

#define __assert_type_equal__(type1, type2) static_assert(::tplmp::type_equal<type1, type2>::value, "type '" #type1 "' and '" #type2 "' not equal");

#define __assert_index_valid__(index, length) static_assert(index >=0 && index < length, "index '" #index "' is out of length '" #length "'");

#define __assert_list_index_valid__(index, pack) static_assert(index >=0 && index < sizeof...(pack), "index '" #index "' is out of length of list '" #pack "'");

#define __assert_not_impl__(...) static_assert(false, "specialization of '" #__VA_ARGS__ "' not implemented");

#define __assert_gt__(value1, value2) static_assert(value1 > value2, "'" #value1 "' should be greater than '" #value2 "'");

#define __assert_lt__(value1, value2) static_assert(value1 < value2, "'" #value1 "' should be less than '" #value2 "'");

#endif//_TPLMP_ASSERT
