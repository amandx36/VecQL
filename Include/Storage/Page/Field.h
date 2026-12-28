#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

enum class FieldType : std::uint8_t {
    TYPE_INT = 1,
    TYPE_BOOL = 2,
    TYPE_DOUBLE = 3,
    TYPE_STRING = 4
};

class Field {
public:
    Field(FieldType field_type, int value);
    Field(FieldType field_type, double value);
    Field(FieldType field_type, const char* value);
    Field(FieldType field_type, const std::string& value);
    Field(FieldType field_type, bool value);
    explicit Field(FieldType field_type);

    Field(const Field& other);
    Field& operator=(const Field& other);
    ~Field();

    FieldType get_field_type() const;
    int get_field_size() const;
    bool get_is_null() const;

    int get_value_int() const;
    double get_value_double() const;
    bool get_value_bool() const;
    std::string get_value_string() const;

    void print_field() const;

    std::size_t serialize_field(char* buffer, std::size_t capacity) const;
    static Field deserialize_field(const char* buffer, std::size_t buffer_size);
    std::size_t get_serialized_size() const;

    bool operator<(const Field& other) const;
    bool operator<=(const Field& other) const;
    bool operator>(const Field& other) const;
    bool operator>=(const Field& other) const;
    bool operator==(const Field& other) const;

private:
    FieldType field_type;
    int size;
    bool is_null;

    union {
        int VALUE_INT;
        double VALUE_DOUBLE;
        bool VALUE_BOOL;
        char* VALUE_STRING;
    };

    void check_comparable(const Field& other) const;
};
