class Customer:
    def __init__(self, name=str, wallet=int, inventory=None):
        self.name = name
        self.wallet = wallet
        self.inventory = inventory or []
    
    def show(self):
        print(f"{self.name} má v peněžence {self.wallet} a v inventáři má: {self.inventory}")

class Shop:
    def __init__(self, stock=None):
        self.stock = stock or {}
    
    def buy(self, customer, number):
        if number in self.stock:
            if customer.wallet >= self.stock[number]:
                customer.wallet -= self.stock[number]
                customer.inventory.append(number)
                print(f"{customer.name} koupil číslo {number} za {self.stock[number]}")
            else:
                print(f"{customer.name} nemá dost peněz na číslo {number}")
        else:
            print(f"Číslo {number} není v obchodě")

    def sell(self, customer, number):
        if number in customer.inventory:
            customer.inventory.remove(number)
            self.stock[number] = self.stock.get(number, 0)
            customer.wallet += self.stock[number]
            print(f"{customer.name} prodal číslo {number} za {self.stock[number]}")
        else:
            print(f"{customer.name} nemá číslo {number} k prodeji")

first_customer = Customer("Pepa", 9500, [5, 6, 9, 7])
first_customer.show()
obchod = Shop({15: 25, 9: 22, 7: 8, 56: 9, 8: 3, 10: 7})
obchod.buy(first_customer, 5)