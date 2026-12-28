#pragma once 
#include "Tuple.h"
#define PAGESIZE 4096
// meta data 
struct PageHeader{
    int pageId;
    int nextPageId=-1;
    int numOFTuple;
    int numOFDetedTuple;
    int offsetPointer ;
};

struct slot {
    int offset ;
    int size;
    bool isDelted = false ;
};
class Page{
    private:
    char data[PAGESIZE]; 
    public:
    // constructor 
    Page(int PageId);
    // getter 
    int getPageId() ; 

    // crud 
    int insertTuple(Tuple tuple);
    bool getTuple(int slotNum , Tuple& tuple );
    bool deleteTuple(int slotNum);
    int updateTuple(int slotNum , Tuple newTuple);
    char* getData(){
        return this->data;
    }

};