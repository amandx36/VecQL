
#include <iostream>
#include "Storage/Page/Tuple.h"
#include <vector>
#include <cstring>
#include <stdexcept>


Tuple::Tuple(std::vector<Field>fields){
    size =  sizeof(is_deleted) + sizeof(size);
    for(auto &f : fields){
        this->fields.push_back(f);
        this->size +=f.get_serialized_size();
    }
    this->is_deleted = false ;
}

bool Tuple::get_is_deleted(){
    return this->is_deleted ;
}
// for getting the size 

int Tuple::get_tuple_size(){
   return size ;
}

std::vector<Field> Tuple::get_tuple_fields(){
    return this->fields;
}
// print the tuple 
void Tuple::print_tuple(){
    std::cout<<(this->is_deleted?"DELETED":"Found")<<std::endl;
    for(auto& f : fields){
        f.print_field();
    }
    std::cout<<std::endl;
}

void Tuple::mark_as_deleted(){
    this->is_deleted = true ;

}

void Tuple::serialize_tuple(char* buffer) {

    std::size_t offset = 0;

    // Serialize is_deleted
    memcpy(buffer + offset, &is_deleted, sizeof(is_deleted));
    offset += sizeof(is_deleted);

    // Serialize size
    memcpy(buffer + offset, &size, sizeof(size));
    offset += sizeof(size);

    // Serialize fields
    for (const auto& f : fields) {

        std::size_t written = f.serialize_field(
            buffer + offset,
            this->size - offset
        );

        offset += written;
    }
}
void Tuple::deserialize_tuple(const char* buffer, std::size_t capacity) {

    if (buffer == nullptr || capacity < sizeof(is_deleted) + sizeof(size)) {
        throw std::invalid_argument("Invalid tuple buffer");
    }

    std::size_t offset = 0;

    // Load is_deleted
    memcpy(&is_deleted, buffer + offset, sizeof(is_deleted));
    offset += sizeof(is_deleted);

    // Load tuple size
    memcpy(&size, buffer + offset, sizeof(size));
    offset += sizeof(size);

    if (size < static_cast<int>(offset) ||
        static_cast<std::size_t>(size) > capacity) {
        throw std::invalid_argument("Invalid tuple size");
    }

    fields.clear();

    constexpr std::size_t FIELD_HEADER_SIZE = 1 + 1 + sizeof(int);

    // Deserialize fields
    while (offset < static_cast<std::size_t>(size)) {

        if (static_cast<std::size_t>(size) - offset < FIELD_HEADER_SIZE) {
            throw std::invalid_argument("Incomplete field header");
        }

        int fieldSize;

        memcpy(&fieldSize, buffer + offset + 2, sizeof(fieldSize));

        if (fieldSize < 0) {
            throw std::invalid_argument("Invalid field size");
        }

        std::size_t serializedFieldSize =
            FIELD_HEADER_SIZE + static_cast<std::size_t>(fieldSize);

        if (serializedFieldSize > static_cast<std::size_t>(size) - offset) {
            throw std::invalid_argument("Field exceeds tuple boundary");
        }

        Field f = Field::deserialize_field(
            buffer + offset,
            serializedFieldSize
        );

        fields.push_back(f);

        offset += serializedFieldSize;
    }
}
// int main(){
//     std::vector<Field>fields;

//         FieldType type = FieldType::TYPE_INT;
//         int value = 9;

//         Field f(type, value);

//         fields.push_back(f);
//         Tuple tuple(fields);
//          std::cout<<"tuple size "<< tuple.get_tuple_size()<<std::endl;
//     std::cout<<"is deleted "<< tuple.get_is_deleted()<<std::endl;



// }