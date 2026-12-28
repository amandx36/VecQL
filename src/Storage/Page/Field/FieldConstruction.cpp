
#include "Storage/Page/Field.h"

#include <cstring>
#include <stdexcept>

// Integer constructor
Field::Field(FieldType field_type, int value)
    : field_type(field_type), size(sizeof(value)),
      is_null(false), VALUE_INT(value) {

    if (field_type != FieldType::TYPE_INT) {
        throw std::invalid_argument("Wrong field type");
    }
}

// Double constructor
Field::Field(FieldType field_type, double value)
    : field_type(field_type), size(sizeof(value)),
      is_null(false), VALUE_DOUBLE(value) {

    if (field_type != FieldType::TYPE_DOUBLE) {
        throw std::invalid_argument("Wrong field type");
    }
}

// String constructor
Field::Field(FieldType field_type, const char* value)
    : field_type(field_type), size(0),
      is_null(false), VALUE_STRING(nullptr) {

    if (field_type != FieldType::TYPE_STRING || value == nullptr) {
        throw std::invalid_argument("Invalid string field");
    }

    size = strlen(value);

    VALUE_STRING = new char[size + 1];

    // Copy string including '\0'
    strcpy(VALUE_STRING, value);
}

// Boolean constructor
Field::Field(FieldType field_type, bool value)
    : field_type(field_type), size(sizeof(value)),
      is_null(false), VALUE_BOOL(value) {

    if (field_type != FieldType::TYPE_BOOL) {
        throw std::invalid_argument("Wrong field type");
    }
}

// NULL constructor
Field::Field(FieldType field_type)
    : field_type(field_type), size(0),
      is_null(true), VALUE_INT(0) {

    switch (field_type) {
    case FieldType::TYPE_INT:
        VALUE_INT = 0;
        break;

    case FieldType::TYPE_DOUBLE:
        VALUE_DOUBLE = 0.0;
        break;

    case FieldType::TYPE_BOOL:
        VALUE_BOOL = false;
        break;

    case FieldType::TYPE_STRING:
        VALUE_STRING = nullptr;
        break;

    default:
        throw std::invalid_argument("Invalid field type");
    }
}

// Copy constructor
Field::Field(const Field& other)
    : field_type(other.field_type), size(other.size),
      is_null(other.is_null), VALUE_INT(0) {

    switch (field_type) {
    case FieldType::TYPE_INT:
        VALUE_INT = other.VALUE_INT;
        break;

    case FieldType::TYPE_DOUBLE:
        VALUE_DOUBLE = other.VALUE_DOUBLE;
        break;

    case FieldType::TYPE_BOOL:
        VALUE_BOOL = other.VALUE_BOOL;
        break;

    case FieldType::TYPE_STRING:
        VALUE_STRING = nullptr;

        if (!is_null) {
            VALUE_STRING = new char[size + 1];
            strcpy(VALUE_STRING, other.VALUE_STRING);
        }
        break;
    }
}

// Copy assignment operator
Field& Field::operator=(const Field& other) {

    if (this == &other) {
        return *this;
    }

    char* copied_string = nullptr;

    // First make a separate copy of the incoming string
    if (other.field_type == FieldType::TYPE_STRING && !other.is_null) {
        copied_string = new char[other.size + 1];
        strcpy(copied_string, other.VALUE_STRING);
    }

    // Delete the old string if it exists
    if (field_type == FieldType::TYPE_STRING) {
        delete[] VALUE_STRING;
    }

    field_type = other.field_type;
    size = other.size;
    is_null = other.is_null;

    switch (field_type) {
    case FieldType::TYPE_INT:
        VALUE_INT = other.VALUE_INT;
        break;

    case FieldType::TYPE_DOUBLE:
        VALUE_DOUBLE = other.VALUE_DOUBLE;
        break;

    case FieldType::TYPE_BOOL:
        VALUE_BOOL = other.VALUE_BOOL;
        break;

    case FieldType::TYPE_STRING:
        VALUE_STRING = copied_string;
        break;
    }

    return *this;
}

// Destructor
Field::~Field() {
    if (field_type == FieldType::TYPE_STRING) {
        delete[] VALUE_STRING;
    }
}
