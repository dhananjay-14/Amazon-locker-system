#pragma once
#include<vector>
#include<string>
#include "../models/Booking.cpp"
#include "../models/Locker.cpp"
#include "../models/Slot.cpp"
#include "../models/Agent.cpp"
#include "LockerService.cpp"
#include "AgentService.cpp"

using namespace std;

class BookingService{
    private :
        vector<Booking> bookings;
        LockerService &lockerService;  
        AgentService &agentService;  

    public : 
        BookingService(LockerService &ls, AgentService &as) 
            : lockerService(ls), agentService(as) {}

        // Create a new booking for the given user, locker, slot, agent and package
        Booking createBooking(string userId, string lockerId, string slotId, string agentId, string packageId){
            Booking booking(userId, lockerId, slotId, agentId, packageId);
            this->bookings.push_back(booking);
            return booking;
        }

        Booking& getBookingById(string bookingId){
            for(auto &booking : bookings){
                if(booking.getBookingId() == bookingId){
                    return booking;
                }
            }
            throw runtime_error("Booking not found");
        }
    
        // Get all lockers in the given zip code that have available slots for the given package size
        vector<Locker>getEligibleLockersForBooking(string zipCode, int packageSize){
            return lockerService.getEligibleLockersForBooking(zipCode, packageSize);
        }

        // Get all available slots in the given locker that can fit the given package size
        vector<Slot>getEligibleSlotsForBooking(string lockerId, int packageSize){
            return lockerService.getEligibleSlotsForBooking(lockerId, packageSize);
        } 

        // Reserve the given slot in the given locker for the given package and assign an agent for pickup
        Booking reserveSlot(string userId, string lockerId, string slotId, string agentId, string packageId){
            // Mark the slot as occupied
            lockerService.markSlotAsOccupied(lockerId, slotId);
            // create a new booking for the user
            Booking booking = this->createBooking(userId, lockerId, slotId, "", packageId);
            return booking;
        }

        // Assign an agent for pickup based on the zip code of the locker
        Agent assignAgentForPickup(int zipCode, string bookingId){
            Agent agent = this->agentService.assignAgentForPickup(zipCode, bookingId);
            // Update the booking with the assigned agent
            Booking &booking = this->getBookingById(bookingId);
            booking.assignAgent(agent.getAgentId());
            cout << booking.printBookingDetails() << endl;
            return agent;
        }

};