#include "TinyJson.h"
#include <cmath>
#include <cstring>
#include <sstream>
#include <vector>
#include <unordered_map>

namespace TinyJson {

// Null value implementation
class JsonValueNull final : public IJsonValue {
public:
    IJsonValue* clone() const override { return CreateNull(); }
    std::string toString() const override { return "null"; }
    bool isNull() const override { return true; }
    bool isBool() const override { return false; }
    bool isNumber() const override { return false; }
    bool isString() const override { return false; }
    bool isArray() const override { return false; }
    bool isObject() const override { return false; }
    bool getBoolValue(bool& ok) const override { ok = false; return false; }
    double getNumberValue(bool& ok) const override { ok = false; return 0.0; }
    const std::string& getStringValue(bool& ok) const override { ok = false; static std::string empty; return empty; }
    IJsonArray* getArrayValue() override { return nullptr; }
    const IJsonArray* getArrayValue() const override { return nullptr; }
    IJsonObject* getObjectValue() override { return nullptr; }
    const IJsonObject* getObjectValue() const override { return nullptr; }
};

// Bool value implementation
class JsonValueBool final : public IJsonValue {
    bool value;
public:
    JsonValueBool(bool v) : value(v) {}
    IJsonValue* clone() const override { return CreateBool(value); }
    std::string toString() const override { return value ? "true" : "false"; }
    bool isNull() const override { return false; }
    bool isBool() const override { return true; }
    bool isNumber() const override { return false; }
    bool isString() const override { return false; }
    bool isArray() const override { return false; }
    bool isObject() const override { return false; }
    bool getBoolValue(bool& ok) const override { ok = true; return value; }
    double getNumberValue(bool& ok) const override { ok = false; return 0.0; }
    const std::string& getStringValue(bool& ok) const override { ok = false; static std::string empty; return empty; }
    IJsonArray* getArrayValue() override { return nullptr; }
    const IJsonArray* getArrayValue() const override { return nullptr; }
    IJsonObject* getObjectValue() override { return nullptr; }
    const IJsonObject* getObjectValue() const override { return nullptr; }
};

// Number value implementation
class JsonValueNumber final : public IJsonValue {
    double value;
public:
    JsonValueNumber(double v) : value(v) {}
    IJsonValue* clone() const override { return CreateNumber(value); }
    std::string toString() const override { return std::to_string(value); }
    bool isNull() const override { return false; }
    bool isBool() const override { return false; }
    bool isNumber() const override { return true; }
    bool isString() const override { return false; }
    bool isArray() const override { return false; }
    bool isObject() const override { return false; }
    bool getBoolValue(bool& ok) const override { ok = false; return false; }
    double getNumberValue(bool& ok) const override { ok = true; return value; }
    const std::string& getStringValue(bool& ok) const override { ok = false; static std::string empty; return empty; }
    IJsonArray* getArrayValue() override { return nullptr; }
    const IJsonArray* getArrayValue() const override { return nullptr; }
    IJsonObject* getObjectValue() override { return nullptr; }
    const IJsonObject* getObjectValue() const override { return nullptr; }
};

// String value implementation
class JsonValueString final : public IJsonValue {
    std::string value;
public:
    JsonValueString(const std::string& v) : value(v) {}
    JsonValueString(std::string&& v) : value(std::move(v)) {}
    IJsonValue* clone() const override { return CreateString(value); }
    std::string toString() const override {
        std::string result = "\"";
        for (char c : value) {
            switch (c) {
                case '"':  result += "\\\""; break;
                case '\\': result += "\\\\"; break;
                case '\b': result += "\\b"; break;
                case '\f': result += "\\f"; break;
                case '\n': result += "\\n"; break;
                case '\r': result += "\\r"; break;
                case '\t': result += "\\t"; break;
                default:   result += c; break;
            }
        }
        result += "\"";
        return result;
    }
    bool isNull() const override { return false; }
    bool isBool() const override { return false; }
    bool isNumber() const override { return false; }
    bool isString() const override { return true; }
    bool isArray() const override { return false; }
    bool isObject() const override { return false; }
    bool getBoolValue(bool& ok) const override { ok = false; return false; }
    double getNumberValue(bool& ok) const override { ok = false; return 0.0; }
    const std::string& getStringValue(bool& ok) const override { ok = true; return value; }
    IJsonArray* getArrayValue() override { return nullptr; }
    const IJsonArray* getArrayValue() const override { return nullptr; }
    IJsonObject* getObjectValue() override { return nullptr; }
    const IJsonObject* getObjectValue() const override { return nullptr; }
};

// Array implementation
class JsonArrayImpl final : public IJsonArray {
    std::vector<std::unique_ptr<IJsonValue>> values;
public:
    IJsonArray* clone() const override {
        auto arr = CreateArrayImpl();
        for (auto& v : values) {
            arr->add(v->clone());
        }
        return arr;
    }
    std::string toString() const override {
        std::ostringstream ss;
        ss << "[";
        for (size_t i = 0; i < values.size(); ++i) {
            if (i > 0) ss << ",";
            ss << values[i]->toString();
        }
        ss << "]";
        return ss.str();
    }
    size_t getSize() const override { return values.size(); }
    bool isEmpty() const override { return values.empty(); }
    IJsonValue* at(size_t index) override {
        return index < values.size() ? values[index].get() : nullptr;
    }
    const IJsonValue* at(size_t index) const override {
        return index < values.size() ? values[index].get() : nullptr;
    }
    void add(IJsonValue* value) override {
        values.push_back(std::unique_ptr<IJsonValue>(value));
    }
    void clear() override { values.clear(); }
    IJsonValue* operator[](size_t index) override { return at(index); }
    const IJsonValue* operator[](size_t index) const override { return at(index); }
};

// Object implementation
class JsonObjectImpl final : public IJsonObject {
    std::unordered_map<std::string, std::unique_ptr<IJsonValue>> pairs;
public:
    IJsonObject* clone() const override {
        auto obj = CreateObjectImpl();
        for (auto& p : pairs) {
            obj->set(p.first, p.second->clone());
        }
        return obj;
    }
    std::string toString() const override {
        std::ostringstream ss;
        ss << "{";
        bool first = true;
        for (auto& p : pairs) {
            if (!first) ss << ",";
            first = false;
            ss << "\"" << p.first << "\":" << p.second->toString();
        }
        ss << "}";
        return ss.str();
    }
    size_t getSize() const override { return pairs.size(); }
    bool isEmpty() const override { return pairs.empty(); }
    IJsonValue* at(const std::string& key) override {
        auto it = pairs.find(key);
        return it != pairs.end() ? it->second.get() : nullptr;
    }
    const IJsonValue* at(const std::string& key) const override {
        auto it = pairs.find(key);
        return it != pairs.end() ? it->second.get() : nullptr;
    }
    void set(const std::string& key, IJsonValue* value) override {
        pairs[key] = std::unique_ptr<IJsonValue>(value);
    }
    bool hasKey(const std::string& key) const override {
        return pairs.find(key) != pairs.end();
    }
    void remove(const std::string& key) override {
        pairs.erase(key);
    }
    void clear() override { pairs.clear(); }
    IJsonValue* operator[](const std::string& key) override { return at(key); }
};

// JSON Array value wrapper
class JsonValueArray final : public IJsonValue {
    std::unique_ptr<IJsonArray> array;
public:
    JsonValueArray(IJsonArray* arr) : array(arr ? arr : CreateArrayImpl()) {}
    IJsonValue* clone() const override { return CreateArray(array->clone()); }
    std::string toString() const override { return array->toString(); }
    bool isNull() const override { return false; }
    bool isBool() const override { return false; }
    bool isNumber() const override { return false; }
    bool isString() const override { return false; }
    bool isArray() const override { return true; }
    bool isObject() const override { return false; }
    bool getBoolValue(bool& ok) const override { ok = false; return false; }
    double getNumberValue(bool& ok) const override { ok = false; return 0.0; }
    const std::string& getStringValue(bool& ok) const override { ok = false; static std::string empty; return empty; }
    IJsonArray* getArrayValue() override { return array.get(); }
    const IJsonArray* getArrayValue() const override { return array.get(); }
    IJsonObject* getObjectValue() override { return nullptr; }
    const IJsonObject* getObjectValue() const override { return nullptr; }
};

// JSON Object value wrapper
class JsonValueObject final : public IJsonValue {
    std::unique_ptr<IJsonObject> object;
public:
    JsonValueObject(IJsonObject* obj) : object(obj ? obj : CreateObjectImpl()) {}
    IJsonValue* clone() const override { return CreateObject(object->clone()); }
    std::string toString() const override { return object->toString(); }
    bool isNull() const override { return false; }
    bool isBool() const override { return false; }
    bool isNumber() const override { return false; }
    bool isString() const override { return false; }
    bool isArray() const override { return false; }
    bool isObject() const override { return true; }
    bool getBoolValue(bool& ok) const override { ok = false; return false; }
    double getNumberValue(bool& ok) const override { ok = false; return 0.0; }
    const std::string& getStringValue(bool& ok) const override { ok = false; static std::string empty; return empty; }
    IJsonArray* getArrayValue() override { return nullptr; }
    const IJsonArray* getArrayValue() const override { return nullptr; }
    IJsonObject* getObjectValue() override { return object.get(); }
    const IJsonObject* getObjectValue() const override { return object.get(); }
};

// JSON Document implementation
class JsonDocumentImpl final : public IJsonDocument {
    std::unique_ptr<IJsonValue> root;
    bool valid;

public:
    JsonDocumentImpl() : valid(false) {}

    IJsonValue* getRoot() override { return root.get(); }
    const IJsonValue* getRoot() const override { return root.get(); }
    bool isValid() const override { return valid; }
    std::string toString() const override {
        return root ? root->toString() : "";
    }

    void setRoot(IJsonValue* val) {
        root.reset(val);
    }

    ParseRes parse(const char* json, size_t len);

private:
    ParseRes parseValue(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseString(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseNumber(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseArray(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseObject(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseBool(const char*& p, size_t& remaining, IJsonValue*& value);
    ParseRes parseNull(const char*& p, size_t& remaining, IJsonValue*& value);
    void skipBlanks(const char*& p, size_t& remaining);
};

void JsonDocumentImpl::skipBlanks(const char*& p, size_t& remaining) {
    while (remaining > 0 && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) {
        ++p;
        --remaining;
    }
}

ParseRes JsonDocumentImpl::parseNull(const char*& p, size_t& remaining, IJsonValue*& value) {
    if (remaining < 4) return ParseRes::INVALID;
    if (strncmp(p, "null", 4) == 0) {
        value = CreateNull();
        p += 4;
        remaining -= 4;
        return ParseRes::OK;
    }
    return ParseRes::INVALID;
}

ParseRes JsonDocumentImpl::parseBool(const char*& p, size_t& remaining, IJsonValue*& value) {
    if (remaining >= 4 && strncmp(p, "true", 4) == 0) {
        value = CreateBool(true);
        p += 4;
        remaining -= 4;
        return ParseRes::OK;
    }
    if (remaining >= 5 && strncmp(p, "false", 5) == 0) {
        value = CreateBool(false);
        p += 5;
        remaining -= 5;
        return ParseRes::OK;
    }
    return ParseRes::INVALID;
}

ParseRes JsonDocumentImpl::parseNumber(const char*& p, size_t& remaining, IJsonValue*& value) {
    const char* start = p;

    if (*p == '-') { ++p; --remaining; }
    if (remaining == 0 || (*p < '0' || *p > '9')) return ParseRes::INVALID;

    if (*p == '0') {
        ++p; --remaining;
    } else {
        while (remaining > 0 && *p >= '0' && *p <= '9') {
            ++p; --remaining;
        }
    }

    if (remaining > 0 && *p == '.') {
        ++p; --remaining;
        if (remaining == 0 || *p < '0' || *p > '9') return ParseRes::INVALID;
        while (remaining > 0 && *p >= '0' && *p <= '9') {
            ++p; --remaining;
        }
    }

    if (remaining > 0 && (*p == 'e' || *p == 'E')) {
        ++p; --remaining;
        if (remaining > 0 && (*p == '+' || *p == '-')) {
            ++p; --remaining;
        }
        if (remaining == 0 || *p < '0' || *p > '9') return ParseRes::INVALID;
        while (remaining > 0 && *p >= '0' && *p <= '9') {
            ++p; --remaining;
        }
    }

    std::string numStr(start, p - start);
    char* endptr = nullptr;
    double result = strtod(numStr.c_str(), &endptr);

    if (endptr != numStr.c_str() + numStr.size()) return ParseRes::INVALID;
    if (result == HUGE_VAL || result == -HUGE_VAL) return ParseRes::NUMBER_TOO_BIG;

    value = CreateNumber(result);
    return ParseRes::OK;
}

ParseRes JsonDocumentImpl::parseString(const char*& p, size_t& remaining, IJsonValue*& value) {
    if (remaining == 0 || *p != '"') return ParseRes::INVALID;
    ++p; --remaining;

    std::string str;
    while (remaining > 0 && *p != '"') {
        if (*p == '\\') {
            ++p; --remaining;
            if (remaining == 0) return ParseRes::INVALID;
            switch (*p) {
                case '"':  str += '"'; break;
                case '\\': str += '\\'; break;
                case '/':  str += '/'; break;
                case 'b':  str += '\b'; break;
                case 'f':  str += '\f'; break;
                case 'n':  str += '\n'; break;
                case 'r':  str += '\r'; break;
                case 't':  str += '\t'; break;
                case 'u': {
                    ++p; --remaining;
                    if (remaining < 4) return ParseRes::INVALID;
                    unsigned int codepoint = 0;
                    for (int i = 0; i < 4; ++i) {
                        char c = *p;
                        if (c >= '0' && c <= '9') codepoint = (codepoint << 4) | (c - '0');
                        else if (c >= 'a' && c <= 'f') codepoint = (codepoint << 4) | (c - 'a' + 10);
                        else if (c >= 'A' && c <= 'F') codepoint = (codepoint << 4) | (c - 'A' + 10);
                        else return ParseRes::INVALID;
                        ++p; --remaining;
                    }
                    if (codepoint < 0x80) str += (char)codepoint;
                    else if (codepoint < 0x800) {
                        str += (char)(0xC0 | (codepoint >> 6));
                        str += (char)(0x80 | (codepoint & 0x3F));
                    } else {
                        str += (char)(0xE0 | (codepoint >> 12));
                        str += (char)(0x80 | ((codepoint >> 6) & 0x3F));
                        str += (char)(0x80 | (codepoint & 0x3F));
                    }
                    continue;
                }
                default: return ParseRes::INVALID;
            }
        } else {
            str += *p;
        }
        ++p; --remaining;
    }

    if (remaining == 0 || *p != '"') return ParseRes::INVALID;
    ++p; --remaining;

    value = CreateString(std::move(str));
    return ParseRes::OK;
}

ParseRes JsonDocumentImpl::parseArray(const char*& p, size_t& remaining, IJsonValue*& value) {
    if (remaining == 0 || *p != '[') return ParseRes::INVALID;
    ++p; --remaining;

    auto arr = CreateArrayImpl();

    skipBlanks(p, remaining);
    if (remaining > 0 && *p == ']') {
        ++p; --remaining;
        value = CreateArray(arr);
        return ParseRes::OK;
    }

    while (remaining > 0 && *p != ']') {
        IJsonValue* elem = nullptr;
        auto res = parseValue(p, remaining, elem);
        if (res != ParseRes::OK) return res;
        arr->add(elem);

        skipBlanks(p, remaining);
        if (remaining > 0 && *p == ',') {
            ++p; --remaining;
            skipBlanks(p, remaining);
        } else if (remaining > 0 && *p != ']') {
            return ParseRes::INVALID;
        }
    }

    if (remaining == 0 || *p != ']') return ParseRes::INVALID;
    ++p; --remaining;

    value = CreateArray(arr);
    return ParseRes::OK;
}

ParseRes JsonDocumentImpl::parseObject(const char*& p, size_t& remaining, IJsonValue*& value) {
    if (remaining == 0 || *p != '{') return ParseRes::INVALID;
    ++p; --remaining;

    auto obj = CreateObjectImpl();

    skipBlanks(p, remaining);
    if (remaining > 0 && *p == '}') {
        ++p; --remaining;
        value = CreateObject(obj);
        return ParseRes::OK;
    }

    while (remaining > 0 && *p != '}') {
        skipBlanks(p, remaining);
        if (*p != '"') return ParseRes::INVALID;

        IJsonValue* keyValue = nullptr;
        auto res = parseValue(p, remaining, keyValue);
        if (res != ParseRes::OK) return res;

        bool ok = false;
        std::string key = keyValue->getStringValue(ok);
        delete keyValue;
        if (!ok) return ParseRes::INVALID;

        skipBlanks(p, remaining);
        if (remaining == 0 || *p != ':') return ParseRes::INVALID;
        ++p; --remaining;

        IJsonValue* val = nullptr;
        res = parseValue(p, remaining, val);
        if (res != ParseRes::OK) return res;

        obj->set(key, val);

        skipBlanks(p, remaining);
        if (remaining > 0 && *p == ',') {
            ++p; --remaining;
            skipBlanks(p, remaining);
        } else if (remaining > 0 && *p != '}') {
            return ParseRes::INVALID;
        }
    }

    if (remaining == 0 || *p != '}') return ParseRes::INVALID;
    ++p; --remaining;

    value = CreateObject(obj);
    return ParseRes::OK;
}

ParseRes JsonDocumentImpl::parseValue(const char*& p, size_t& remaining, IJsonValue*& value) {
    skipBlanks(p, remaining);
    if (remaining == 0) return ParseRes::VALUE_VOID;

    switch (*p) {
        case 'n': return parseNull(p, remaining, value);
        case 't': case 'f': return parseBool(p, remaining, value);
        case '"': return parseString(p, remaining, value);
        case '[': return parseArray(p, remaining, value);
        case '{': return parseObject(p, remaining, value);
        case '-': case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            return parseNumber(p, remaining, value);
        default: return ParseRes::INVALID;
    }
}

ParseRes JsonDocumentImpl::parse(const char* json, size_t len) {
    const char* p = json;
    size_t remaining = len;

    skipBlanks(p, remaining);
    IJsonValue* value = nullptr;
    auto res = parseValue(p, remaining, value);
    if (res != ParseRes::OK) return res;

    skipBlanks(p, remaining);
    if (remaining > 0) return ParseRes::INVALID;

    root.reset(value);
    valid = true;
    return ParseRes::OK;
}

// Factory functions implementation
IJsonValue* CreateNull() { return new JsonValueNull(); }
IJsonValue* CreateBool(bool value) { return new JsonValueBool(value); }
IJsonValue* CreateNumber(double value) { return new JsonValueNumber(value); }
IJsonValue* CreateString(const std::string& value) { return new JsonValueString(value); }
IJsonValue* CreateString(std::string&& value) { return new JsonValueString(std::move(value)); }
IJsonValue* CreateArray() { return new JsonValueArray(CreateArrayImpl()); }
IJsonValue* CreateObject() { return new JsonValueObject(CreateObjectImpl()); }
IJsonValue* CreateArray(IJsonArray* arr) { return new JsonValueArray(arr); }
IJsonValue* CreateObject(IJsonObject* obj) { return new JsonValueObject(obj); }

IJsonArray* CreateArrayImpl() { return new JsonArrayImpl(); }
IJsonObject* CreateObjectImpl() { return new JsonObjectImpl(); }

IJsonDocument* CreateDocument() { return new JsonDocumentImpl(); }

void DestroyDocument(IJsonDocument* doc) {
    delete doc;
}

ParseRes ParseJson(IJsonDocument* doc, const char* json) {
    return ParseJson(doc, json, strlen(json));
}

ParseRes ParseJson(IJsonDocument* doc, const char* json, size_t len) {
    auto impl = dynamic_cast<JsonDocumentImpl*>(doc);
    if (!impl) return ParseRes::INIT_ERROR;
    return impl->parse(json, len);
}

} // namespace TinyJson
