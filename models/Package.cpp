#pragma once
#include<string>
using namespace std;

class User{
    static int idCounter;

    private : 
        string packageId;
        int size;
        string userId;

    public : 
        User(string userId, int size) {
            this->packageId = "P" + to_string(++idCounter);
            this->userId = userId;
            this->size = size;  
        }

        string getPackageId(){
            return this->packageId;
        }

        int getPackageSize(){
            return this->size;
        }

        string getUserId(){
            return this->userId;
        }
};