import random

running = False
pc_combination = ""

print("Vítej ve hře Kámen, nůžky, papír!")
running = True

all_things = ["kámen", "nůžky", "papír"]

def get_computer_choice():
    return random.choice(all_things)

def is_possible(choice):
    return choice in all_things

while running:
    player_input = input("Vyber si (kámen, nůžky, papír): ").lower()
    
    if is_possible(player_input):
        pc_combination = get_computer_choice()
        print(f"Tvůj výběr je: {player_input}")
        print(f"Výběr počítače je: {pc_combination}")
        
        if player_input == pc_combination:
            print("Je to remíza!")
        elif (player_input == "kámen" and pc_combination == "nůžky") or \
             (player_input == "nůžky" and pc_combination == "papír") or \
             (player_input == "papír" and pc_combination == "kámen"):
            print("Vyhrál jsi!")
        else:
            print("Prohrál jsi!")
        
        play_again = input("Chceš hrát znovu? (ano/ne): ").lower()
        if play_again != "ano":
            running = False
    else:
        print("Neplatný vstup. Prosím, vyber si z možností: kámen, nůžky, papír.")

print("Díky za hru!")
