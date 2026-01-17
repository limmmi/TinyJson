#ifndef TINY_JSON_H
#define TINY_JSON_H

// 动态库导出/导入宏（跨平台）
#ifdef TINYJSON_STATIC
    // 静态库：不需要导出/导入
    #define TINYJSON_API
#else
    #if defined(_WIN32) || defined(_WIN64) || defined(_MSC_VER)
        #ifdef TINYJSON_EXPORTS
            // Windows 动态库：导出符号
            #define TINYJSON_API __declspec(dllexport)
        #else
            // Windows 动态库：导入符号
            #define TINYJSON_API __declspec(dllimport)
        #endif
    #elif defined(__GNUC__) || defined(__clang__)
        // GCC/Clang：隐藏所有符号，只导出带 API 的
        #define TINYJSON_API __attribute__((visibility("default")))
    #else
        // 其他平台
        #define TINYJSON_API
    #endif
#endif

#include<string>
#include<vector>
#include<unordered_map>

namespace TinyJson{

class Json{
public:
    class Object;
    class Array;
    class Value;
public:
    enum class EnCode{
        UTF8,
    };
    enum class Status{
        ok = 0,
        fail,
        unkonw,
    };
    enum class JsonType{
        NOT_INIT,
        JSON_NULL,
        JSON_BOOLEN,
        JSON_ARRAY,
        JSON_NUMBER,
        JSON_OBJECT,
        JSON_STRING,
    };

    union JsonValue
    {
        void        * null_val;
        bool        * bool_val;
        std::string * str_val;
        Array       * arr_val;
        Object      * obj_val;
        double      * num_val;
    };
   ////////////////////////////////////////////////////////////////// Value class
    class TINYJSON_API Value{
    public:
        Value();
        ~Value();
        JsonType    type;
        JsonValue   v;

        // 拷贝控制
        Value(const Value&);
        Value& operator=(const Value&);
        Value(Value&&) noexcept;
        Value& operator=(Value&&) noexcept;

        // 比较运算符声明
        bool operator==(const Value& other) const;
        bool operator!=(const Value& other) const;

        bool operator==(const void* p) const;
        bool operator!=(const void* p) const;

        bool operator==(const char* str) const;
        bool operator!=(const char* str) const;

        bool operator==(const std::string& str) const;
        bool operator!=(const std::string& str) const;

        bool operator==(bool boolen) const;
        bool operator!=(bool boolen) const;

        bool operator==(double num) const;
        bool operator!=(double num) const;

        bool operator==(int num) const;
        bool operator!=(int num) const;

        bool operator==(float num) const;
        bool operator!=(float num) const;

        bool operator==(const Array& array) const;
        bool operator!=(const Array& array) const;

        bool operator==(const Object& obj) const;
        bool operator!=(const Object& obj) const;

        // 获取值的指针
        bool* getBool() const;
        double* getNumber() const;
        std::string* getString() const;
        Array* getArray() const;
        Object* getObject() const;

        // 类型安全获取（返回 false 表示类型不匹配）
        bool getValue(bool*& val) const;
        bool getValue(double*& val) const;
        bool getValue(std::string*& val) const;
        bool getValue(Array*& val) const;
        bool getValue(Object*& val) const;

    };
//////////////////////////////////////////////       Object class
    class TINYJSON_API Object{
    public:
        Object();
        ~Object();
        std::unordered_map<std::string, Value*> pairs;
        size_t                                  size;

        // 拷贝控制
        Object(const Object&);
        Object& operator=(const Object&);
        Object(Object&&) noexcept;
        Object& operator=(Object&&) noexcept;

        bool operator==(const Object& other) const;
        bool operator!=(const Object& other) const;
    };
////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////  Array class
    class TINYJSON_API Array{
    public:
        Array();
        ~Array();
        std::vector<Value*> values;
        size_t              size;

        // 拷贝控制
        Array(const Array&);
        Array& operator=(const Array&);
        Array(Array&&) noexcept;
        Array& operator=(Array&&) noexcept;

        bool operator==(const Array& other) const;
        bool operator!=(const Array& other) const;
    };
////////////////////////////////////////////////////

    enum class ParseRes{
        PARSE_OK = 0,
        PARSE_INVALID,
        JSON_USED,
        VALUE_VOID,
        NUMBLE_TOO_BIG,
        NUMBLE_TOO_SMALL,
        INIT_ERROR,
    };

private:
    Value*      root;
    const char* context_start_p;
    const char* cur_p;
    const char* context_end_p;
    int         context_size;
    int         cur_size;

public:
//  outer
    Value*&     value;
    Status      setValue(Value*);

public:
//  outer
    Json();
    Json(const char*, int);
    ~Json();
    Json(const Json&) = delete;
    Json& operator=(const Json&) = delete;
    static ParseRes parseJson   (Json&, const char*, int);
    static ParseRes parseJson   (Json&, const char*);
    static ParseRes parseJson   (Json&);

    // 序列化
    Status makeJsonString(std::string& result, Value& value);

private:
    static ParseRes parseValue  (Json&, Value&);

    static ParseRes parseArray  (Json&, Value&);
    static ParseRes parseObject (Json&, Value&);
    static ParseRes parseNumber (Json&, Value&);
    static ParseRes parseString (Json&, Value&);
    static ParseRes parseNull   (Json&, Value&);
    static ParseRes parseBoolen (Json&, Value&);
    static int      clearJson   (Json&);

    static int          skipBlanks      (const char*&);
    static ParseRes     validNumber     (double&, std::string&);
};

} // end namespace TinyJson
#endif 
