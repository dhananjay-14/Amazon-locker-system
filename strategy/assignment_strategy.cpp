#pragma once
#include<string>
#include<vector>
#include<map>
#include "../models/Agent.cpp"
using namespace std;

class SimpleAssignmentStrategy{
    public : 
        // Assign an agent for pickup based on the zip code of the locker
     static Agent assignAgentForPickup(vector<Agent> agents){
            // For simplicity, we will assign the first available agent in the zip code
            Agent assignedAgent = agents[0];
            return assignedAgent;
        }
};