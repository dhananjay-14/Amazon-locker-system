#pragma once
#include<string>
#include<vector>
using namespace std;

class User {
    static int idCounter;

    private : 
        string userId;
        string name;
        string phoneNumber;
        vector<string> bookingIds;

    public : 
        User(string name,string phoneNumber) {
            this->userId = "U" + to_string(++idCounter);
            this->name = name;
            this->phoneNumber = phoneNumber;
        }

        string getUserContact(){
            return this->phoneNumber;
        }

        string getUserId(){
            return this->userId;
        }

        string getUserName(){
            return this->name;
        }

        void addBookingId(string bookingId){
            this->bookingIds.push_back(bookingId);
        }
};