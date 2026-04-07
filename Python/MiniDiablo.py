from abc import ABC, abstractmethod

class Character(ABC):
    def __init__(self, name:str, health:int, power:int):
        self.name = name
        self.health = health
        self.power = power
    
    def __str__(self):
        return f"Hrdina {self.name} má {self.health} životů a sílu {self.power}."
    
    def __add__(self, other):
        together_power =  self.power + other.power
        return together_power
    
    @abstractmethod
    def attack(self, target):
        pass

class Warrior(Character):
    def __init__(self, name, health, power):
        super().__init__(name, health, power)
        self._stamina = 100

    @property
    def stamina(self):
        return self._stamina
    
    @stamina.setter
    def stamina(self, value):
        if value < 0:
            self._stamina = 0
        elif value > 100:
            self._stamina = 100
        else:
            self._stamina = value

    def attack(self, target):
        damage = self.power * 2
        target.health -= damage
        print(f"{self.name} (Warrior) zasadil silný úder a ubral {damage} životů {target.name}!")
        self.stamina -= 8

class Mage(Character):
    def __init__(self, name, health, power):
        super().__init__(name, health, power)
        self._mana = 120
    
    @property
    def mana(self):
        return self._mana
    
    @mana.setter
    def mana(self, value):
        if value < 0:
            self._mana = 0
        elif value > 120:
            self._mana = 120
        else:
            self._mana = value

    def attack(self, target):
        target.health -= self.power
        print(f"{self.name} (Mage) zasadil silný úder a ubral {self.power} životů {target.name}!")

    def cast_spell(self, target, *spells):
        for spell in spells:
            print(f"{self.name} sesílá kouzlo {spell} na {target.name}!")
            target.health -= self.power
        self.mana -= 10
    
    def equip_items(self, **magic_items):
        self.items = magic_items
        for key, value in magic_items.items():
            print(f"{self.name} sebral {key}, což je {value}")

""" magical = {'gloves': 'smaragd gloves', 'hat': 'rare hat'}
gandalf = Mage("Gandalf", 160, 25)
aragorn = Warrior("Aragorn", 150, 30)
gandalf.equip_items(**magical) """
