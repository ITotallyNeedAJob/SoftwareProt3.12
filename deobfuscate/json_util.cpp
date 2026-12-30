#include <string>
#include "json_util.hpp"
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <limits>
namespace b01 {
namespace json {
namespace {
constexpr std::size_t kMaxDepth = 64u;
class Reader {
public:
    Reader(const std::string& text, std::string* error)
        : text_(text), error_(error) {}
    bool document(Value& out) {
        skip_ws();
        if (!value(out, 0u)) return false;
        skip_ws();
        if (pos_ != text_.size()) return fail("trailing bytes after JSON value");
        return true;
    }
private:
    const std::string& text_;
    std::string* error_;
    std::size_t pos_ = 0u;
    bool fail(const std::string& message) {
        if (error_ != nullptr) {
            *error_ = message + " at byte " + std::to_string(pos_);
        }
        return false;
    }
    void skip_ws() noexcept {
        while (pos_ < text_.size()) {
            const char c = text_[pos_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                ++pos_;
            } else {
                break;
            }
        }
    }
    bool literal(const char* word) {
        const std::size_t n = std::string(word).size();
        if (text_.compare(pos_, n, word) != 0) return false;
        pos_ += n;
        return true;
    }
    bool value(Value& out, std::size_t depth) {
        if (depth > kMaxDepth) return fail("JSON nesting too deep");
        skip_ws();
        if (pos_ >= text_.size()) return fail("unexpected end of JSON");
        const char c = text_[pos_];
        switch (c) {
            case 'n':
                if (!literal("null")) return fail("bad null");
                out.type = Value::Type::Null;
                return true;
            case 't':
                if (!literal("true")) return fail("bad true");
                out.type = Value::Type::Bool;
                out.boolean = true;
                return true;
            case 'f':
                if (!literal("false")) return fail("bad false");
                out.type = Value::Type::Bool;
                out.boolean = false;
                return true;
            case '"':
                out.type = Value::Type::String;
                return string(out.text);
            case '[':
                out.type = Value::Type::Array;
                return array(out.array, depth + 1u);
            case '{':
                out.type = Value::Type::Object;
                return object(out.object, depth + 1u);
            default:
                if (c == '-' || (c >= '0' && c <= '9')) return number(out);
                return fail("unexpected JSON token");
        }
    }
    bool string(std::string& out) {
        if (pos_ >= text_.size() || text_[pos_] != '"') return fail("expected string");
        ++pos_;
        out.clear();
        while (pos_ < text_.size()) {
            const char c = text_[pos_++];
            if (c == '"') return true;
            if (c == '\\') {
                if (pos_ >= text_.size()) return fail("dangling escape");
                const char e = text_[pos_++];
                switch (e) {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u': {
                        if (pos_ + 4u > text_.size()) return fail("short \\u escape");
                        unsigned int cp = 0u;
                        for (int i = 0; i < 4; ++i) {
                            const char h = text_[pos_++];
                            cp <<= 4u;
                            if (h >= '0' && h <= '9') {
                                cp |= static_cast<unsigned int>(h - '0');
                            } else if (h >= 'a' && h <= 'f') {
                                cp |= static_cast<unsigned int>(h - 'a' + 10);
                            } else if (h >= 'A' && h <= 'F') {
                                cp |= static_cast<unsigned int>(h - 'A' + 10);
                            } else {
                                return fail("bad \\u escape");
                            }
                        }
                        if (cp < 0x80u) {
                            out.push_back(static_cast<char>(cp));
                        } else if (cp < 0x800u) {
                            out.push_back(static_cast<char>(0xC0u | (cp >> 6u)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        } else {
                            out.push_back(static_cast<char>(0xE0u | (cp >> 12u)));
                            out.push_back(static_cast<char>(0x80u | ((cp >> 6u) & 0x3Fu)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        }
                        break;
                    }
                    default:
                        return fail("bad string escape");
                }
                continue;
            }
            if (static_cast<unsigned char>(c) < 0x20u) return fail("control char in string");
            out.push_back(c);
        }
        return fail("unterminated string");
    }
    bool number(Value& out) {
        const std::size_t begin = pos_;
        if (pos_ < text_.size() && text_[pos_] == '-') ++pos_;
        if (pos_ >= text_.size()) return fail("bad number");
        if (text_[pos_] == '0') {
            ++pos_;
        } else if (text_[pos_] >= '1' && text_[pos_] <= '9') {
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
        } else {
            return fail("bad number");
        }
        if (pos_ < text_.size() && text_[pos_] == '.') {
            ++pos_;
            if (pos_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[pos_])))
                return fail("bad fraction");
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
        }
        if (pos_ < text_.size() && (text_[pos_] == 'e' || text_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < text_.size() && (text_[pos_] == '+' || text_[pos_] == '-')) ++pos_;
            if (pos_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[pos_])))
                return fail("bad exponent");
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
        }
        const std::string token = text_.substr(begin, pos_ - begin);
        char* end = nullptr;
        const double d = std::strtod(token.c_str(), &end);
        if (end == nullptr || *end != '\0') return fail("bad number");
        out.type = Value::Type::Number;
        out.text = token;
        (void)d;
        return true;
    }
    bool array(std::vector<Value>& out, std::size_t depth) {
        ++pos_;
        skip_ws();
        if (pos_ < text_.size() && text_[pos_] == ']') {
            ++pos_;
            return true;
        }
        for (;;) {
            Value item;
            if (!value(item, depth)) return false;
            out.push_back(std::move(item));
            skip_ws();
            if (pos_ >= text_.size()) return fail("unterminated array");
            if (text_[pos_] == ']') {
                ++pos_;
                return true;
            }
            if (text_[pos_] != ',') return fail("expected ',' in array");
            ++pos_;
        }
    }
    bool object(std::vector<std::pair<std::string, Value>>& out, std::size_t depth) {
        ++pos_;
        skip_ws();
        if (pos_ < text_.size() && text_[pos_] == '}') {
            ++pos_;
            return true;
        }
        for (;;) {
            skip_ws();
            std::string key;
            if (!string(key)) return false;
            skip_ws();
            if (pos_ >= text_.size() || text_[pos_] != ':') return fail("expected ':'");
            ++pos_;
            Value item;
            if (!value(item, depth)) return false;
            out.emplace_back(std::move(key), std::move(item));
            skip_ws();
            if (pos_ >= text_.size()) return fail("unterminated object");
            if (text_[pos_] == '}') {
                ++pos_;
                return true;
            }
            if (text_[pos_] != ',') return fail("expected ',' in object");
            ++pos_;
        }
    }
};
}
bool parse(const std::string& document, Value& out, std::string* error) {
    out = Value{};
    Reader reader(document, error);
    return reader.document(out);
}
bool integer(const Value& value, long long& out, std::string* error) {
    if (!value.is_number() && !value.is_string()) {
        if (error != nullptr) *error = "expected integer value";
        return false;
    }
    const std::string& token = value.text;
    int base = 10;
    if (token.size() > 2u && token[0] == '0' && (token[1] == 'x' || token[1] == 'X')) {
        base = 16;
    }
    errno = 0;
    char* end = nullptr;
    const long long parsed = std::strtoll(token.c_str(), &end, base);
    if (errno == ERANGE || end == nullptr || *end != '\0') {
        if (error != nullptr) *error = "integer out of range: " + token;
        return false;
    }
    out = parsed;
    return true;
}
bool u32(const Value& value, unsigned int& out, std::string* error) {
    long long parsed = 0;
    if (!integer(value, parsed, error)) return false;
    if (parsed < 0 || parsed > static_cast<long long>(0xffffffffULL)) {
        if (error != nullptr) *error = "value is not a uint32";
        return false;
    }
    out = static_cast<unsigned int>(parsed);
    return true;
}
bool read_file(const std::string& path, std::string& out, std::string* error) {
    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        if (error != nullptr) *error = "cannot open file: " + path;
        return false;
    }
    out.assign(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>());
    if (stream.bad()) {
        if (error != nullptr) *error = "read failed: " + path;
        return false;
    }
    return true;
}
}
}
