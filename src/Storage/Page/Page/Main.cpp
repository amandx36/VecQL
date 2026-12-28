
#include "Storage/Page/Page.h"
#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

int main() {

    // test 1 intilize page 
   

    Page page(5);

    cout << "Page ID: " << page.getPageId() << endl;

    assert(page.getPageId() == 5);

    cout << "Page initialization successful!\n";

    cout<<"Create and insert tuple ";
    vector<Field> fields1;

    fields1.emplace_back(FieldType::TYPE_INT, 101);
    fields1.emplace_back(FieldType::TYPE_DOUBLE, 95.5);
    fields1.emplace_back(FieldType::TYPE_STRING, "Aman");

    Tuple tuple1(fields1);

    int slot1 = page.insertTuple(tuple1);

    assert(slot1 != -1);

    cout << "Tuple 1 inserted at slot: " << slot1 << endl;


    vector<Field> fields2;

    fields2.emplace_back(FieldType::TYPE_INT, 102);
    fields2.emplace_back(FieldType::TYPE_DOUBLE, 89.5);
    fields2.emplace_back(FieldType::TYPE_STRING, "Rahul");

    Tuple tuple2(fields2);

    int slot2 = page.insertTuple(tuple2);

    assert(slot2 != -1);

    cout << "Tuple 2 inserted at slot: " << slot2 << endl;


   cout<<"Retrive tupple ";
    Tuple fetchedTuple1({});

    bool found1 = page.getTuple(slot1, fetchedTuple1);

    if (found1) {
        cout << "Tuple 1 retrieved successfully:\n";
        fetchedTuple1.print_tuple();
    }

    Tuple fetchedTuple2({});

    bool found2 = page.getTuple(slot2, fetchedTuple2);

    if (found2) {
        cout << "\nTuple 2 retrieved successfully:\n";
        fetchedTuple2.print_tuple();
    }

    assert(found1 && found2);

    cout<<"Delte tuple ";

    bool deleted = page.deleteTuple(slot1);

    assert(deleted);

    cout << "Tuple 1 deleted successfully!\n";

    Tuple deletedTuple({});

    bool retrieved = page.getTuple(slot1, deletedTuple);

    assert(retrieved == false);

    cout << "Deleted tuple cannot be retrieved. Correct!\n";


  cout<<"Update tuple";
    vector<Field> updatedFields;

    updatedFields.emplace_back(FieldType::TYPE_INT, 102);
    updatedFields.emplace_back(FieldType::TYPE_DOUBLE, 99.9);
    updatedFields.emplace_back(FieldType::TYPE_STRING, "RahulUpdated");

    Tuple updatedTuple(updatedFields);

    int updatedSlot = page.updateTuple(slot2, updatedTuple);

    cout << "Updated tuple slot: " << updatedSlot << endl;

    assert(updatedSlot != -1);

    Tuple resultTuple({});

    bool updateFound = page.getTuple(updatedSlot, resultTuple);

    assert(updateFound);

    cout << "Updated tuple:\n";
    resultTuple.print_tuple();

cout<<"Invalid slot handling ";

    Tuple invalidTuple({});

    bool invalidResult = page.getTuple(999, invalidTuple);

    assert(invalidResult == false);

    cout << "Invalid slot handled correctly!\n";

cout<<"All test passed";
    return 0;
}
