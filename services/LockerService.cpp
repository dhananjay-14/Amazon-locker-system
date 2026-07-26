#pragma once
#include<string>
#include<vector>
#include<map>
#include "../models/Locker.cpp"
#include "../models/Slot.cpp"
#include "SlotService.cpp"

using namespace std;

class LockerService{
    private :
        map<string,vector<Locker>> lockersByZipCode;
        map<string, Locker> lockersById;
        SlotService slotService;

        void filterLockers(vector<Locker> &eligibleLockers, int packageSize){
            for (auto it = eligibleLockers.begin(); it != eligibleLockers.end();)
            {
                if (it->getAvailableSlots() <= 0)
                {
                    it = eligibleLockers.erase(it);
                }
                else
                {
                    // check if any slot in the locker can fit the package size
                    vector<string> slotIds = it->getSlotIds();
                    bool canFit = false;
                    for (string slotId : slotIds)
                    {
                        Slot &slot = this->slotService.getSlotById(slotId);
                        if (slot.canFitPackage(packageSize) && slot.getIsAvailable())
                        {
                            canFit = true;
                            break;
                        }
                    }
                    if (!canFit)
                    {
                        it = eligibleLockers.erase(it);
                    }
                    else
                    {
                        it++;
                    }
                }
            }
        }

    public : 
        // add a new locker to the system
        Locker& addLocker(int zipCode, int availableSlots){
            Locker locker(zipCode, availableSlots);
            string id = locker.getLockerId();
            this->lockersById[id] = locker;
            this->lockersByZipCode[to_string(zipCode)].push_back(locker);
            return this->lockersById[id];
        }

        // add a new slot to the given locker
        void addSlotToLocker(string lockerId, int slotSize){
            Slot slot(slotSize);
            this->slotService.addSlot(slot);
            Locker& locker = this->lockersById[lockerId];
            locker.addSlot(slot.getSlotId());
        }

        // get all lockers in the given zip code that have available slots for the given package size
        vector<Locker> getEligibleLockersForBooking(string zipCode, int packageSize){
            vector<Locker> eligibleLockers;
            // Build list from lockersById to get up-to-date slot info
            int zip = stoi(zipCode);
            for (auto &pair : lockersById) {
                if (pair.second.getZipCode() == zip) {
                    eligibleLockers.push_back(pair.second);
                }
            }

            // filter lockers that have available slots and can fit the package size
            this->filterLockers(eligibleLockers, packageSize);

            return eligibleLockers;
        }

        //get all available slots in the given locker that can fit the given package size
        vector<Slot> getEligibleSlotsForBooking(string lockerId, int packageSize){
            Locker &locker = this->lockersById[lockerId];

            // get slots for the locker
            vector<string> slotIds = locker.getSlotIds();

            // filter eligibile slots that can fit the package size and are available
            vector<Slot> eligibleSlots;
            for(string slotId : slotIds){
                Slot& slot = this->slotService.getSlotById(slotId);
                if(slot.canFitPackage(packageSize) && slot.getIsAvailable()){
                    eligibleSlots.push_back(slot);  
                }
            } 
            return eligibleSlots;
        }

        // Mark the given slot in the given locker as occupied and decrement the available slots count for the locker
        void markSlotAsOccupied(string lockerId, string slotId){
            Locker& locker = this->lockersById[lockerId];
            locker.decrementAvailableSlots();
            Slot& slot = this->slotService.getSlotById(slotId);
            slot.markAsOccupied();
        }

};