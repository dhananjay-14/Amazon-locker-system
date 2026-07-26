#pragma once
#include<vector>
using namespace std;

class Agent{
    static int agentIdCounter;

    private : 
        string agentId;
        string name;
        int zipCode;

    public : 
        Agent() : zipCode(0) {}

        Agent(string name, int zipCode){
            this->agentId = "A" + to_string(++agentIdCounter);
            this->name = name;
            this->zipCode = zipCode;
        }

        string getAgentId(){
            return this->agentId;
        }

        string getAgentName(){
            return this->name;
        }

        int getAgentZipCode(){
            return this->zipCode;
        }
};

int Agent::agentIdCounter = 0;