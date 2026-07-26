#pragma once
#include<string>
using namespace std;

class Booking{
    static int bookingIdCounter;

    private : 
        string bookingId;
        string userId;
        string lockerId;
        string slotId;
        string agentId;
        string packageId;

    public : 
        Booking() {}

        Booking(string userId, string lockerId, string slotId, string agentId, string packageId){
            this->bookingId = "B" + to_string(++bookingIdCounter);
            this->userId = userId; 
            this->lockerId = lockerId;
            this->slotId = slotId;
            this->agentId = agentId;
            this->packageId = packageId;
        }

        string getBookingId(){
            return this->bookingId;
        }

        void assignAgent(string agentId){
            this->agentId = agentId;
        }

        string printBookingDetails(){
            return "Booking ID: " + this->bookingId + ", User ID: " + this->userId + ", Locker ID: " + this->lockerId + ", Slot ID: " + this->slotId + ", Agent ID: " + this->agentId + ", Package ID: " + this->packageId;
        }
};

int Booking::bookingIdCounter = 0;