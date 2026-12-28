
#include "Storage/Page/Field.h"

#include <cstring>
#include <stdexcept>
#include <string>

// total header size
const int HEADER_SIZE = 1 + 1 + sizeof(int);


// serilization 
std::size_t Field::serialize_field(char* buffer, std::size_t capacity) const {

    if (buffer == nullptr) {
        throw std::invalid_argument("Buffer cannot be null");
    }

    if (capacity < get_serialized_size()) {
        throw std::length_error("Buffer is too small");
    }

    int offset = 0;

   
    switch (field_type) {
    case FieldType::TYPE_INT:
        buffer[offset] = 'I';
        break;

    case FieldType::TYPE_DOUBLE:
        buffer[offset] = 'D';
        break;

    case FieldType::TYPE_BOOL:
        buffer[offset] = 'B';
        break;

    case FieldType::TYPE_STRING:
        buffer[offset] = 'S';
        break;
    }

    offset++;

    
    buffer[offset] = is_null ? 1 : 0;
    offset++;

    
    memcpy(buffer + offset, &size, sizeof(size));
    offset += sizeof(size);

   
    if (is_null) {
        return offset;
    }

    switch (field_type) {

    case FieldType::TYPE_INT:
        memcpy(buffer + offset, &VALUE_INT, sizeof(VALUE_INT));
        offset += sizeof(VALUE_INT);
        break;

    case FieldType::TYPE_DOUBLE:
        memcpy(buffer + offset, &VALUE_DOUBLE, sizeof(VALUE_DOUBLE));
        offset += sizeof(VALUE_DOUBLE);
        break;

    case FieldType::TYPE_BOOL:
        memcpy(buffer + offset, &VALUE_BOOL, sizeof(VALUE_BOOL));
        offset += sizeof(VALUE_BOOL);
        break;

    case FieldType::TYPE_STRING:
        memcpy(buffer + offset, VALUE_STRING, size);
        offset += size;
        break;
    }

    return offset;
}


// deserilization 
Field Field::deserialize_field(const char* buffer, std::size_t buffer_size) {

    if (buffer == nullptr || buffer_size < HEADER_SIZE) {
        throw std::invalid_argument("Invalid serialized buffer");
    }

    int offset = 0;

   
    FieldType type;

    switch (buffer[offset]) {
    case 'I':
        type = FieldType::TYPE_INT;
        break;

    case 'D':
        type = FieldType::TYPE_DOUBLE;
        break;

    case 'B':
        type = FieldType::TYPE_BOOL;
        break;

    case 'S':
        type = FieldType::TYPE_STRING;
        break;

    default:
        throw std::invalid_argument("Invalid field type");
    }

    offset++;

   
    unsigned char null_value = static_cast<unsigned char>(buffer[offset]);

    if (null_value > 1) {
        throw std::invalid_argument("Invalid NULL flag");
    }

    bool is_null = (null_value == 1);
    offset++;

    int size;

    memcpy(&size, buffer + offset, sizeof(size));
    offset += sizeof(size);

    if (size < 0 || (is_null && size != 0)) {
        throw std::invalid_argument("Invalid field size");
    }

    if (static_cast<std::size_t>(size) != buffer_size - offset) {
        throw std::invalid_argument("Invalid serialized buffer size");
    }

    if (is_null) {
        return Field(type);
    }

   
    switch (type) {

    case FieldType::TYPE_INT: {
        if (size != sizeof(int)) {
            throw std::invalid_argument("Invalid integer size");
        }

        int value;
        memcpy(&value, buffer + offset, sizeof(value));

        return Field(type, value);
    }

    case FieldType::TYPE_DOUBLE: {
        if (size != sizeof(double)) {
            throw std::invalid_argument("Invalid double size");
        }

        double value;
        memcpy(&value, buffer + offset, sizeof(value));

        return Field(type, value);
    }

    case FieldType::TYPE_BOOL: {
        if (size != sizeof(bool)) {
            throw std::invalid_argument("Invalid boolean size");
        }

        bool value;
        memcpy(&value, buffer + offset, sizeof(value));

        return Field(type, value);
    }

    case FieldType::TYPE_STRING: {
        std::string value(buffer + offset, size);

        return Field(type, value.c_str());
    }
    }

    throw std::invalid_argument("Invalid field type");
}


// get serilize size 
std::size_t Field::get_serialized_size() const {

    if (is_null) {
        return HEADER_SIZE;
    }

    return HEADER_SIZE + size;
}
