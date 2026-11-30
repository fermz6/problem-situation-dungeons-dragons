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
    count = 0;
}

// loads the file that states the map connections
bool Dungeon::loadMap(const std::string &filename){
    route.clear();
    routePosition = 0;
    count = 0;

    if (!map.loadFile(filename)) {
        return false;
    }

    map.print();

    return true;
}

// returns the quantity of vertices of the graph
unsigned int Dungeon::getMapSize(){
    return map.getSize();
}

// create the rooms and insert monsters, if space in map
bool Dungeon::createRoom(const Monster &monster){
    if (count >= map.getSize()) {
        return false;
    }

    Room room(monster);
    
    if(!map.setData(count, room)){
        return false;
    }
    count++;
    return true;
}

// obtain the value inside a specific room
Room* Dungeon::getRoom(int position){
    if(position >= count || position < 0)
        return nullptr;
    return map.getData(position);
}

// print the rooms
void Dungeon::printRooms(){
    for (int i = 0; i < count; i++) {
        Room *room = map.getData(i);

        if(room){
            cout << "Room " << i << ": " << *room << endl;
        }
    }
}

// it obtains the shortest path through BFS
bool Dungeon::traceRoute(unsigned int start, unsigned end){
    route.clear(); // No old routes
    routePosition = 0; // Start from origin

    if(!map.BFSPath(start, end, route)){
        route.clear();
        return false;
    }

    return true;
}

// moves player to the next room in the route
bool Dungeon::advanceRoute(){
    if(!(routePosition + 1 < route.size()))
        return false;
    
    routePosition++;
    return true;
}

// obtains the room number player is at and gets the rooms
Room* Dungeon::currentRouteRoom(){
    unsigned int *current = route.getAt(routePosition);
    if(!current)
        return nullptr;
    
    return getRoom(*current);
}

// printing the route from start to end divided by spaces
void Dungeon::printRoute(){
    cout << "Route:";
    for(unsigned int i = 0; i < route.size(); i++){
        unsigned int index = *route.getAt(i);
        cout << " " << index;
    }
    cout << endl;
}