#ifndef TYPE_TRAITS_UTILS_HPP
#define TYPE_TRAITS_UTILS_HPP

#include <type_traits>
#include <string>

/**
 * Custom type traits examples
 */

// ============================================================================
// Helper for static_assert that depends on template parameter
// ============================================================================
template <typename>
inline constexpr bool always_false = false;


// ============================================================================
// Custom: is_string trait
// ============================================================================

// Primary template - default false
template <typename T>
struct is_string : std::false_type {};

// Specialization for std::string
template <>
struct is_string<std::string> : std::true_type {};

// Specialization for const char*
template <>
struct is_string<const char*> : std::true_type {};

// Specialization for char arrays
template <size_t N>
struct is_string<char[N]> : std::true_type {};

// Helper variable template (C++14)
template <typename T>
inline constexpr bool is_string_v = is_string<T>::value;


// ============================================================================
// Custom: has_size trait (detects if type has .size() method)
// ============================================================================

/**
 * TODO: Understand this pattern
 * 
 * This uses SFINAE with std::void_t:
 * - Primary template defaults to false
 * - Specialization uses void_t with decltype
 * - If the expression inside void_t is valid, specialization matches
 * - If invalid (no .size()), substitution fails, primary template used
 */

// Primary template - no size() method
template <typename T, typename = void>
struct has_size : std::false_type {};

// Specialization - has size() method
template <typename T>
struct has_size<T, std::void_t<decltype(std::declval<T>().size())>>
    : std::true_type {};

template <typename T>
inline constexpr bool has_size_v = has_size<T>::value;


// ============================================================================
// Custom: has_push_back trait
// ============================================================================

template <typename T, typename = void>
struct has_push_back : std::false_type {};

template <typename T>
struct has_push_back<T, std::void_t<
    decltype(std::declval<T>().push_back(std::declval<typename T::value_type>()))
>> : std::true_type {};

template <typename T>
inline constexpr bool has_push_back_v = has_push_back<T>::value;


// ============================================================================
// Custom: is_container trait (has begin, end, size)
// ============================================================================

template <typename T, typename = void>
struct is_container : std::false_type {};

template <typename T>
struct is_container<T, std::void_t<
    decltype(std::declval<T>().begin()),
    decltype(std::declval<T>().end()),
    decltype(std::declval<T>().size())
>> : std::true_type {};

template <typename T>
inline constexpr bool is_container_v = is_container<T>::value;


// ============================================================================
// Custom: is_streamable trait (can be output with <<)
// ============================================================================

template <typename T, typename = void>
struct is_streamable : std::false_type {};

template <typename T>
struct is_streamable<T, std::void_t<
    decltype(std::declval<std::ostream&>() << std::declval<T>())
>> : std::true_type {};

template <typename T>
inline constexpr bool is_streamable_v = is_streamable<T>::value;


// ============================================================================
// Type selection based on condition
// ============================================================================

/**
 * Select between two types based on a compile-time condition
 * (This is what std::conditional does)
 */
template <bool Condition, typename TrueType, typename FalseType>
struct select_type {
    using type = TrueType;
};

template <typename TrueType, typename FalseType>
struct select_type<false, TrueType, FalseType> {
    using type = FalseType;
};

template <bool Condition, typename TrueType, typename FalseType>
using select_type_t = typename select_type<Condition, TrueType, FalseType>::type;


// ============================================================================
// Remove all cv-qualifiers and references
// ============================================================================

template <typename T>
struct remove_cvref {
    using type = std::remove_cv_t<std::remove_reference_t<T>>;
};

template <typename T>
using remove_cvref_t = typename remove_cvref<T>::type;
// Note: C++20 has std::remove_cvref


// ============================================================================
// Check if type is one of several types
// ============================================================================

template <typename T, typename... Types>
struct is_one_of : std::disjunction<std::is_same<T, Types>...> {};

template <typename T, typename... Types>
inline constexpr bool is_one_of_v = is_one_of<T, Types...>::value;

// Usage: is_one_of_v<T, int, long, short> - true if T is any of those

#endif // TYPE_TRAITS_UTILS_HPP
