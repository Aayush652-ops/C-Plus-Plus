/**
 * Basic hashmap with linear probing
 */

#include <iostream>
#include <string>

class Hashmap {
    static const int SIZE = 10;
    
    std::string keys[SIZE];
    int values[SIZE];
    bool used[SIZE];
    
    int hash(std::string key) {
        int total = 0;
        for (char letter : key) {
            total = total + letter;
        }
        return total % SIZE;
    }

public:
    Hashmap() {
        for (int i = 0; i < SIZE; i++) {
            used[i] = false;
        }
    }
    
    void put(std::string key, int value) {
        int spot = hash(key);
        int firstSpot = spot;
        
        while (used[spot] && keys[spot] != key) {
            spot = (spot + 1) % SIZE;
            if (spot == firstSpot) return;
        }
        
        keys[spot] = key;
        values[spot] = value;
        used[spot] = true;
    }
    
    int find(std::string key) {
        int spot = hash(key);
        int firstSpot = spot;
        
        while (used[spot]) {
            if (keys[spot] == key) {
                return values[spot];
            }
            spot = (spot + 1) % SIZE;
            if (spot == firstSpot) break;
        }
        
        return -1;
    }
    
    void erase(std::string key) {
        int spot = hash(key);
        int firstSpot = spot;
        
        while (used[spot]) {
            if (keys[spot] == key) {
                used[spot] = false;
                return;
            }
            spot = (spot + 1) % SIZE;
            if (spot == firstSpot) break;
        }
    }
    
    void show() {
        std::cout << std::endl;
        std::cout << "Current hashmap:" << std::endl;
        
        for (int i = 0; i < SIZE; i++) {
            if (used[i]) {
                std::cout << "Slot " << i << ": ";
                std::cout << keys[i] << " has value ";
                std::cout << values[i] << std::endl;
            }
        }
        
        std::cout << std::endl;
    }
};

int main() {
    Hashmap h;
    
    h.put("apple", 10);
    h.put("banana", 20);
    h.put("cherry", 30);
    h.put("apple", 15);
    
    h.show();
    
    std::cout << "Find apple: " << h.find("apple") << std::endl;
    std::cout << "Find banana: " << h.find("banana") << std::endl;
    std::cout << "Find grape: " << h.find("grape") << std::endl;
    
    std::cout << std::endl;
    std::cout << "Remove banana" << std::endl;
    h.erase("banana");
    
    std::cout << "Find banana now: " << h.find("banana") << std::endl;
    
    h.show();
    
    return 0;
}

