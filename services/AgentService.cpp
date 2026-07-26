#pragma once
#include<string>
#include<vector>
#include<map>
#include "../models/Agent.cpp"
#include "../strategy/assignment_strategy.cpp"

using namespace std;

class AgentService{
    private : 
        vector<Agent> agents;
        map<int, vector<Agent>> agentsByZipCode;

    public : 
        // Add a new agent to the system
        void addAgent(string name, int zipCode){
            Agent agent(name, zipCode);
            this->agents.push_back(agent);
            this->agentsByZipCode[zipCode].push_back(agent);
        }

        // Get all agents in the given zip code
        vector<Agent> getAgentsByZipCode(int zipCode){
            return this->agentsByZipCode[zipCode];
        }

        // Assign an agent for pickup based on the zip code of the locker
        Agent assignAgentForPickup(int zipCode, string bookingId){
            // Get the list of agents in the zip code
            vector<Agent> agentsInZipCode = this->agentsByZipCode[zipCode];
            Agent assignedAgent = SimpleAssignmentStrategy::assignAgentForPickup(agentsInZipCode);
            return assignedAgent;
        }
};