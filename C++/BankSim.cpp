#include <iostream>
#include <vector>

void showBalance(double balance){
    std::cout << "Tvůj zůstatek na účtu činní: " << balance << std::endl;
}

void depositMoney(double& balance, double amount){
    balance += amount;
    std::cout << "Peníze byly vloženy!\n";
}

void withdrawMoney(double& balance, double amount){
    if (amount > balance || amount <= 0){
        std::cout << "Tolik peněz nemáš!\n";
    }
    std::cout << "Právě jsi si vybral částku: " << amount << std::endl;
    balance -= amount;
}

int main() {
    std::cout << "---VÍTEJ--V--BANCE---\n";
    std::cout << "1. Zůstatek\n";
    std::cout << "2. Vklad\n";
    std::cout << "3. Výběr\n";
    std::cout << "4. Konec\n";

    int choice;
    std::cout << "Tvoje volba: ";
    std::cin >> choice;

    double balance = 0;
    double amount;

    while(true){
        switch(choice){
        case 1:
            showBalance(balance);
            break;
        case 2:
            std::cout << "Vlož částku: ";
            std::cin >> amount;

            depositMoney(balance, amount);
            break;

        case 3:
            std::cout << "Vyber částku: ";
            std::cin >> amount;
            withdrawMoney(balance, amount);
            break;
        
        case 4:
            std::cout << "Děkuji přijďte zas!\n";
            std::cout << "Konec\n";
            break;

        default:
            std::cout << "Neplatný znak!\n";
            break;
        }
        break;
    }

    

    return 0;
}