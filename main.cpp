#include<iostream>
#include "services/BookingService.cpp"
#include "services/LockerService.cpp"
#include "services/AgentService.cpp"

using namespace std;

int main(){
        LockerService lockerService;
        AgentService agentService;
        BookingService bookingService(lockerService, agentService);
        // Add some lockers, slots and agents to the system
        Locker &locker1 = lockerService.addLocker(12345, 0);
        Locker &locker2 = lockerService.addLocker(12345, 0);
        Locker &locker3 = lockerService.addLocker(54321, 0);

        lockerService.addSlotToLocker(locker1.getLockerId(), 10);
        lockerService.addSlotToLocker(locker1.getLockerId(), 20);
        lockerService.addSlotToLocker(locker2.getLockerId(), 15);
        lockerService.addSlotToLocker(locker3.getLockerId(), 5);
        lockerService.addSlotToLocker(locker3.getLockerId(), 25);
        lockerService.addSlotToLocker(locker3.getLockerId(), 30);
        agentService.addAgent("Agent 1", 12345);
        agentService.addAgent("Agent 2", 54321);

        cout<<"Lockers and agents added to the system." << endl;

        cout<<"Please press enter you zipcode and package size to find eligible lockers and slots for booking." << endl;
        int zipCode, packageSize;
        cin >> zipCode >> packageSize;

        // Get eligible lockers for booking
        vector<Locker> eligibleLockers = bookingService.getEligibleLockersForBooking(to_string(zipCode), packageSize);
        cout << "Eligible Lockers for booking: " << endl;
        for (Locker& locker : eligibleLockers) {
            cout << "Locker ID: " << locker.getLockerId() << ", Available Slots: " << locker.getAvailableSlots() << endl;
        }

        cout<<"Please press enter you locker id to find eligible slots for booking." << endl;
        string lockerId;
        cin >> lockerId;
        // Get eligible slots for booking
        vector<Slot> eligibleSlots = bookingService.getEligibleSlotsForBooking(lockerId, packageSize);
        cout << "Eligible Slots for booking: " << endl;
        for (Slot& slot : eligibleSlots) {
            cout << "Slot ID: " << slot.getSlotId() << ", Size: " << slot.getSize() << endl;
        }
    
        cout<<"Please press enter you locker id and slot id to reserve the slot for booking." << endl;
        string slotId;
        cin >> lockerId >> slotId;
        // Create a new booking for a user
        Booking booking = bookingService.reserveSlot("user1", lockerId, slotId, "", "package1");
    
        cout<<"Slot reserved for booking. Booking ID: " << booking.getBookingId() << endl;
        cout<<"Please press enter to assign an agent for pickup." << endl;
        cin.ignore();
        cin.get(); // wait for user input
        // Assign an agent for pickup
        Agent assignedAgent = bookingService.assignAgentForPickup(locker1.getZipCode(), booking.getBookingId());
        cout << "Assigned Agent: " << assignedAgent.getAgentName() << endl;
        return 0;
}