#pragma once 
#include <string>
using namespace std ;

enum class FieldType {
    TYPE_INT,
    TYPE_BOOL,
    TYPE_DOUBLE ,
    TYPE_STRING
};

class Field{
    private:
    FieldType fieldType ;
    int size = 0  ;
    bool isNull ;
    // anonymous union 
    union {
         int  VALUE_INT;
        const char* VALUE_STRING;
        double VALUE_DOUBLE;
        bool VALUE_BOOL;
    };

    // constructor
    // const :)  function did not mutate it 
    public: 
    Field(FieldType fieldType , int value ); 
    Field(FieldType fieldType , double  value ); 
    Field(FieldType fieldType , const char* value ); 
    Field(FieldType fieldType , bool value );
    
    Field(FieldType field_type);

    // getter 
     FieldType get_field_type()const;
    int get_field_size();

    int get_value_int()const;
    double get_value_double()const;
    bool get_value_bool()const;
    string get_value_string()const;

    void print_field();
    void serialize_field(char* buffer);
    void deserialize_field(char* buffer);
    int get_serialized_size();

    // operator overloading function  ;) comparision in sql like age > 20  that use case 
      bool operator<(const Field& other)const;
    bool operator<=(const Field& other)const;
    bool operator>(const Field& other)const;
    bool operator>=(const Field& other)const;

    bool operator==(const Field& other)const;

};