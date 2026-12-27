
#include <iostream>
#include "Storage/Page/Tuple.h"
#include <vector>
#include <cstring>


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
    int totalSize =  sizeof(this->is_deleted) + sizeof(this->size);
    for(auto& field : fields){
        totalSize +=field.get_field_size();
    }
    return totalSize;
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

    int offset = 0;

    // Load is_deleted
    memcpy(&is_deleted, buffer + offset, sizeof(is_deleted));
    offset += sizeof(is_deleted);

    // Load size
    memcpy(&size, buffer + offset, sizeof(size));
    offset += sizeof(size);

    fields.clear();

    // Deserialize fields
    while (offset < size) {

        Field f = Field::deserialize_field(
            buffer + offset,
            capacity - offset
        );

        offset += f.get_serialized_size();

        fields.push_back(f);
    }
}
// for testing 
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