from time import time, ctime
import json

connection_time = ctime(time())

user_data = {
    "name": "password"
}

def check_password(user_data, user_nam, user_pas):
    while user_data[user_nam] != user_pas:
        print("❌ Špatné heslo!")
        user_pas = input("Zadej své přihlašovací heslo: ")
    print(f"✅ Přihlášení úspěšné v {connection_time}")

def sign_in(user_data):
    user_nam = input("Zadej své přihlašovací jméno: ")
    if user_nam in user_data:
        user_pas = input("Zadej své přihlašovací heslo: ")
        check_password(user_data, user_nam, user_pas)
    else:
        print("❌ Uživatel neexistuje. Automaticky registruji...")
        new_pas = input("Zadej nové heslo: ")
        user_data[user_nam] = new_pas
        print(f"✅ Uživatel {user_nam} zaregistrován v čase {connection_time}")
        with open("signsys.json", "w") as file:
            json.dump(user_data, file)


def option():
    print("Pro registraci zadej 1.")
    while True:
        choice_str = input("Zadej číslo: ")
        try:
            choice = int(choice_str)
            if choice == 1:
                sign_in(user_data)
                break
            else:
                print("⚠️ Zadej prosím platné číslo.")
        except ValueError:
            print("❌ Neplatný znak! Zadej číslo.")

option()


""" class User:
    def __init__(self, user_n):
        self.name = user_n
        self.connection_time = ctime(time())
    
    def greeting(self):
        print(f"Uživatel se jménem {self.name} se připojil do systému v čase {self.connection_time}!")

new_user = User(user_n)
new_user.greeting() """