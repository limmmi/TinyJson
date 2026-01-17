#include "TinyJson.h"
#include <iostream>
#include <cmath>    // HUGE_VAL
#include <cstdio>  // sprintf_s

using namespace TinyJson;

int Json::skipBlanks(const char*& p){
    int skip_nums = 0;
    while ((*p == ' '  || *p == '\t' || *p == '\n' || *p == '\r') && *p != '\0')
    {
        p++;
        skip_nums++;
    }
    return skip_nums;
}

Json::ParseRes Json::parseJson(Json& json,const char* context, int size){
    ParseRes res;
    if(json.root->type != JsonType::NOT_INIT){
        res =  ParseRes::JSON_USED;
        return res;
    }
    if(json.root == nullptr){
        return ParseRes::INIT_ERROR;
    }
    json.context_start_p = context;
    json.cur_p = context;
    json.context_size = size;
    json.cur_size = 0;
    json.context_end_p = context + size;
    res = Json::parseValue(json, *json.root);
    if(res != ParseRes::PARSE_OK){
        json.cur_p = json.context_start_p;
        return res;
    }
    json.cur_size += skipBlanks(json.cur_p);
    if(json.cur_size < json.context_size && *json.cur_p != '\0'){
        res = ParseRes::PARSE_INVALID;
    }
    return res;
}

Json::ParseRes Json::parseJson(Json& json,const char* context){
    const char* p = context;
    int context_size = 0;
    while(*p != '\0'){
        context_size++;
        p++;
    }
    return parseJson(json, context, context_size);
}

Json::ParseRes Json::parseJson(Json& json){
    return parseJson(json, json.context_start_p, json.context_size);
}

Json::ParseRes Json::parseValue(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;
    json.cur_size += skipBlanks(json.cur_p);
    const char* start = json.cur_p;
    if(json.cur_size >= json.context_size)
    {
        value.type = JsonType::NOT_INIT;
        res =  ParseRes::VALUE_VOID;
        return res;
    }
    switch (*p)
    {
    case 'n':
        res = parseNull(json, value);
        break;
    case 't':
        res = parseBoolen(json, value);
        break;
    case 'f':
        res = parseBoolen(json, value);
        break;
    case '"':
        res = parseString(json, value);
        break;
    case '[':
        res = parseArray(json, value);
        break;
    case '{':
        res = parseObject(json, value);
        break;
    case '-': 
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        res = parseNumber(json, value);
        break;
    default:
        res = ParseRes::PARSE_INVALID;   // include '\0'
        break;
    }
    if(res != ParseRes::PARSE_OK){
        p = start;
    }
    return res;
}

Json::ParseRes Json::parseNull(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;
    if(json.cur_size + 4 > json.context_size){
        return ParseRes::PARSE_INVALID;
    }
    if(*p!='n' || *(p+1)!='u' || *(p+2)!='l' || *(p+3)!='l'){
        res = ParseRes::PARSE_INVALID;
    }
    else{
        value.type = JsonType::JSON_NULL;
        value.v.null_val = NULL;
        json.cur_p += 4;
        json.cur_size += 4;
        res = ParseRes::PARSE_OK;
    }
    return res;
}

Json::ParseRes Json::parseBoolen(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;
    if(*p=='t'){
        if(json.cur_size + 4 > json.context_size){
            return ParseRes::PARSE_INVALID;
        }
        if(*(p+1)!='r'||*(p+2)!='u'||*(p+3)!='e')
        {
            res = ParseRes::PARSE_INVALID;
        }
        else{
            value.type = JsonType::JSON_BOOLEN;
            value.v.bool_val = new bool(true);
            json.cur_p += 4;
            json.cur_size += 4;
            res = ParseRes::PARSE_OK;
        }
    }
    else if(*p=='f'){
        if(json.cur_size + 5 > json.context_size){
            return ParseRes::PARSE_INVALID;
        }
        if(*(p+1)!='a'||*(p+2)!='l'||*(p+3)!='s'||*(p+4)!='e')
        {
            res = ParseRes::PARSE_INVALID;
        }
        else{
            value.type = JsonType::JSON_BOOLEN;
            value.v.bool_val = new bool(false);
            json.cur_p += 5;
            json.cur_size += 5;
            res = ParseRes::PARSE_OK;
        }
    }else{
        res = ParseRes::PARSE_INVALID;
    }
    return res;
}

Json::ParseRes Json::parseNumber(Json& json, Value& value) {
    Json::ParseRes res;
    const char*& p = json.cur_p;
    const char* start = p;

    if (*p == '-') {
        p++;
    }
    if (*p == '0') {
        p++;
    } else if (*p >= '1' && *p <= '9') {
        p++;
        while (*p >= '0' && *p <= '9') {
            p++;
        }
    } else {
        return ParseRes::PARSE_INVALID;
    }
    if (*p == '.') {
        p++;
        if (*p < '0' || *p > '9') {
            return ParseRes::PARSE_INVALID;
        }
        while (*p >= '0' && *p <= '9') {
            p++;
        }
    }
    if (*p == 'e' || *p == 'E') {
        p++;
        if (*p == '+' || *p == '-') {
            p++;
        }
        if (*p < '0' || *p > '9') {
            return ParseRes::PARSE_INVALID;
        }
        while (*p >= '0' && *p <= '9') {
            p++;
        }
    }
    if(p >= json.context_end_p){
        p = json.context_end_p;
        json.cur_size = json.context_size;
    }
    std::string num_str(start, p - start);
    double num = 0.0;
    res = validNumber(num, num_str);
    if(res == ParseRes::PARSE_OK){
        value.type = JsonType::JSON_NUMBER;
        value.v.num_val = new double(num);
    }
    return res;
}

Json::ParseRes Json::validNumber(double& ret, std::string& num_str) {
    Json::ParseRes res;
    if (num_str.empty()) {
        return ParseRes::PARSE_INVALID;
    }
    char* endptr = nullptr;
    double result = strtod(num_str.c_str(), &endptr);
    
    // 检查是否转换了整个字符串
    if (endptr != num_str.c_str() + num_str.size()) {
        return ParseRes::PARSE_INVALID;
    }
    // 检查是否溢出
    if (result == HUGE_VAL || result == -HUGE_VAL) {
        return ParseRes::NUMBLE_TOO_BIG;
    }
    // 检查是否下溢
    if (result == 0.0 && num_str != "0" && num_str != "-0" && 
        num_str != "0.0" && num_str != "-0.0") {
        return ParseRes::NUMBLE_TOO_SMALL;
    }
    ret = result;
    return ParseRes::PARSE_OK;
}

Json::ParseRes Json::parseString(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;

    if (*p != '"') {
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;

    std::string str;
    while (*p != '\0' && *p != '"') {
        if (*p == '\\') {
            p++;
            json.cur_size++;
            if (json.cur_size >= json.context_size) {
                return ParseRes::PARSE_INVALID;
            }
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
                    p++;
                    json.cur_size++;
                    if (json.cur_size + 5 >= json.context_size) {
                        return ParseRes::PARSE_INVALID;
                    }
                    unsigned int codepoint = 0;
                    for (int i = 0; i < 4; i++) {
                        char c = *p;
                        if (c >= '0' && c <= '9') {
                            codepoint = (codepoint << 4) | (c - '0');
                        } else if (c >= 'a' && c <= 'f') {
                            codepoint = (codepoint << 4) | (c - 'a' + 10);
                        } else if (c >= 'A' && c <= 'F') {
                            codepoint = (codepoint << 4) | (c - 'A' + 10);
                        } else {
                            return ParseRes::PARSE_INVALID;
                        }
                        p++;
                        json.cur_size++;
                    }
                    if (codepoint < 0x80) {
                        str += (char)codepoint;
                    } else if (codepoint < 0x800) {
                        str += (char)(0xC0 | (codepoint >> 6));
                        str += (char)(0x80 | (codepoint & 0x3F));
                    } else {
                        str += (char)(0xE0 | (codepoint >> 12));
                        str += (char)(0x80 | ((codepoint >> 6) & 0x3F));
                        str += (char)(0x80 | (codepoint & 0x3F));
                    }
                    continue;
                }
                default:
                    return ParseRes::PARSE_INVALID;
            }
            p++;
            json.cur_size++;
        } else {
            str += *p;
            p++;
            json.cur_size++;
        }

        if (json.cur_size >= json.context_size) {
            return ParseRes::PARSE_INVALID;
        }
    }

    if (*p != '"') {
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;

    value.type = JsonType::JSON_STRING;
    value.v.str_val = new std::string(str);
    res = ParseRes::PARSE_OK;
    return res;
}

Json::ParseRes Json::parseArray(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;

    if (*p != '[') {
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;
    if (json.cur_size >= json.context_size) {
        return ParseRes::PARSE_INVALID;
    }

    value.type = JsonType::JSON_ARRAY;
    value.v.arr_val = new Json::Array();
    Value* ele;
    int eles_nums = 0;

    while(*p != ']'&& *p != '\0'){
        if(eles_nums > 0){
            if(*p == ','){
                p++;
                json.cur_size++;
                json.cur_size += skipBlanks(json.cur_p);
            }else{
                return ParseRes::PARSE_INVALID;
            }
        }
        ele  = new Value();
        res = parseValue(json, *ele);
        json.cur_size += skipBlanks(json.cur_p);
        if (json.cur_size >= json.context_size) {
            delete ele;
            return ParseRes::PARSE_INVALID;
        }
        if(res == ParseRes::PARSE_OK){
            value.v.arr_val->values.push_back(ele);
            value.v.arr_val->size++;
            eles_nums++;
        }else{
            delete ele;
            return res;
        }
        ele = nullptr;
    }
    if(*p != ']'){
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;
    return ParseRes::PARSE_OK;
}

Json::ParseRes Json::parseObject(Json& json, Value& value){
    Json::ParseRes res;
    const char*& p = json.cur_p;

    if (*p != '{') {
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;
    if (json.cur_size >= json.context_size) {
        return ParseRes::PARSE_INVALID;
    }

    value.type = JsonType::JSON_OBJECT;
    value.v.obj_val = new Object();
    Value* ele;
    int pairs_nums = 0;
    while(*p != '}' && *p != '\0'){
        if(pairs_nums > 0){
            if(*p == ','){
                p++;
                json.cur_size++;
                json.cur_size += skipBlanks(json.cur_p);
            }
            else{
                return ParseRes::PARSE_INVALID;
            }
        }
        Value key;
        res = parseValue(json, key);
        if(key.type != JsonType::JSON_STRING){
            return ParseRes::PARSE_INVALID;
        }
        if(res != ParseRes::PARSE_OK){
            return res;
        }
        std::string key_str = *(key.v.str_val);
        delete key.v.str_val;
        key.v.str_val = nullptr;   // 大坑,局部变量手动删除需要重置,不然离开作用域会再次删除
        key.type = JsonType::NOT_INIT;
        json.cur_size += skipBlanks(json.cur_p);
        if(*p != ':'){
            return ParseRes::PARSE_INVALID;
        }
        p++;
        json.cur_size++;
        ele = new Value();
        res = parseValue(json, *ele);
        json.cur_size += skipBlanks(json.cur_p);
        if (json.cur_size >= json.context_size) {
            delete ele;
            return ParseRes::PARSE_INVALID;
        }
        if(res == ParseRes::PARSE_OK){
            value.v.obj_val->pairs[key_str] = ele;
            value.v.obj_val->size++;
        }else{
            delete ele;
            return res;
        }
        ele = nullptr;
        json.cur_size += skipBlanks(json.cur_p);
        pairs_nums++;
    }
    if(*p != '}'){
        return ParseRes::PARSE_INVALID;
    }
    p++;
    json.cur_size++;
    return ParseRes::PARSE_OK;
}

Json::Json() : value(root) {
    this->context_end_p = nullptr;
    this->context_size = 0;
    this->context_start_p = nullptr;
    this->cur_p = nullptr;
    this->cur_size = 0;
    this->root = new Value();
}

Json::Json(const char* context, int size) : value(root) {
    this->context_start_p = context;
    this->cur_p = context;
    this->context_size = size;
    this->cur_size = 0;
    this->context_end_p = context + size;
    this->root = new Value();
}

Json::~Json(){
    delete root;
    this->context_end_p = nullptr;
    this->context_size = 0;
    this->context_start_p = nullptr;
    this->cur_p = nullptr;
    this->cur_size = 0;
}

Json::Value::Value(){
    this->type = JsonType::NOT_INIT;
    this->v.null_val = nullptr;
    this->v.bool_val = nullptr;
    this->v.str_val = nullptr;
    this->v.arr_val = nullptr;
    this->v.obj_val = nullptr;
    this->v.num_val = nullptr;
}

Json::Value::~Value(){
    switch (this->type)
    {
    case JsonType::JSON_ARRAY:
        delete this->v.arr_val;
        break;
    case JsonType::JSON_BOOLEN:
        delete this->v.bool_val;
        break;
    case JsonType::JSON_NULL:
        break;
    case JsonType::JSON_NUMBER:
        delete this->v.num_val;
        break;
    case JsonType::JSON_OBJECT:
        delete this->v.obj_val;
        break;
    case JsonType::JSON_STRING:
        delete this->v.str_val;
        break;
    case JsonType::NOT_INIT:
        break;
    default:
        break;
    }
}

Json::Value::Value(const Value& other): type(other.type){
    switch (other.type)
    {
    case JsonType::NOT_INIT:
        break;
    case JsonType::JSON_NULL:
        v.null_val = nullptr;
        break;
    case JsonType::JSON_BOOLEN:
        v.bool_val = new bool(*other.v.bool_val);
        break;
    case JsonType::JSON_STRING:
        v.str_val = new std::string(*other.v.str_val);
        break;
    case JsonType::JSON_NUMBER:
        v.num_val = new double(*other.v.num_val);
        break;
    case JsonType::JSON_ARRAY:
        v.arr_val = new Array(*other.v.arr_val);
        break;
    case JsonType::JSON_OBJECT:
        v.obj_val = new Object(*other.v.obj_val);
        break;
    default:
        break;
    }
}

Json::Value::Value(Value&& other) noexcept: type(other.type), v(other.v) {
    // 将源对象置为 NOT_INIT，避免重复释放
    other.type = JsonType::NOT_INIT;
}

Json::Value& Json::Value::operator=(const Value& other){
    // 防止自赋值
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    switch (this->type) {
    case JsonType::JSON_BOOLEN:
        delete v.bool_val;
        break;
    case JsonType::JSON_STRING:
        delete v.str_val;
        break;
    case JsonType::JSON_NUMBER:
        delete v.num_val;
        break;
    case JsonType::JSON_ARRAY:
        delete v.arr_val;
        break;
    case JsonType::JSON_OBJECT:
        delete v.obj_val;
        break;
    default:
        break;
    }

    // 深拷贝新值
    this->type = other.type;
    switch (other.type) {
    case JsonType::NOT_INIT:
        break;
    case JsonType::JSON_NULL:
        v.null_val = nullptr;
        break;
    case JsonType::JSON_BOOLEN:
        v.bool_val = new bool(*other.v.bool_val);
        break;
    case JsonType::JSON_STRING:
        v.str_val = new std::string(*other.v.str_val);
        break;
    case JsonType::JSON_NUMBER:
        v.num_val = new double(*other.v.num_val);
        break;
    case JsonType::JSON_ARRAY:
        v.arr_val = new Array(*other.v.arr_val);
        break;
    case JsonType::JSON_OBJECT:
        v.obj_val = new Object(*other.v.obj_val);
        break;
    default:
        break;
    }

    return *this;
}

Json::Value& Json::Value::operator=(Value&& other) noexcept {
    // 防止自赋值
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    switch (this->type) {
    case JsonType::JSON_BOOLEN:
        delete v.bool_val;
        break;
    case JsonType::JSON_STRING:
        delete v.str_val;
        break;
    case JsonType::JSON_NUMBER:
        delete v.num_val;
        break;
    case JsonType::JSON_ARRAY:
        delete v.arr_val;
        break;
    case JsonType::JSON_OBJECT:
        delete v.obj_val;
        break;
    default:
        break;
    }

    // 转移资源（浅拷贝 + 将源对象置空）
    this->type = other.type;
    this->v = other.v;

    // 将源对象置为 NOT_INIT，避免重复释放
    other.type = JsonType::NOT_INIT;

    return *this;
}


Json::Array::Array(): size(0) {}

Json::Array::~Array(){
    for(Value* ele : values){
        delete ele;
    }
    values.clear();
    this->size = 0;
}

Json::Array::Array(const Array& other):size(other.size){
    for(Value* p:other.values){
        this->values.push_back(new Value(*p));
    }
}

Json::Array::Array(Array&& other) noexcept
    : values(std::move(other.values)), size(other.size) {
    // 将源对象置空
    other.size = 0;
}

Json::Array& Json::Array::operator=(const Array& other){
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    for (Value* v : values) {
        delete v;
    }
    values.clear();

    // 深拷贝
    this->size = other.size;
    for (Value* p : other.values) {
        this->values.push_back(new Value(*p));
    }

    return *this;
}

Json::Array& Json::Array::operator=(Array&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    for (Value* v : values) {
        delete v;
    }

    // 转移资源
    this->values = std::move(other.values);
    this->size = other.size;

    // 将源对象置空
    other.size = 0;

    return *this;
}

Json::Object::Object(): size(0) {}

Json::Object::Object(const Object& other): size(other.size) {
    for (auto& pair : other.pairs) {
        pairs[pair.first] = new Value(*pair.second);
    }
}

Json::Object::Object(Object&& other) noexcept
    : pairs(std::move(other.pairs)), size(other.size) {
    // 将源对象置空
    other.size = 0;
}

Json::Object& Json::Object::operator=(const Object& other) {
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    for (auto& pair : pairs) {
        delete pair.second;
    }
    pairs.clear();

    // 深拷贝
    this->size = other.size;
    for (auto& pair : other.pairs) {
        pairs[pair.first] = new Value(*pair.second);
    }

    return *this;
}

Json::Object& Json::Object::operator=(Object&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    // 释放旧资源
    for (auto& pair : pairs) {
        delete pair.second;
    }

    // 转移资源
    this->pairs = std::move(other.pairs);
    this->size = other.size;

    // 将源对象置空
    other.size = 0;

    return *this;
}

Json::Object::~Object(){
    for(auto it = pairs.begin(); it!=pairs.end(); it++){
        delete it->second;
    }
    pairs.clear();
    this->size = 0;
}

int Json::clearJson(Json& json){
    if(json.root != nullptr && json.root->type != JsonType::NOT_INIT){
        delete json.root;
        json.root = new Value();
    }
    json.context_end_p = nullptr;
    json.context_size = 0;
    json.context_start_p = nullptr;
    json.cur_p = nullptr;
    json.cur_size = 0;
    return 0;
}

Json::Status Json::setValue(Value* other){
    this->root = other;
    return Status::ok;
}

// ========== Value 运算符重载实现 ==========

bool Json::Value::operator==(const Value& other) const {
    if (other.type != this->type) return false;
    switch (other.type) {
    case JsonType::NOT_INIT:
        return true;
    case JsonType::JSON_NULL:
        return true;
    case JsonType::JSON_BOOLEN:
        return *(this->v.bool_val) == *(other.v.bool_val);
    case JsonType::JSON_NUMBER:
        return *(this->v.num_val) == *(other.v.num_val);
    case JsonType::JSON_STRING:
        return *(this->v.str_val) == *(other.v.str_val);
    case JsonType::JSON_ARRAY:
        return *(this->v.arr_val) == *(other.v.arr_val);
    case JsonType::JSON_OBJECT:
        return *(this->v.obj_val) == *(other.v.obj_val);
    default:
        return false;
    }
}

bool Json::Value::operator!=(const Value& other) const {
    return !(*this == other);
}

bool Json::Value::operator==(const void* p) const {
    return (p == nullptr && this->type == JsonType::JSON_NULL);
}

bool Json::Value::operator!=(const void* p) const {
    return !(*this == p);
}

bool Json::Value::operator==(const char* str) const {
    if (this->type != JsonType::JSON_STRING || str == nullptr) {
        return false;
    }
    return this->v.str_val->compare(str) == 0;
}

bool Json::Value::operator!=(const char* str) const {
    return !(*this == str);
}

bool Json::Value::operator==(const std::string& str) const {
    if (this->type != JsonType::JSON_STRING) {
        return false;
    }
    return *(this->v.str_val) == str;
}

bool Json::Value::operator!=(const std::string& str) const {
    return !(*this == str);
}

bool Json::Value::operator==(bool boolen) const {
    if (this->type != JsonType::JSON_BOOLEN) {
        return false;
    }
    return *(this->v.bool_val) == boolen;
}

bool Json::Value::operator!=(bool boolen) const {
    return !(*this == boolen);
}

bool Json::Value::operator==(double num) const {
    if (this->type != JsonType::JSON_NUMBER) {
        return false;
    }
    return *(this->v.num_val) == num;
}

bool Json::Value::operator!=(double num) const {
    return !(*this == num);
}

bool Json::Value::operator==(int num) const {
    if (this->type != JsonType::JSON_NUMBER) {
        return false;
    }
    return *(this->v.num_val) == static_cast<double>(num);
}

bool Json::Value::operator!=(int num) const {
    return !(*this == num);
}

bool Json::Value::operator==(float num) const {
    if (this->type != JsonType::JSON_NUMBER) {
        return false;
    }
    return *(this->v.num_val) == static_cast<double>(num);
}

bool Json::Value::operator!=(float num) const {
    return !(*this == num);
}

bool Json::Value::operator==(const Array& array) const {
    if (this->type != JsonType::JSON_ARRAY ||
        this->v.arr_val->size != array.size) {
        return false;
    }
    return *this->v.arr_val == array;
}

bool Json::Value::operator!=(const Array& array) const {
    return !(*this == array);
}

bool Json::Value::operator==(const Object& obj) const {
    if (this->type != JsonType::JSON_OBJECT ||
        this->v.obj_val->size != obj.size ||
        this->v.obj_val->pairs.size() != obj.pairs.size()) {
        return false;
    }
    return *this->v.obj_val == obj;
}

bool Json::Value::operator!=(const Object& obj) const {
    return !(*this == obj);
}

// ========== Value getValue 函数实现 ==========

bool* Json::Value::getBool() const {
    if (type == JsonType::JSON_BOOLEN) {
        return v.bool_val;
    }
    return nullptr;
}

double* Json::Value::getNumber() const {
    if (type == JsonType::JSON_NUMBER) {
        return v.num_val;
    }
    return nullptr;
}

std::string* Json::Value::getString() const {
    if (type == JsonType::JSON_STRING) {
        return v.str_val;
    }
    return nullptr;
}

Json::Array* Json::Value::getArray() const {
    if (type == JsonType::JSON_ARRAY) {
        return v.arr_val;
    }
    return nullptr;
}

Json::Object* Json::Value::getObject() const {
    if (type == JsonType::JSON_OBJECT) {
        return v.obj_val;
    }
    return nullptr;
}

// 类型安全获取
bool Json::Value::getValue(bool*& val) const {
    if (type == JsonType::JSON_BOOLEN) {
        val = v.bool_val;
        return true;
    }
    return false;
}

bool Json::Value::getValue(double*& val) const {
    if (type == JsonType::JSON_NUMBER) {
        val = v.num_val;
        return true;
    }
    return false;
}

bool Json::Value::getValue(std::string*& val) const {
    if (type == JsonType::JSON_STRING) {
        val = v.str_val;
        return true;
    }
    return false;
}

bool Json::Value::getValue(Array*& val) const {
    if (type == JsonType::JSON_ARRAY) {
        val = v.arr_val;
        return true;
    }
    return false;
}

bool Json::Value::getValue(Object*& val) const {
    if (type == JsonType::JSON_OBJECT) {
        val = v.obj_val;
        return true;
    }
    return false;
}

// ========== Object 运算符重载实现 ==========

bool Json::Object::operator==(const Object& other) const {
    if (this->size != other.size ||
        this->pairs.size() != other.pairs.size()) {
        return false;
    }
    for (auto& pair : this->pairs) {
        auto it = other.pairs.find(pair.first);
        if (it == other.pairs.end()) {
            return false;
        }
        if (!(*pair.second == *it->second)) {
            return false;
        }
    }
    return true;
}

bool Json::Object::operator!=(const Object& other) const {
    return !(*this == other);
}

// ========== Array 运算符重载实现 ==========

bool Json::Array::operator==(const Array& other) const {
    if (this->size != other.size ||
        this->values.size() != other.values.size()) {
        return false;
    }
    for (size_t i = 0; i < this->values.size(); i++) {
        if (!(*this->values[i] == *other.values[i])) {
            return false;
        }
    }
    return true;
}

bool Json::Array::operator!=(const Array& other) const {
    return !(*this == other);
}

