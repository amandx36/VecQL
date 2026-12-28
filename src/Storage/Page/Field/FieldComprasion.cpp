#include "Storage/Page/Field.h"

#include <stdexcept>

void Field::check_comparable(const Field& other) const {
    if (is_null || other.is_null) {
        throw std::logic_error("NULL fields cannot be compared");
    }
    if (field_type != other.field_type) {
        throw std::invalid_argument("Fields of different types cannot be compared");
    }
}

bool Field::operator<(const Field& other) const {
    check_comparable(other);
    switch (field_type) {
    case FieldType::TYPE_INT: return VALUE_INT < other.VALUE_INT;
    case FieldType::TYPE_DOUBLE: return VALUE_DOUBLE < other.VALUE_DOUBLE;
    case FieldType::TYPE_BOOL: return VALUE_BOOL < other.VALUE_BOOL;
    case FieldType::TYPE_STRING: return get_value_string() < other.get_value_string();
    }
    throw std::logic_error("Invalid field type");
}

bool Field::operator<=(const Field& other) const {
    check_comparable(other);
    switch (field_type) {
    case FieldType::TYPE_INT: return VALUE_INT <= other.VALUE_INT;
    case FieldType::TYPE_DOUBLE: return VALUE_DOUBLE <= other.VALUE_DOUBLE;
    case FieldType::TYPE_BOOL: return VALUE_BOOL <= other.VALUE_BOOL;
    case FieldType::TYPE_STRING: return get_value_string() <= other.get_value_string();
    }
    throw std::logic_error("Invalid field type");
}

bool Field::operator>(const Field& other) const {
    check_comparable(other);
    switch (field_type) {
    case FieldType::TYPE_INT: return VALUE_INT > other.VALUE_INT;
    case FieldType::TYPE_DOUBLE: return VALUE_DOUBLE > other.VALUE_DOUBLE;
    case FieldType::TYPE_BOOL: return VALUE_BOOL > other.VALUE_BOOL;
    case FieldType::TYPE_STRING: return get_value_string() > other.get_value_string();
    }
    throw std::logic_error("Invalid field type");
}

bool Field::operator>=(const Field& other) const {
    check_comparable(other);
    switch (field_type) {
    case FieldType::TYPE_INT: return VALUE_INT >= other.VALUE_INT;
    case FieldType::TYPE_DOUBLE: return VALUE_DOUBLE >= other.VALUE_DOUBLE;
    case FieldType::TYPE_BOOL: return VALUE_BOOL >= other.VALUE_BOOL;
    case FieldType::TYPE_STRING: return get_value_string() >= other.get_value_string();
    }
    throw std::logic_error("Invalid field type");
}

bool Field::operator==(const Field& other) const {
    check_comparable(other);
    switch (field_type) {
    case FieldType::TYPE_INT: return VALUE_INT == other.VALUE_INT;
    case FieldType::TYPE_DOUBLE: return VALUE_DOUBLE == other.VALUE_DOUBLE;
    case FieldType::TYPE_BOOL: return VALUE_BOOL == other.VALUE_BOOL;
    case FieldType::TYPE_STRING: return get_value_string() == other.get_value_string();
    }
    throw std::logic_error("Invalid field type");
}
