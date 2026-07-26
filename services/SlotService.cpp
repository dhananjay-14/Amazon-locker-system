#pragma once
#include<map>
#include<string>
#include<vector>
#include "../models/Locker.cpp"
#include "../models/Slot.cpp"
using namespace std;

class SlotService{
    private : 
        map<string, Slot> slotsById;

    public : 

        void addSlot(Slot slot){
            this->slotsById[slot.getSlotId()] = slot;
        }

        //get all available slots in the given locker that can fit the given package size
        vector<Slot> getEligibleSlotsForBooking(string lockerId, int packageSize){
            return {};
        }

        Slot& getSlotById(string slotId){
            return this->slotsById[slotId];
        }
};