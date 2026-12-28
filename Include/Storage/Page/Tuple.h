#pragma once 
#include "Field.h"
#include <vector>

class Tuple {
    private:
    std::vector<Field>fields;
    // meta data 
    bool  is_deleted{false};
    int size ; 

    public:
    // constructor 
    Tuple(std::vector<Field>fields) ; 
    // getter 
    bool get_is_deleted();
    int get_tuple_size(); 
    std::vector<Field> get_tuple_fields();

    void print_tuple();

    void mark_as_deleted();
    
    void serialize_tuple(char* buffer);
   void deserialize_tuple(const char* buffer, std::size_t capacity);

    std::vector<Field> get_fields(){
        return this->fields;
    }
};