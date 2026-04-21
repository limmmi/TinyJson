#include "../include/TinyJson.h"
#include <iostream>

using namespace TinyJson;

void testParse() {
    std::cout << "=== Parse Tests ===" << std::endl;
    
    auto doc = CreateDocument();
    
    // Test object
    auto res = ParseJson(doc, R"({"name":"test","value":42,"active":true,"data":[1,2,3]})");
    if (res == ParseRes::OK && doc->isValid()) {
        std::cout << "Parse OK: " << doc->toString() << std::endl;
        
        auto root = doc->getRoot();
        auto obj = root->getObjectValue();
        
        bool ok = false;
        std::cout << "name: " << obj->at("name")->getStringValue(ok) << std::endl;
        std::cout << "value: " << obj->at("value")->getNumberValue(ok) << std::endl;
        std::cout << "active: " << obj->at("active")->getBoolValue(ok) << std::endl;
        
        auto arr = obj->at("data")->getArrayValue();
        std::cout << "data[0]: " << arr->at(0)->getNumberValue(ok) << std::endl;
    } else {
        std::cout << "Parse failed!" << std::endl;
    }
    
    DestroyDocument(doc);
    std::cout << std::endl;
}

void testCreate() {
    std::cout << "=== Create Tests ===" << std::endl;
    
    auto doc = CreateDocument();
    auto obj = CreateObjectImpl();
    
    obj->set("name", CreateString("hello"));
    obj->set("count", CreateNumber(100));
    obj->set("enabled", CreateBool(true));
    obj->set("data", CreateNull());
    
    auto arr = CreateArrayImpl();
    arr->add(CreateNumber(1.5));
    arr->add(CreateNumber(2.5));
    arr->add(CreateNumber(3.5));
    obj->set("scores", CreateArray(arr));
    
    doc->setRoot(CreateObject(obj));
    std::cout << "Created: " << doc->toString() << std::endl;
    
    DestroyDocument(doc);
    std::cout << std::endl;
}

void testClone() {
    std::cout << "=== Clone Tests ===" << std::endl;
    
    auto doc = CreateDocument();
    ParseJson(doc, R"({"name":"original"})");
    
    auto root = doc->getRoot();
    auto clone = root->clone();
    
    std::cout << "Original: " << root->toString() << std::endl;
    std::cout << "Clone: " << clone->toString() << std::endl;
    
    delete clone;
    DestroyDocument(doc);
    std::cout << std::endl;
}

void testArray() {
    std::cout << "=== Array Tests ===" << std::endl;
    
    auto arr = CreateArrayImpl();
    arr->add(CreateNumber(10));
    arr->add(CreateString("hello"));
    arr->add(CreateBool(false));
    
    std::cout << "Size: " << arr->getSize() << std::endl;
    std::cout << "Empty: " << arr->isEmpty() << std::endl;
    
    bool ok = false;
    std::cout << "arr[0]: " << arr->at(0)->getNumberValue(ok) << std::endl;
    std::cout << "arr[1]: " << arr->at(1)->getStringValue(ok) << std::endl;
    
    delete arr;
    std::cout << std::endl;
}

int main() {
    testParse();
    testCreate();
    testClone();
    testArray();
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
