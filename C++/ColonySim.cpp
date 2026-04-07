#include <iostream>
#include <vector>
#include <unordered_map>

//Třída pro agenty --> plán k vytvoření agenta
class Agent{
    //Soukromé proměnné --> nemohu je měnit jinde než v této třídě
private:
    int id;
    int x, y;
    int energy;
    bool hasFood = false;

//Veřejné proměnné a metody --> volám je na vytvořené instanci ze třídy Agent
public:
    //Constructor je vždy automaticky přiřazen k agentovi
    Agent(int agentId, int startX, int startY)
    //Moderní inicializace proměnných v constructoru
    : id(agentId), x(startX), y(startY), energy(100){
        std::cout << "Úspěšně incializován agent!\n";
    }
    //Getter --> vrací konstantní hodnotu energie
    int getEnergy() const{
        return energy;
    }

    //Setter nastavuje novou hodnotu energie
    void decreaseEnergy(int amount){
        if (energy >= amount){
            energy -= amount;
        }
        else{
            energy = 0;
        }
    }
    //Získá JEDINEČNÉ ID --> proto je konstantní
    int getId() const{
        return id;
    }
};

//Třída ekosystému
class Ecosystem{
//Souromé proměnné
private:
    //Dynamický array --> nevím kolik je/bude agentů
    std::vector<Agent> agents;
    int nextAgentId = 1;
    //UO_map pro co nejrychlejší nalezení zdrojů pro agenty
    std::unordered_map<int, int> resources;

//Veřejné proměnné a metody
public:
    //Přidá agenta do ekosystému
    void addAgent(int x, int y){
        Agent agent{++nextAgentId, x, y};
        agents.push_back(agent);
    }

    //Přidá zdroj na určitou lokaci
    void addResourceLocation(int locationId, int foodAmount){
        resources[locationId] = foodAmount;
    }

    //Vrací pointer (ukazatel) na Agent
    Agent* getAgent(int id){
        //Pro každou adresu agenta v agentech --> nechci kopii - chci originální id agenta, proto jsem na jeho adrese
        for (Agent& agent : agents){
            //Pokud je id správné
            if (agent.getId() == id){
                //Vracím adresu agenta
                return &agent;
            }
        }
        //Nullptr kvůli zamezení tvorbě chyb s neexistujícím id
        return nullptr;
    }

    //Metoda pro ticky
    void simulateTick(){
        std::cout << "--- SIMULACE TIK ---\n";
        for (Agent& agent : agents){
            std::cout << "Agent #" << agent.getId() << ": Energie byla " << agent.getEnergy();
            agent.decreaseEnergy(5);
            std::cout << ", nyní je " << agent.getEnergy() << ".\n";
        }
    }
};

int main(){
    Ecosystem Bees;
    Bees.addAgent(50, 25);
    Bees.addAgent(0, 100);
    Bees.simulateTick();
    Bees.simulateTick();
    return 0;
}