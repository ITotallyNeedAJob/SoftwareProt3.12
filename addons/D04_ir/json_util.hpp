#pragma once
#include <cstddef>
#include <string>
#include <utility>
#include <vector>
namespace b01 {
namespace json {
struct Value {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolean = false;
    std::string text;
    std::vector<Value> array;
    std::vector<std::pair<std::string, Value>> object;
    bool is_null() const noexcept { return type == Type::Null; }
    bool is_bool() const noexcept { return type == Type::Bool; }
    bool is_number() const noexcept { return type == Type::Number; }
    bool is_string() const noexcept { return type == Type::String; }
    bool is_array() const noexcept { return type == Type::Array; }
    bool is_object() const noexcept { return type == Type::Object; }
    const Value* find(const std::string& key) const noexcept {
        if (type != Type::Object) return nullptr;
        for (const auto& kv : object) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }
};
bool parse(const std::string& document, Value& out, std::string* error);
bool integer(const Value& value, long long& out, std::string* error);
bool u32(const Value& value, unsigned int& out, std::string* error);
bool read_file(const std::string& path, std::string& out, std::string* error);
}
}
