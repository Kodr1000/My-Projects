#include <iostream>
#include <ctime>
#include <string>
#include <fstream>

struct Character{
    std::string name;
    int level;
    unsigned char effects = 0;

    Character(std::string n = "", int l = 1, unsigned char e = 0) : name(n), level(l), effects(e) {}

    void equipItem(unsigned char item){
        effects |= item;
        std::cout << "Předmět " << item << " byl přidán do inventváře!\n";
    }

    void useElixir(unsigned char elixirMask, unsigned char poisonMask){
        if (effects & elixirMask){
            effects &= ~poisonMask;
            effects &= ~elixirMask;
            std::cout << name << " vypil elixir, kvůli nebezpečnému jedu!\n";
        }
    }

    void toggleMap(unsigned char mapMask){
        effects ^= mapMask;//Zapnutí/vypnutí mapy
    }
};

void printInfo(const Character& ch){
    std::string status = ch.level <= 0 ? "[DEAD]" : "[ALIVE]";
    
    std::cout << ch.name << ": (level " << ch.level << ") má stav: " << (int)ch.effects << std::endl;
    std::cout << ch.name << " je: " << status << std::endl;
}

int main() {
    srand(time(0));

    bool gameOver = false;

    unsigned char SWORD = 1 << 0;// 00000001
    unsigned char SHIELD = 1 << 1;// 00000010
    unsigned char ELIXIR = 1 << 2;
    unsigned char MAP = 1 << 3;
    unsigned char POISON = 1 << 4;

    unsigned char myEquip = 0;

    Character player("Knight", 1, myEquip);
    Character enemies[5];

    int gems;
    std::cout << "Kolik jsi našel drahokamů?\n";
    std::cin >> gems;
    int* treasure = new int[gems];

    for (int i = 0; i < gems; i++){
        int value;
        std::cout << "Jakou hodnotu má " << i + 1 << ". drahokam? ";
        std::cin >> value;
        treasure[i] = value;
    }
    
    int totalValue = 0;
    for (int i = 0; i < gems; i++){
        totalValue += treasure[i];
    }
    std::cout << "Hodnota truhly je: " << totalValue << std::endl;
    for (int i = 0; i < 5; i++){
        enemies[i].name = "Enemy " + std::to_string(i+1);
        enemies[i].level = rand() % 10 + 1;
        enemies[i].equipItem(POISON);
    }

    for (int i = 0; i < 5; i++){
        printInfo(enemies[i]);
    }

    while (!gameOver){
        int choice;
        std::cout << "Vyber si z možností: \n";
        std::cout << "1. Info o hrdinovi\n";
        std::cout << "2. Zaútočit na náhodného nepřitele\n";
        std::cout << "3. Použít elixír\n";
        std::cout << "4. Konec hry\n";
        std::cout << "5. Uložit hrdinu\n";
        std::cout << "Tvůj výběr: ";
        std::cin >> choice;

        std::ofstream file("hero.dat");

        switch (choice){
            case 1: {
                printInfo(player);
                break;
            }

            case 2: {
                int enemyIndex = rand() % (sizeof(enemies) / sizeof(enemies[0]));

                if (enemies[enemyIndex].level > 0){
                    std::cout << "Útočím na " << enemyIndex << "!\n";
                    enemies[enemyIndex].level -= 1;
                }

                if (enemies[enemyIndex].level <= 0){
                    std::cout << "Nepřítel poražen!\n";
                    player.level += 1;
                }

                printInfo(enemies[enemyIndex]);
                break;
            }

            case 3: {
                player.useElixir(ELIXIR, POISON);
                break;
            }

            case 4: {
                gameOver = true;
                break;
            }

            case 5: {
                unsigned char encryptionKey = 1 << 7;
                unsigned char ciphre = player.effects ^ encryptionKey;
                unsigned char temp = player.effects;
                temp ^= ciphre;

                if (file.is_open()){
                    file << player.name << " " << player.level << " " << (int)player.effects;
                }
                break;
            }

            default: {
                std::cout << "Neplatná volba!\n";
                break;
            }
        }

    }
    

    delete[] treasure;
    return 0;
}