#ifndef TINY_JSON_H
#define TINY_JSON_H

#include <string>
#include <memory>
#include <cstddef>

namespace TinyJson {

// Forward declarations
class IJsonValue;
class IJsonArray;
class IJsonObject;
class IJsonDocument;

// DLL export/import macro
#ifdef TINYJSON_STATIC
    #define TINYJSON_API
#else
    #ifdef _WIN32
        #ifdef TINYJSON_EXPORTS
            #define TINYJSON_API __declspec(dllexport)
        #else
            #define TINYJSON_API __declspec(dllimport)
        #endif
    #elif defined(__GNUC__) || defined(__clang__)
        #define TINYJSON_API __attribute__((visibility("default")))
    #else
        #define TINYJSON_API
    #endif
#endif

// Parse result enum
enum class ParseRes {
    OK = 0,
    INVALID,
    USED,
    VALUE_VOID,
    NUMBER_TOO_BIG,
    NUMBER_TOO_SMALL,
    INIT_ERROR,
};

// Pure virtual interface: JSON Value
class TINYJSON_API IJsonValue {
public:
    virtual ~IJsonValue() noexcept = default;
    virtual IJsonValue* clone() const = 0;
    virtual std::string toString() const = 0;
    
    virtual bool isNull() const = 0;
    virtual bool isBool() const = 0;
    virtual bool isNumber() const = 0;
    virtual bool isString() const = 0;
    virtual bool isArray() const = 0;
    virtual bool isObject() const = 0;
    
    virtual bool getBoolValue(bool& ok) const = 0;
    virtual double getNumberValue(bool& ok) const = 0;
    virtual const std::string& getStringValue(bool& ok) const = 0;
    virtual IJsonArray* getArrayValue() = 0;
    virtual const IJsonArray* getArrayValue() const = 0;
    virtual IJsonObject* getObjectValue() = 0;
    virtual const IJsonObject* getObjectValue() const = 0;
};

// Pure virtual interface: JSON Array
class TINYJSON_API IJsonArray {
public:
    virtual ~IJsonArray() noexcept = default;
    virtual IJsonArray* clone() const = 0;
    virtual std::string toString() const = 0;
    
    virtual size_t getSize() const = 0;
    virtual bool isEmpty() const = 0;
    virtual IJsonValue* at(size_t index) = 0;
    virtual const IJsonValue* at(size_t index) const = 0;
    virtual void add(IJsonValue* value) = 0;
    virtual void clear() = 0;
    
    virtual IJsonValue* operator[](size_t index) = 0;
    virtual const IJsonValue* operator[](size_t index) const = 0;
};

// Pure virtual interface: JSON Object
class TINYJSON_API IJsonObject {
public:
    virtual ~IJsonObject() noexcept = default;
    virtual IJsonObject* clone() const = 0;
    virtual std::string toString() const = 0;
    
    virtual size_t getSize() const = 0;
    virtual bool isEmpty() const = 0;
    virtual IJsonValue* at(const std::string& key) = 0;
    virtual const IJsonValue* at(const std::string& key) const = 0;
    virtual void set(const std::string& key, IJsonValue* value) = 0;
    virtual bool hasKey(const std::string& key) const = 0;
    virtual void remove(const std::string& key) = 0;
    virtual void clear() = 0;
    
    virtual IJsonValue* operator[](const std::string& key) = 0;
};

// Pure virtual interface: JSON Document
class TINYJSON_API IJsonDocument {
public:
    virtual ~IJsonDocument() noexcept = default;
    virtual IJsonValue* getRoot() = 0;
    virtual const IJsonValue* getRoot() const = 0;
    virtual bool isValid() const = 0;
    virtual std::string toString() const = 0;
    virtual void setRoot(IJsonValue* value) = 0;
};

// Factory functions
TINYJSON_API IJsonValue* CreateNull();
TINYJSON_API IJsonValue* CreateBool(bool value);
TINYJSON_API IJsonValue* CreateNumber(double value);
TINYJSON_API IJsonValue* CreateString(const std::string& value);
TINYJSON_API IJsonValue* CreateString(std::string&& value);
TINYJSON_API IJsonValue* CreateArray();
TINYJSON_API IJsonValue* CreateObject();
TINYJSON_API IJsonValue* CreateArray(IJsonArray* arr);
TINYJSON_API IJsonValue* CreateObject(IJsonObject* obj);

TINYJSON_API IJsonArray* CreateArrayImpl();
TINYJSON_API IJsonObject* CreateObjectImpl();

TINYJSON_API IJsonDocument* CreateDocument();
TINYJSON_API void DestroyDocument(IJsonDocument* doc);
TINYJSON_API ParseRes ParseJson(IJsonDocument* doc, const char* json);
TINYJSON_API ParseRes ParseJson(IJsonDocument* doc, const char* json, size_t len);

} // namespace TinyJson

#endif
