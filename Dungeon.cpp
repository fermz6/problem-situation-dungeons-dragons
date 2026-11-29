/*
Description: Dungeon implementation, creates room with monsters
Version used:
    Author: Fernanda Magaña Zapata
    ID: A01663341
Date: November 2026
*/

#include "Dungeon.h"
#include <iostream>

using namespace std;

// constructor that initializes the position at 0
Dungeon::Dungeon(){
    routePosition = 0;
}

// 
bool Dungeon::loadMap(const std::string &filename){
    return map.loadFile(filename);
}

unsigned int Dungeon::getMapSize(){
    return map.getSize();
}

// create the rooms and insert monsters, if space in map
bool Dungeon::createRoom(const Monster &monster){
    if (rooms.size() >= map.getSize()) {
        return false;
    }

    unsigned int position = rooms.size();

    Room room(monster);
    if(!rooms.insertAtEnd(room))
        return false;
    
    if(!map.setData(position, rooms.getAt(position))){
        rooms.removeAt(position);
        return false;
    }
    return true;
}

// obtain the value inside a specific room
Room* Dungeon::getRoom(int position){
    return rooms.getAt(position);
}

// print the rooms
void Dungeon::printRooms(){
    for (int i = 0; i < rooms.countElements(); i++) {
        Room *room = rooms.getAt(i);

        if (room != nullptr) {
            cout << "Room " << i << ": " << *room << '\n';
        }
    }
}

bool Dungeon::traceRoute(unsigned int start, unsigned end){
    route.clear(); // No old routes
    routePosition = 0; // Start from origin

    if(!map.BFSPath(start, end, route)){
        route.clear();
        return false;
    }

    return true;
}

bool Dungeon::advanceRoute(){
    if(!(routePosition + 1 < route.size()))
        return false;
    
    routePosition++;
    return true;
}

Room* Dungeon::currentRouteRoom(){
    unsigned int *current = route.getAt(routePosition);
    if(!current)
        return nullptr;
    
    return getRoom(*current);
}

void Dungeon::printRoute(){
    cout << "Route: ";
    for(unsigned int i = 0; i < route.size(); i++){
        unsigned int index = *route.getAt(i);
        cout << " " << index;
    }
    cout << endl;
}