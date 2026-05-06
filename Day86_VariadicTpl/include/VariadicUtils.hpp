#ifndef VARIADIC_UTILS_HPP
#define VARIADIC_UTILS_HPP

#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <memory>
#include <utility>

// ============================================================================
// Basic Variadic Print (Recursive Style)
// ============================================================================

namespace recursive {
    // Base case - no arguments
    inline void print() {
        std::cout << "\n";
    }

    // Recursive case - one or more arguments
    template <typename T, typename... Rest>
    void print(T&& first, Rest&&... rest) {
        std::cout << first;
        if constexpr (sizeof...(rest) > 0) {
            std::cout << " ";
        }
        print(std::forward<Rest>(rest)...);
    }
}


// ============================================================================
// Fold Expression Utilities (C++17)
// ============================================================================

namespace folds {
    /**
     * TODO: Implement these using fold expressions
     */
    
    // Sum all arguments
    template <typename... Args>
    auto sum(Args... args) {
        return (args + ...);  // Unary right fold
    }
    
    // Product of all arguments
    template <typename... Args>
    auto product(Args... args) {
        return (args * ...);
    }
    
    // Check if all arguments are true
    template <typename... Args>
    bool all_true(Args... args) {
        return (true && ... && args);  // Binary left fold (handles empty)
    }
    
    // Check if any argument is true
    template <typename... Args>
    bool any_true(Args... args) {
        return (false || ... || args);
    }
    
    // Count how many arguments are true
    template <typename... Args>
    int count_true(Args... args) {
        return (0 + ... + (args ? 1 : 0));
    }
    
    // Print all with separator using fold
    template <typename... Args>
    void print_sep(const std::string& sep, Args&&... args) {
        bool first = true;
        auto print_one = [&](auto&& arg) {
            if (!first) std::cout << sep;
            std::cout << arg;
            first = false;
        };
        (print_one(std::forward<Args>(args)), ...);
        std::cout << "\n";
    }
    
    // Maximum of all arguments
    template <typename T, typename... Rest>
    auto maximum(T first, Rest... rest) {
        if constexpr (sizeof...(rest) == 0) {
            return first;
        } else {
            auto rest_max = maximum(rest...);
            return first > rest_max ? first : rest_max;
        }
    }
    
    // Minimum using fold (clever trick)
    template <typename T, typename... Rest>
    auto minimum(T first, Rest... rest) {
        T result = first;
        ((result = rest < result ? rest : result), ...);
        return result;
    }
}


// ============================================================================
// Type-Safe Printf Implementation
// ============================================================================

namespace safe_printf {
    /**
     * Simple type-safe printf replacement
     * Uses {} as placeholder
     */
    
    inline void format_impl(std::ostream& os, const char* fmt) {
        while (*fmt) {
            if (*fmt == '{' && *(fmt + 1) == '}') {
                throw std::runtime_error("Too few arguments for format string");
            }
            os << *fmt++;
        }
    }
    
    template <typename T, typename... Rest>
    void format_impl(std::ostream& os, const char* fmt, T&& first, Rest&&... rest) {
        while (*fmt) {
            if (*fmt == '{' && *(fmt + 1) == '}') {
                os << first;
                format_impl(os, fmt + 2, std::forward<Rest>(rest)...);
                return;
            }
            os << *fmt++;
        }
        throw std::runtime_error("Too many arguments for format string");
    }
    
    template <typename... Args>
    std::string format(const char* fmt, Args&&... args) {
        std::ostringstream oss;
        format_impl(oss, fmt, std::forward<Args>(args)...);
        return oss.str();
    }
    
    template <typename... Args>
    void printf(const char* fmt, Args&&... args) {
        std::cout << format(fmt, std::forward<Args>(args)...);
    }
}


// ============================================================================
// Simple Tuple Implementation
// ============================================================================

namespace simple_tuple {
    // Base case - empty tuple
    template <typename... Types>
    struct Tuple {};
    
    // Recursive case - stores first element, inherits rest
    template <typename T, typename... Rest>
    struct Tuple<T, Rest...> : Tuple<Rest...> {
        T value;
        
        Tuple() = default;
        
        template <typename U, typename... UArgs>
        explicit Tuple(U&& v, UArgs&&... args)
            : Tuple<Rest...>(std::forward<UArgs>(args)...)
            , value(std::forward<U>(v)) {}
    };
    
    // Get element by index
    template <size_t I, typename T, typename... Rest>
    auto& get_impl(Tuple<T, Rest...>& tuple) {
        if constexpr (I == 0) {
            return tuple.value;
        } else {
            return get_impl<I - 1>(static_cast<Tuple<Rest...>&>(tuple));
        }
    }
    
    template <size_t I, typename... Types>
    auto& get(Tuple<Types...>& tuple) {
        static_assert(I < sizeof...(Types), "Index out of bounds");
        return get_impl<I>(tuple);
    }
    
    // Make tuple helper
    template <typename... Args>
    auto make_tuple(Args&&... args) {
        return Tuple<std::decay_t<Args>...>(std::forward<Args>(args)...);
    }
}


// ============================================================================
// Variadic Factory Function
// ============================================================================

namespace factory {
    /**
     * Create any object with perfect forwarding of constructor arguments
     */
    template <typename T, typename... Args>
    std::unique_ptr<T> make_unique(Args&&... args) {
        return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
    }
    
    template <typename T, typename... Args>
    T* create_raw(Args&&... args) {
        return new T(std::forward<Args>(args)...);
    }
    
    // In-place construction helper
    template <typename T, typename... Args>
    T create_value(Args&&... args) {
        return T(std::forward<Args>(args)...);
    }
}


// ============================================================================
// Compile-Time Size Utilities
// ============================================================================

namespace pack_utils {
    // Get number of elements
    template <typename... Args>
    constexpr size_t count() {
        return sizeof...(Args);
    }
    
    // Check if pack is empty
    template <typename... Args>
    constexpr bool is_empty() {
        return sizeof...(Args) == 0;
    }
    
    // Check if all types are the same
    template <typename T, typename... Rest>
    constexpr bool all_same() {
        return (std::is_same_v<T, Rest> && ...);
    }
    
    // Check if type is in pack
    template <typename T, typename... Pack>
    constexpr bool contains() {
        return (std::is_same_v<T, Pack> || ...);
    }
}

#endif // VARIADIC_UTILS_HPP
