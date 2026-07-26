#pragma once
#include<vector>
#include<string>
#include<mutex>
#include<memory>
using namespace std;

class Slot{
    static int slotIdCounter;

    private : 
        shared_ptr<mutex> mtx = make_shared<mutex>();
        string slotId;
        bool isAvailable;
        int size;
    
    public : 
        Slot() : isAvailable(true), size(0) {}

        Slot(int size){
            this->slotId = "S" + to_string(++slotIdCounter);
            this->isAvailable = true;
            this->size = size;
        }

        int getSize(){
            return this->size;
        }

        string getSlotId(){
            return this->slotId;
        }

        bool getIsAvailable(){
            return this->isAvailable;
        }

        bool canFitPackage(int packageSize){
            return this->size >= packageSize;
        }

        void markAsOccupied(){
            lock_guard<mutex> lock(*mtx);
            this->isAvailable = false;
        }
};

int Slot::slotIdCounter = 0;