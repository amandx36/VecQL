#include "Storage/Page/field.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

FieldType Field::get_field_type() const {
    return field_type;
}

int Field::get_field_size() const {
    return size;
}

bool Field::get_is_null() const {
    return is_null;
}

int Field::get_value_int() const {
    if (is_null) {
        throw std::logic_error("Cannot read an integer value from NULL");
    }
    if (field_type != FieldType::TYPE_INT) {
        throw std::logic_error("Field does not contain an integer");
    }
    return VALUE_INT;
}

double Field::get_value_double() const {
    if (is_null) {
        throw std::logic_error("Cannot read a double value from NULL");
    }
    if (field_type != FieldType::TYPE_DOUBLE) {
        throw std::logic_error("Field does not contain a double");
    }
    return VALUE_DOUBLE;
}

bool Field::get_value_bool() const {
    if (is_null) {
        throw std::logic_error("Cannot read a boolean value from NULL");
    }
    if (field_type != FieldType::TYPE_BOOL) {
        throw std::logic_error("Field does not contain a boolean");
    }
    return VALUE_BOOL;
}

std::string Field::get_value_string() const {
    if (is_null) {
        throw std::logic_error("Cannot read a string value from NULL");
    }
    if (field_type != FieldType::TYPE_STRING) {
        throw std::logic_error("Field does not contain a string");
    }
    return std::string(VALUE_STRING, static_cast<std::size_t>(size));
}

void Field::print_field() const {
    std::cout << std::left << std::setw(15);

    if (is_null) {
        std::cout << "NULL";
    } else {
        switch (field_type) {
        case FieldType::TYPE_INT:
            std::cout << VALUE_INT;
            break;
        case FieldType::TYPE_DOUBLE:
            std::cout << VALUE_DOUBLE;
            break;
        case FieldType::TYPE_BOOL:
            std::cout << (VALUE_BOOL ? "true" : "false");
            break;
        case FieldType::TYPE_STRING:
            std::cout.write(VALUE_STRING, size);
            break;
        }
    }

    std::cout << '|';
}
