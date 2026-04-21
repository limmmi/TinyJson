# TinyJson

A lightweight JSON parser and builder library with pure virtual interface and factory pattern.

## Architecture

```
+------------------------+        +------------------------+
|    Abstract Interfaces |        |    Implementation      |
+------------------------+        +------------------------+
|                        |        |                        |
|  <<interface>>         |        |  Concrete Classes      |
|  IJsonValue            |<-------|  - JsonValueNull       |
|    (pure virtual)      |        |  - JsonValueBool       |
|                        |        |  - JsonValueNumber     |
|  <<interface>>         |        |  - JsonValueString     |
|  IJsonArray            |        |  - JsonValueArray      |
|    (pure virtual)      |        |  - JsonValueObject     |
|                        |        |                        |
|  <<interface>>         |        |  Container Classes     |
|  IJsonObject            |        |  - JsonArrayImpl       |
|    (pure virtual)      |        |  - JsonObjectImpl      |
|                        |        |                        |
|  <<interface>>         |        |  Document Class        |
|  IJsonDocument         |        |  - JsonDocumentImpl    |
|    (pure virtual)      |        |                        |
|                        |        +------------------------+
+------------------------+
```

## Class Hierarchy

```
                    IJsonValue (abstract)
                         |
         +---------------+---------------+---------------+
         |               |               |               |
    JsonValueNull  JsonValueBool  JsonValueNumber  JsonValueString
    (singleton)    (bool value)    (double value)   (string value)
                         
         |               |
         v               v
    JsonValueArray  JsonValueObject
    (wraps IJsonArray)  (wraps IJsonObject)
         |               |
         v               v
    JsonArrayImpl   JsonObjectImpl
    (vector-based)  (unordered_map-based)
         |               |
         +-------+-------+
                 |
                 v
        JsonDocumentImpl
        (root + validity)

        IJsonArray (abstract)
              |
              v
        JsonArrayImpl

        IJsonObject (abstract)
              |
              v
        JsonObjectImpl

        IJsonDocument (abstract)
              |
              v
        JsonDocumentImpl
```

## Interface Design

### IJsonValue
- `clone()` - Deep copy
- `toString()` - JSON serialization
- Type query: `isNull()`, `isBool()`, `isNumber()`, `isString()`, `isArray()`, `isObject()`
- Value getters: `getBoolValue()`, `getNumberValue()`, `getStringValue()`, `getArrayValue()`, `getObjectValue()`

### IJsonArray
- `clone()`, `toString()`
- `getSize()`, `isEmpty()`
- `at(index)`, `add(value)`, `clear()`
- `operator[]`

### IJsonObject
- `clone()`, `toString()`
- `getSize()`, `isEmpty()`
- `at(key)`, `set(key, value)`, `hasKey()`, `remove()`, `clear()`
- `operator[]`

### IJsonDocument
- `getRoot()`, `setRoot()`, `isValid()`, `toString()`

## Factory Functions

```cpp
namespace TinyJson {

// Create JSON values
IJsonValue* CreateNull();
IJsonValue* CreateBool(bool value);
IJsonValue* CreateNumber(double value);
IJsonValue* CreateString(const std::string& value);
IJsonValue* CreateString(std::string&& value);
IJsonValue* CreateArray();
IJsonValue* CreateObject();

// Get container implementations
IJsonArray* CreateArrayImpl();
IJsonObject* CreateObjectImpl();

// Document management
IJsonDocument* CreateDocument();
void DestroyDocument(IJsonDocument* doc);
ParseRes ParseJson(IJsonDocument* doc, const char* json);
ParseRes ParseJson(IJsonDocument* doc, const char* json, size_t len);

}
```

## Usage Examples

### Parse JSON
```cpp
auto doc = TinyJson::CreateDocument();
auto res = TinyJson::ParseJson(doc, R"({"name":"test","value":42})");

if (res == TinyJson::ParseRes::OK) {
    auto root = doc->getRoot();
    auto obj = root->getObjectValue(ok);
    if (ok) {
        auto name = obj->at("name")->getStringValue(ok);
        auto value = obj->at("value")->getNumberValue(ok);
    }
}

TinyJson::DestroyDocument(doc);
```

### Build JSON Programmatically
```cpp
auto doc = TinyJson::CreateDocument();
auto arr = TinyJson::CreateArrayImpl();
arr->add(TinyJson::CreateNumber(1));
arr->add(TinyJson::CreateString("hello"));
doc->setRoot(TinyJson::CreateArray(arr));

std::string json = doc->toString();  // "[1,\"hello\"]"
TinyJson::DestroyDocument(doc);
```

### Clone JSON
```cpp
auto root = doc->getRoot();
auto cloned = root->clone();
```

## Build

```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Debug
```

## API Symbols Export

| Macro | Definition | Usage |
|-------|------------|-------|
| `TINYJSON_STATIC` | No export | Static library linking |
| `TINYJSON_EXPORTS` | `__declspec(dllexport)` | DLL compilation |
| (none) | `__declspec(dllimport)` | DLL usage |
