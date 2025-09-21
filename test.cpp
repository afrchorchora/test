#include <iostream>
#include <string>
#include <vector>
#include <map>

// Forward declaration for Room to use in Player
class Room;

class Player {
public:
    std::string name;
    Room* currentRoom;
    std::vector<std::string> inventory;

    Player(std::string playerName, Room* startRoom) : name(playerName), currentRoom(startRoom) {}

    void move(const std::string& direction) {
        if (currentRoom && currentRoom->hasExit(direction)) {
            currentRoom = currentRoom->getExit(direction);
            std::cout << "You move " << direction << ".\n";
            currentRoom->describe();
        } else {
            std::cout << "You cannot go that way.\n";
        }
    }

    void takeItem(const std::string& itemName) {
        if (currentRoom && currentRoom->hasItem(itemName)) {
            inventory.push_back(itemName);
            currentRoom->removeItem(itemName);
            std::cout << "You picked up " << itemName << ".\n";
        } else {
            std::cout << "There is no " << itemName << " here.\n";
        }
    }

    void showInventory() {
        std::cout << "Your inventory: ";
        if (inventory.empty()) {
            std::cout << "empty.\n";
        } else {
            for (const auto& item : inventory) {
                std::cout << item << " ";
            }
            std::cout << "\n";
        }
    }
};

class Room {
public:
    std::string name;
    std::string description;
    std::map<std::string, Room*> exits; // e.g., {"north", &room2}
    std::vector<std::string> items; // Items in the room

    Room(std::string roomName, std::string roomDescription) : name(roomName), description(roomDescription) {}

    void describe() {
        std::cout << "\n" << name << ": " << description << "\n";
        std::cout << "Items here: ";
        if (items.empty()) {
            std::cout << "none.\n";
        } else {
            for (const auto& item : items) {
                std::cout << item << " ";
            }
            std::cout << "\n";
        }
        std::cout << "Exits: ";
        if (exits.empty()) {
            std::cout << "none.\n";
        } else {
            for (const auto& pair : exits) {
                std::cout << pair.first << " ";
            }
            std::cout << "\n";
        }
    }

    void addExit(const std::string& direction, Room* neighbor) {
        exits[direction] = neighbor;
    }

    bool hasExit(const std::string& direction) {
        return exits.count(direction);
    }

    Room* getExit(const std::string& direction) {
        if (hasExit(direction)) {
            return exits[direction];
        }
        return nullptr;
    }

    void addItem(const std::string& item) {
        items.push_back(item);
    }

    bool hasItem(const std::string& itemName) {
        for (const auto& item : items) {
            if (item == itemName) {
                return true;
            }
        }
        return false;
    }

    void removeItem(const std::string& itemName) {
        items.erase(std::remove(items.begin(), items.end(), itemName), items.end());
    }
};

int main() {
    // Create rooms
    Room startingRoom("Starting Room", "A dimly lit room. There is a strange door to the north.");
    Room northRoom("North Room", "A dusty chamber with a chest in the corner.");
    Room treasureRoom("Treasure Room", "This room is filled with glittering gold!");

    
