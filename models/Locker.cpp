#pragma once
#include<string>
#include<vector>
#include<mutex>
#include<memory>
using namespace std;

class Locker{
    static int lockerIdCounter;

    private : 
        shared_ptr<mutex> mtx = make_shared<mutex>();
        string lockerId;
        int zipCode;
        int availableSlots;
        vector<string> slotIds;

    public : 
        Locker() : zipCode(0), availableSlots(0) {}

        Locker(int zipCode, int availableSlots){
            this->lockerId = "L" + to_string(++lockerIdCounter);
            this->zipCode = zipCode;
            this->availableSlots = availableSlots;
        }

        void addSlot(string slotId){
            lock_guard<mutex> lock(*mtx);
            this->slotIds.push_back(slotId);
            this->availableSlots++;
        }

        string getLockerId(){
            return this->lockerId;
        }

        int getZipCode(){
            return this->zipCode;
        }

        int getAvailableSlots(){
            return this->availableSlots;
        }

        vector<string> getSlotIds(){
            return this->slotIds;
        }

        void decrementAvailableSlots(){
            lock_guard<mutex> lock(*mtx);
            if (this->availableSlots > 0)
            {
                this->availableSlots--;
            }
        }
};

int Locker::lockerIdCounter = 0;