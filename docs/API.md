# refl-serializer API Documentation

## Namespace: `refl`

### Core Types

#### `json_value`
Represents a JSON value with zero runtime allocations for primitive types.

```cpp
struct json_value {
    enum class type : uint8_t { null, bool_val, number, string, array, object };
    type t{type::null};
    
    bool b{false};
    double n{0.0};
    std::string s{};
    std::vector<json_value> arr{};
    std::vector<std::pair<std::string, json_value>> obj{};
};
```

### Functions

#### `to_json(const T& value) -> json_value`
Serialize any type to JSON value using C++26 reflection concepts.

**Parameters:**
- `value`: The value to serialize

**Returns:** `json_value` representation

**Example:**
```cpp
struct User { int id; std::string name; };
REFLECT_SERIALIZE(User)

User u{42, "Alice"};
auto j = to_json(u);  // {"id":42,"name":"Alice"}
```

#### `to_string(const json_value& j) -> std::string`
Convert JSON value to string representation with proper escaping.

### Safety Features

All string serialization includes JSON escaping to prevent injection attacks:

```cpp
std::string malicious = R"("Hello"\n"World")";
auto j = to_json(malicious);
std::string result = to_string(j);
// {"\"Hello\\n\"World\""} - Properly escaped
```

### Supported Types

| Type Category | Support | Example |
|--------------|---------|---------|
| Primitives | ✅ bool, int, int64_t, double, float | `to_json(true)`, `to_json(42.0)` |
| Strings | ✅ std::string, std::string_view, const char* | `to_json("hello")` |
| Containers | ✅ vector, array | `to_json(vector<int>{1,2,3})` |
| Optional | ✅ std::optional | `to_json(optional<int>{42})` |
| Expected | ✅ std::expected | `to_json(expected<int, error>{42})` |
| NaN/Inf | ✅ Special handling | Serialized as `null` |

## C++26 Reflection Integration

When C++26 reflection is available (`__cpp_lib_reflection >= 202311L`):

```cpp
template<typename T>
constexpr json_value serialize_struct(const T& obj) {
    json_value result;
    result.t = json_value::type::object;
    
    for (constexpr auto member : std::meta::nonstatic_data_members_of(^^T)) {
        constexpr auto name = std::meta::identifier_of(member);
        result.obj.emplace_back(
            name,
            serialize_value(obj.[:member:])
        );
    }
    return result;
}
```

## Performance Characteristics

| Operation | Complexity |
|-----------|------------|
| Serialize struct | O(n) where n = field count |
| Serialize primitive | O(1) |
| Serialize array | O(m) where m = element count |
| String output | O(total JSON size) |
| Compile-time | Reflection happens at compile time |
| Runtime | Zero overhead from reflection |