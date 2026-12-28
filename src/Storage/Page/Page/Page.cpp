#include "Include/Storage/Page/Page.h"
#include <iostream>
#include <cstring>
#include <stdexcept>
Page::Page(int PageId){
    // remove the garbage value 
    memset(data,0,PAGESIZE);

    // intilize the header file 
    PageHeader* header = reinterpret_cast<PageHeader*>(data);
    header->pageId = PageId;
    header->nextPageId = -1 ;
    header->numOFDetedTuple = 0 ;
    header->numOFTuple=0;
    header->offsetPointer = PAGESIZE;

}
int Page::getPageId(){
    PageHeader* header = reinterpret_cast<PageHeader*>(data);
    return header->pageId;
}

int Page::insertTuple(Tuple tuple){
    // is enough to put it 
    int tupleSize =  tuple.get_tuple_size();
    // adding padding 
    tupleSize = (tupleSize+7)& ~7; // padding
    PageHeader* header = reinterpret_cast<PageHeader*>(data); 
    if(header == nullptr){
        std::cout<<"null ptr happens ";
        throw std::runtime_error{"header is nullptr "};
        
    }
    int numOfSlots = header->numOFTuple+ header->numOFDetedTuple;
    int slotSize =  sizeof(slot);
    int freeSpace = header->offsetPointer - (sizeof(PageHeader) + slotSize * numOfSlots);

    // check for space again new tuple 
    if(freeSpace < (tupleSize+slotSize)){
        std::cout<<"NO enough in this page "<<header->pageId<<std::endl;
        return -1 ;
    }
    // has space to insert 
    // reserve the memory for insertion 
     header->offsetPointer -= tupleSize;
    tuple.serialize_tuple(data + header->offsetPointer);

    // slot that point at this tuple 
     slot* slots = reinterpret_cast<slot*>(data + sizeof(PageHeader));
    slots[numOfSlots].offset = header->offsetPointer;
    slots[numOfSlots].size = tupleSize;

    // this new slot contains a live row
    slots[numOfSlots].isDelted = false;

    header->numOFTuple ++;
     // return slot number 
    return numOfSlots; 
}
