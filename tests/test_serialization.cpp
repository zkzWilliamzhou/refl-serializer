// test_serialization.cpp - refl-serializer test suite
// Build: g++ -std=c++2c -I../include test_serialization.cpp -o test

#include <refl-serializer.hpp>
#include <cassert>
#include <iostream>
#include <cmath>

using namespace refl;

// Test struct
struct Person {
    int id;
    std::string name;
    std::string email;
    bool active = true;
};

REFLECT_SERIALIZE(Person)

void test_primitive_bool() {
    json_value j = to_json(true);
    assert(j.t == json_value::type::bool_val);
    assert(j.b == true);
    assert(to_string(j) == "true");
    std::cout << "✓ test_primitive_bool passed\n";
}

void test_primitive_int() {
    json_value j = to_json(42);
    assert(j.t == json_value::type::number);
    assert(j.n == 42.0);
    assert(to_string(j) == "42");
    std::cout << "✓ test_primitive_int passed\n";
}

void test_primitive_double() {
    json_value j = to_json(3.14159);
    assert(j.t == json_value::type::number);
    std::string s = to_string(j);
    assert(!s.empty());
    std::cout << "✓ test_primitive_double passed\n";
}

void test_primitive_string() {
    json_value j = to_json("hello world");
    assert(j.t == json_value::type::string);
    assert(j.s == "hello world");
    std::cout << "✓ test_primitive_string passed\n";
}

void test_string_json_injection_prevention() {
    // Test JSON injection prevention
    std::string malicious = R"("Hello"\n"World")";
    json_value j = to_json(malicious);
    std::string result = to_string(j);
    
    // Should be properly escaped
    assert(result.find("\\\"") != std::string::npos);
    assert(result.find("\\n") != std::string::npos);
    std::cout << "✓ test_string_json_injection_prevention passed\n";
}

void test_null_handling() {
    json_value j;
    assert(j.t == json_value::type::null);
    assert(to_string(j) == "null");
    std::cout << "✓ test_null_handling passed\n";
}

void test_array_integers() {
    std::vector<int> arr{1, 2, 3, 4, 5};
    json_value j = to_json(arr);
    assert(j.t == json_value::type::array);
    assert(j.arr.size() == 5);
    std::string s = to_string(j);
    assert(s == "[1,2,3,4,5]");
    std::cout << "✓ test_array_integers passed\n";
}

void test_array_strings() {
    std::vector<std::string> arr{"a", "b", "c"};
    json_value j = to_json(arr);
    assert(j.t == json_value::type::array);
    assert(j.arr.size() == 3);
    std::string s = to_string(j);
    assert(s.find("\"a\"") != std::string::npos);
    std::cout << "✓ test_array_strings passed\n";
}

void test_json_float_values() {
    // Test special float values
    json_value nan_j = to_json(std::nan(""));
    assert(nan_j.t == json_value::type::number);
    
    json_value inf_j = to_json(INFINITY);
    assert(inf_j.t == json_value::type::number);
    
    double neg_inf = -INFINITY;
    json_value neg_inf_j = to_json(neg_inf);
    assert(neg_inf_j.t == json_value::type::number);
    
    std::cout << "✓ test_json_float_values passed\n";
}

void main() {
    std::cout << "=== refl-serializer Test Suite v2.0 ===\n\n";
    
    test_primitive_bool();
    test_primitive_int();
    test_primitive_double();
    test_primitive_string();
    test_string_json_injection_prevention();
    test_null_handling();
    test_array_integers();
    test_array_strings();
    test_json_float_values();
    
    std::cout << "\n=== All tests passed! ===\n";
}