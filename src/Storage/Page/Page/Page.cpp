#include "Storage/Page/Page.h"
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
bool Page::getTuple(int slotNum ,Tuple& tuple){
    // access the slot  then fetch the tuple from its offset and deserialize the tuple 
    PageHeader* header = reinterpret_cast<PageHeader*>(data);
    if(header == nullptr){
        throw std::runtime_error("header is nullptr");
        return false ;
    } 
    // slot bound and skip row which is going to delete 
    if(slotNum< 0 or slotNum >=header->numOFTuple + header->numOFDetedTuple){
          std::cout << "Slot number is out of bounds" << std::endl;
    return false;
    }
     slot* slots = reinterpret_cast<slot*>(data + sizeof(PageHeader));
    if(slots[slotNum].isDelted){
        std::cout<<"this is market for deletion and cannot be accessed ";
        return false;
    }
    int offset = slots[slotNum].offset;
    int size = slots[slotNum].size;
    // load the tuple 
    tuple.deserialize_tuple(data+offset,size);
       if(tuple.get_is_deleted() == true){
        std::cout<<"this tuple is deleted"<<std::endl;
        return false;
    }

    return true;

}
// function for delete tuple 
bool Page::deleteTuple(int slotNum){
    PageHeader* header = reinterpret_cast<PageHeader*>(data);
    int totalSlots = header->numOFTuple + header->numOFDetedTuple;
    if(slotNum < 0 or slotNum >=totalSlots){
        std::cout<<"Out of slot index";
        return false ;
    }

    slot* slots = reinterpret_cast<slot*>(data + sizeof(PageHeader));
    if (slots[slotNum].isDelted) {
        return false;
    }

    slots[slotNum].isDelted = true;
    header->numOFTuple--;
    header->numOFDetedTuple++;

    return true;
}
// update the tuple 
int Page::updateTuple(int slotId , Tuple newTuple){
    // fetch the old tuple 
    // if old and new of same size then then overwrite 
    // else just delete and then  reinsert 
    PageHeader* header = reinterpret_cast<PageHeader*>(data);

    if(header==nullptr){
        throw std::runtime_error("header is nullptr");
    }
    // skip the header memeory and go to the slot memory 
      slot* slots = reinterpret_cast<slot*>(data + sizeof(PageHeader));
        int offset = slots[slotId].offset;

        int oldTupleSize = slots[slotId].size;
        int newTupleSize = newTuple.get_tuple_size();
        if(newTupleSize>oldTupleSize){
            this->deleteTuple(slotId);
            int newSlotNumber = this->insertTuple(newTuple);
            return newSlotNumber;
        }
        newTuple.serialize_tuple(data+offset);
        return slotId;
 
}