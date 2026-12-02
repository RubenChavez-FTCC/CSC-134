// csc 134
// chavez ruben
// 11/11/2026

//HW tier 




// m6lab2_0002.cpp - Text adventure starter, version 2


// assisted by GPT luna and Chavez

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// PART 1: ENUMS (names for numbers)
// The compiler counts from 0. NORTH is 0, EAST is 1, and so on.
// The last name is the count: NUM_DIRECTIONS is 4.
// ============================================================
// KEEP: do not write "= number" after these names. Let the compiler count.
enum Direction {
NORTH,
EAST,
SOUTH,
WEST,
NUM_DIRECTIONS // KEEP: always the last name
};
// KEEP: the words must be in the same order as the Direction enum.
const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
"north", "east", "south", "west"
};
// ADD A ROOM, step 1 of 4: add the new name above NUM_ROOMS.
// EDIT: rename the rooms. The order here must match every list below.
enum Room {
ENTRANCE_HALL,
KITCHEN,
GARAGE,
BEDROOM,
HOME_OFFICE,
OUTSIDE,
// ATTIC, // EXAMPLE 1 of 4
NUM_ROOMS // KEEP: always the last name
};
enum Item {
NOTE,
BOX,
BOX_KEY,
BOX_NOTE,
BUS_TICKET,
NUM_ITEMS
};

void searchRoom(int room, const string itemNames[], 
const string itemDescriptions[], const int itemRooms[], bool itemFound[]);


int main() {
// ============================================================
// PART 2: ROOM DATA (parallel arrays)
// Same index means same room.
// roomNames[LIBRARY] and roomDescriptions[LIBRARY] both
// describe the Library.
// ============================================================
// ADD A ROOM, step 2 of 4: add the new name at the end of this list.
string roomNames[NUM_ROOMS] = {
"Entrance", // EDIT: use any names you like
"Kitchen",
"Garage",
"Bedroom",
"Home Office",
"Outside",

};
// ADD A ROOM, step 3 of 4: add the new description at the end.
// TRY: make this list one item shorter than NUM_ROOMS. 
string roomDescriptions[NUM_ROOMS] = {
"You enter in the house of Logan. It gives you a sense of nostalgia and warmth. The front door is locked. Try to look around and see what you can find.",
"It's quiet, usually The dog comes and greets you but he's not here. There's nothing being made right now but there is a mug on the counter.",
"The garage is filled with heaps of tools, decor, and some seats for everyone to sit down but they aren't here.",
"In Logan's bedroom you see a lively room, but no one's here to enjoy. ",
"Logan's office is dusty and cluttered. A desk calendar is open beside a stack of old mail, but there's nothing on the calender.",
"You open the garage door and see the outside. The cool breeze chills your bones, you want to warm up inside.",

};

// Item data uses matching indexes across these arrays.
string itemNames[NUM_ITEMS] = {"note", "box", "box key", "note inside the box", "bus ticket"};
int itemRooms[NUM_ITEMS] = {KITCHEN, BEDROOM, GARAGE, -1, HOME_OFFICE};
[[maybe_unused]] int itemContainers[NUM_ITEMS] = {-1, -1, -1, BOX, -1};

bool itemFound[NUM_ITEMS] = {false}; 


string itemDescriptions[NUM_ITEMS] = {
    "The note mentions a locked box in Logan's bedroom",
    "The dusty box has a keyhole. It needs a key",
    "This key might fit the box in Logan's bedroom",
    "The note says Talan is behind this, I'm getting closer to the truth if you are reading this RUN NOW!",
    "A one-way ticket to Seattle, dated several weeks ago. Was Logan planning to leave town?",
};



// ============================================================
// PART 3: THE MAP (a 2D array)
// connections[from_room][direction] holds the room you reach.
// The value -1 means "no exit".
// ============================================================
int connections[NUM_ROOMS][NUM_DIRECTIONS];
// KEEP: set every cell to -1 first. Then set only the exits that exist.
for (int i = 0; i < NUM_ROOMS; i++) {
for (int j = 0; j < NUM_DIRECTIONS; j++) {
connections[i][j] = -1;
}
}
// ADD A ROOM, step 4 of 4: add the exits in BOTH rooms.
// EDIT: change, add, or remove exits.
// Read this line as: from the Entrance Hall, go north to reach the Library.
connections[ENTRANCE_HALL][NORTH] = KITCHEN;
connections[ENTRANCE_HALL][EAST] = GARAGE;
connections[ENTRANCE_HALL][WEST] = BEDROOM;
connections[KITCHEN][SOUTH] = ENTRANCE_HALL; // the way back
connections[KITCHEN][EAST] = HOME_OFFICE;
connections[GARAGE][SOUTH] = OUTSIDE;
connections[GARAGE][WEST] = ENTRANCE_HALL;
connections[BEDROOM][EAST] = ENTRANCE_HALL;
connections[HOME_OFFICE][WEST] = KITCHEN;
connections[OUTSIDE][NORTH] = GARAGE;


// connections[LIBRARY][NORTH] = ATTIC; // EXAMPLE 4 of 4
// connections[ATTIC][SOUTH] = LIBRARY; // EXAMPLE 4 of 4
// TRY: delete one "way back" line. Predict what the player can do.
// ============================================================
// PART 4: GAME STATE
// ============================================================
int currentRoom = ENTRANCE_HALL; // EDIT: start in any room
int lastDisplayedRoom = -1;
bool gameRunning = true; // KEEP: the loop runs while this is true

std::cout << "===============================================================" << endl;
std::cout << "CONTROLS: type a direction (north/n, east/e, south/s, west/w) to move," << endl;
std::cout << "Type search to search the room " << endl;
std::cout << "Type open to open items with a key" << endl;
std::cout << "Type quit/q to quit the game." << endl;
std::cout << '\n' << endl;
std::cout << "Logan is missing, his house is quiet and empty. search around to find clues about what happen to him." << endl;




// ============================================================
// PART 5: THE GAME LOOP
// One pass of the loop is one turn:
// Step 1: show the room and the exits.
// Step 2: read a command.
// Step 3: act on the command.
// Step 4: repeat, unless gameRunning is false.
// ============================================================
while (gameRunning) {
if (currentRoom == OUTSIDE && itemFound[BOX_NOTE]) {
std::cout << "\n========== ENDING ==========" << endl;
std::cout << "You step outside with the note and learn that Talan has something to due with Logan's disappearance." << endl;
std::cout << "You have uncovered part of the truth." << endl;
std::cout << "========== THE END ==========" << endl;
break;
}
// Step 1: show the room only when entering a different room.
if (currentRoom != lastDisplayedRoom) {
std::cout << "\nYou are in the " << roomNames[currentRoom] << endl;
std::cout << roomDescriptions[currentRoom] << endl;
// Step 1, continued: show the exits.
// The loop reads one row of the map. A cell that is not -1 is an exit.
std::cout << "Exits: ";
bool hasExits = false;
for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
if (connections[currentRoom][dir] != -1) {
std::cout << DIRECTION_NAMES[dir] << " ";
hasExits = true;
}
}
if (!hasExits) {
std::cout << "none";
}
std::cout << endl;
lastDisplayedRoom = currentRoom;
}
// Step 2: read a command. The cin >> operator reads one word.
// TRY: type "go north". Predict what happens. Why?
string command;
std::cout << "\nWhat would you like to do? ";
if (!(cin >> command)) {
break; 
// KEEP: input ended (Ctrl+D). Stop the loop. Without this line, the game never ends.
}
// Step 3: act on the command.
// TRY: type NORTH in capital letters. Why does it fail?
// STRETCH: the four direction blocks repeat the same idea.
// Can you replace them with one loop over DIRECTION_NAMES?
if (command == "search"){
    searchRoom(currentRoom, itemNames, itemDescriptions, itemRooms, itemFound);
}
else if (command == "open") {
    if (currentRoom != BEDROOM) {
        std::cout << "There is no box here to open." << endl;
    } else if (!itemFound[BOX]) {
        std::cout << "Search the bedroom to find the box first." << endl;
    } else if (!itemFound[BOX_KEY]) {
        std::cout << "The box is locked. You need the box key." << endl;
    } else if (itemFound[BOX_NOTE]) {
        std::cout << "The box is already open." << endl;
    } else {
        itemFound[BOX_NOTE] = true;
        std::cout << "You unlock the box and find the note inside!" << endl;
        std::cout << itemDescriptions[BOX_NOTE] << endl;
    }
}
else if (command == "north" || command == "n") {
if (connections[currentRoom][NORTH] != -1) {
currentRoom = connections[currentRoom][NORTH]; // move to the new room
} else {
std::cout << "You can't go that way." << endl;
}
} else if (command == "east" || command == "e") {
if (connections[currentRoom][EAST] != -1) {
currentRoom = connections[currentRoom][EAST];
} else {
std::cout << "You can't go that way." << endl;
}
} else if (command == "south" || command == "s") {
if (connections[currentRoom][SOUTH] != -1) {
currentRoom = connections[currentRoom][SOUTH];
} else {
std::cout << "You can't go that way." << endl;
}
} else if (command == "west" || command == "w") {
if (connections[currentRoom][WEST] != -1) {
currentRoom = connections[currentRoom][WEST];
} else {
std::cout << "You can't go that way." << endl;
}
} else if (command == "quit" || command == "q") {
gameRunning = false; // Step 4 will end the loop
} else {
// EDIT: write your own message.
std::cout << "I don't understand that command." << endl;
}
}
// EDIT: write your own goodbye.
std::cout << "Thanks for playing!" << endl;
return 0;
}

void searchRoom(int room, const string itemNames[],
const string itemDescriptions[], const int itemRooms[], bool itemFound[]) {
    bool foundSomething = false;

    for (int i = 0; i < NUM_ITEMS; i++) {
        if (itemRooms[i] == room && !itemFound[i]) {
            std::cout << "You found the " << itemNames[i] << "!" << endl;
            std::cout << itemDescriptions[i] << endl;
            itemFound[i] = true;
            foundSomething = true;
        }
    }
    if (!foundSomething){
        std::cout << "You don't find anything new here. " << endl;
    }

}
