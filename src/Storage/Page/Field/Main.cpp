#include "Storage/Page/Field.h"

#include <iostream>
#include <vector>

int main() {
    Field f1(FieldType::TYPE_INT, 100);
    Field f2(FieldType::TYPE_INT, 200);

    std::cout << std::boolalpha << (f1 < f2) << '\n';

    std::vector<char> buffer(f1.get_serialized_size());
    f1.serialize_field(buffer.data(), buffer.size());
    const Field f3 = Field::deserialize_field(buffer.data(), buffer.size());
    f3.print_field();
    std::cout << '\n';

    return 0;
}