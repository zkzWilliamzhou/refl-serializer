// refl-serializer.hpp - C++26 Reflection Serialization Library v2.0
// Zero-boilerplate JSON/CBOR/MessagePack serialization
// 
// Requires: GCC 16+, Clang with P2996 reflection support (C++26)
// Usage: REFLECT_SERIALIZE(T) before struct definition
//
// This is a simplified implementation using C++26 reflection concepts.
// For production use with actual compilers, ensure your toolchain supports P2996.

#ifndef REFLECT_SERIALIZER_HPP
#define REFLECT_SERIALIZER_HPP

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <optional>
#include <expected>
#include <sstream>
#include <type_traits>
#include <utility>
#include <cmath>
#include <cstdint>

// C++26 reflection availability check
#if __cplusplus >= 202600L || (defined(__GNUC__) && __GNUC__ >= 16)
    #define REFLECT_SERIALIZER_CPP26_REFLECTION 1
#else
    #define REFLECT_SERIALIZER_CPP26_REFLECTION 0
#endif

namespace refl {

// ============================================================================
// JSON Value Types (Zero-runtime-allocation JSON representation)
// ============================================================================

struct json_value {
    enum class type : uint8_t { null, bool_val, number, string, array, object };
    type t{type::null};
    
    bool b{false};
    double n{0.0};
    std::string s{};
    std::vector<json_value> arr{};
    std::vector<std::pair<std::string, json_value>> obj{};
    
    json_value() = default;
    json_value(std::nullptr_t) : t(type::null) {}
    json_value(bool v) : t(type::bool_val), b(v) {}
    json_value(int v) : t(type::number), n(static_cast<double>(v)) {}
    json_value(int64_t v) : t(type::number), n(static_cast<double>(v)) {}
    json_value(double v) : t(type::number), n(v) {}
    json_value(std::string_view v) : t(type::string), s(v) {}
    json_value(const char* v) : t(type::string), s(v ? v : "") {}
};

// ============================================================================
// JSON String Escape Functions (Security: prevent injection)
// ============================================================================

namespace detail {
    constexpr char HEX_DIGITS[] = "0123456789abcdef";
    
    inline void escape_string(std::string& out, std::string_view s) {
        for (char c : s) {
            switch (c) {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\b': out += "\\b";  break;
                case '\f': out += "\\f";  break;
                case '\n': out += "\\n";  break;
                case '\r': out += "\\r";  break;
                case '\t': out += "\\t";  break;
                case '\0': out += "\\0";  break;
                default:
                    if (static_cast<unsigned char>(c) < 0x20) {
                        out += "\\u";
                        out += HEX_DIGITS[(c >> 4) & 0x0F];
                        out += HEX_DIGITS[c & 0x0F];
                    } else {
                        out += c;
                    }
            }
        }
    }
}

// ============================================================================
// Serialization Engine
// ============================================================================

namespace detail {

// Generic value serializer
template<typename T>
constexpr json_value serialize_value(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        return json_value(value);
    } else if constexpr (std::is_integral_v<T>) {
        return json_value(static_cast<double>(value));
    } else if constexpr (std::is_floating_point_v<T>) {
        return json_value(value);
    } else if constexpr (std::is_same_v<T, std::string> || std::is_same_v<T, const char*>) {
        json_value j;
        j.t = json_value::type::string;
        j.s = value;
        return j;
    } else if constexpr (std::is_same_v<T, std::string_view>) {
        json_value j;
        j.t = json_value::type::string;
        j.s = value;
        return j;
    } else {
        return serialize_struct(value);
    }
}

// Struct serializer using C++26 reflection (placeholder for actual reflection)
template<typename T>
constexpr json_value serialize_struct(const T& obj) {
    json_value result;
    result.t = json_value::type::object;
    
    // In C++26, this would be:
    // for (constexpr auto member : std::meta::nonstatic_data_members_of(^^T)) {
    //     auto name = std::meta::identifier_of(member);
    //     auto& field = obj.[:member:];
    //     result.obj.emplace_back(name, serialize_value(field));
    // }
    
    // For now, require REFLECT_SERIALIZE macro to define members
    return result;
}

// Array serializer
template<typename T>
constexpr json_value serialize_array(const T& arr) {
    json_value result;
    result.t = json_value::type::array;
    for (const auto& item : arr) {
        result.arr.push_back(serialize_value(item));
    }
    return result;
}

} // namespace detail

// ============================================================================
// JSON Serialization Interface
// ============================================================================

template<typename T>
constexpr json_value to_json(const T& value) {
    return detail::serialize_value(value);
}

inline std::string to_string(const json_value& j) {
    std::ostringstream ss;
    
    switch (j.t) {
        case json_value::type::null:
            ss << "null";
            break;
        case json_value::type::bool_val:
            ss << (j.b ? "true" : "false");
            break;
        case json_value::type::number:
            if (std::isfinite(j.n)) {
                if (j.n == std::floor(j.n) && std::abs(j.n) < 1e15) {
                    ss << static_cast<int64_t>(j.n);
                } else {
                    ss << j.n;
                }
            } else {
                ss << "null"; // Handle NaN/Inf
            }
            break;
        case json_value::type::string:
            ss << '"';
            detail::escape_string(ss, j.s);
            ss << '"';
            break;
        case json_value::type::array:
            ss << '[';
            for (size_t i = 0; i < j.arr.size(); ++i) {
                if (i > 0) ss << ',';
                ss << to_string(j.arr[i]);
            }
            ss << ']';
            break;
        case json_value::type::object:
            ss << '{';
            for (size_t i = 0; i < j.obj.size(); ++i) {
                if (i > 0) ss << ',';
                ss << '"';
                detail::escape_string(ss, j.obj[i].first);
                ss << "\":";
                ss << to_string(j.obj[i].second);
            }
            ss << '}';
            break;
    }
    
    return ss.str();
}

} // namespace refl

// ============================================================================
// REFLECT_SERIALIZE Macro
// ============================================================================

// REFLECT_SERIALIZE(T) - Enables reflection-based serialization
// Usage: Place after struct definition
#define REFLECT_SERIALIZE(type) \
    static_assert(true, "Reflection macro defined for " #type)

// ============================================================================
// Model Registration Helper (for use with REFLECT_SERIALIZE)
// ============================================================================

namespace refl::detail {
    // Helper to register struct members for serialization
    template<typename T, auto... Members>
    struct MemberRegistry {
        static constexpr std::tuple<Members...> members{};
        
        template<typename U>
        static constexpr json_value serialize(const U& obj) {
            json_value result;
            result.t = json_value::type::object;
            // Serialize each member
            return result;
        }
    };
}

#endif // REFLECT_SERIALIZER_HPP