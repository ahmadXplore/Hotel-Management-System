#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <iomanip>
#include <algorithm>
#include <memory>
#include <unordered_map>
#include <vector>
#include <utility>
#include <fstream>
#include <chrono>
using namespace std;

#define MAX_REQUESTS 100

void showLoading(const string& message, int duration = 2000) {
    cout << message;
    for (int i = 0; i < 3; ++i) {
        Sleep(duration / 6);
        cout << ".";
        cout.flush();
    }
    cout << endl;
    Sleep(duration / 2);
}

struct FeedbackNode {
    string guestName;
    int rating;
    string comment;
    FeedbackNode* left;
    FeedbackNode* right;

    FeedbackNode(string name, int stars, string feedbackComment) {
        guestName = name;
        rating = stars;
        comment = feedbackComment;
        left = nullptr;
        right = nullptr;
    }
};

class FeedbackSystem {
    FeedbackNode* root;

    FeedbackNode* insertFeedbackRec(FeedbackNode* node, string name, int rating, string comment) {
        if (node == nullptr) {
            return new FeedbackNode(name, rating, comment);
        }

        if (rating <= 3) {
            node->left = insertFeedbackRec(node->left, name, rating, comment);
        }
        else {
            node->right = insertFeedbackRec(node->right, name, rating, comment);
        }

        return node;
    }

    void displayFeedbackRec(FeedbackNode* node, bool showLowRatings) {
        if (node == nullptr) {
            return;
        }

        if (showLowRatings) {
            displayFeedbackRec(node->left, showLowRatings);
            if (node->rating <= 3) {
                cout << "Guest: " << node->guestName << endl
                    << "Rating: " << string(node->rating, '*') << endl
                    << "Comment: " << node->comment << endl
                    << "------------------------" << endl;
            }
        }
        else {
            displayFeedbackRec(node->right, showLowRatings);
            if (node->rating > 3) {
                cout << "Guest: " << node->guestName << endl
                    << "Rating: " << string(node->rating, '*') << endl
                    << "Comment: " << node->comment << endl
                    << "------------------------" << endl;
            }
        }
    }

    void cleanupBST(FeedbackNode* node) {
        if (node == nullptr) return;
        cleanupBST(node->left);
        cleanupBST(node->right);
        delete node;
    }

    int countFeedbackRec(FeedbackNode* node) {
        if (node == nullptr) return 0;
        return 1 + countFeedbackRec(node->left) + countFeedbackRec(node->right);
    }

    float calculateAverageRec(FeedbackNode* node, int& count, int& sum) {
        if (node == nullptr) return 0;

        count++;
        sum += node->rating;

        calculateAverageRec(node->left, count, sum);
        calculateAverageRec(node->right, count, sum);

        return static_cast<float>(sum) / count;
    }

public:
    FeedbackSystem() {
        root = nullptr;
    }

    void addFeedback(string guestName, int rating, string comment) {
        if (rating < 1 || rating > 5) {
            cout << "Invalid rating. Please enter a rating between 1 and 5 stars." << endl;
            return;
        }
        root = insertFeedbackRec(root, guestName, rating, comment);
        recordFeedback(guestName, rating, comment);
        cout << "Feedback recorded successfully!" << endl;
    }

    void displayLowRatings() {
        cout << " Feedback Ratings (3 stars or less): " << endl;
        cout << "=================================== " << endl;
        displayFeedbackRec(root, true);
    }

    void displayHighRatings() {
        cout << " Feedback Ratings (Above 3 stars): " << endl;
        cout << "================================= " << endl;
        displayFeedbackRec(root, false);
    }

    int getTotalFeedback() {
        return countFeedbackRec(root);
    }

    float getAverageRating() {
        int count = 0, sum = 0;
        if (root == nullptr) {
            return 0;
        }
        return calculateAverageRec(root, count, sum);
    }

    void recordFeedback(const string& guestName, int rating, const string& comment) {
        ofstream feedbackFile("D://University Project 2//Database//guest_feedback.txt", ios::app);
        if (feedbackFile) {
            auto now = chrono::system_clock::now();
            auto time = chrono::system_clock::to_time_t(now);
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &time);

            feedbackFile << "Date: " << timeStr
                << "Guest: " << guestName << endl
                << "Rating: " << string(rating, '*') << endl
                << "Comment: " << comment << endl
                << "------------------------" << endl;
            feedbackFile.close();
        }
    }

    void viewFeedbackHistory() {
        ifstream feedbackFile("D://University Project 2//Database//guest_feedback.txt");
        if (feedbackFile) {
            cout << "\nFeedback History:\n";
            cout << string(50, '=') << endl;
            string line;
            while (getline(feedbackFile, line)) {
                cout << line << endl;
            }
            feedbackFile.close();
        }
        else {
            cout << "No feedback history available." << endl;
        }
    }

    ~FeedbackSystem() {
        cleanupBST(root);
    }
};

struct BookedRoom {
    int roomNumber;
    string customerName;
    string roomType;
    BookedRoom* next;

    BookedRoom(int room, string name, string type) {
        roomNumber = room;
        customerName = name;
        roomType = type;
        next = nullptr;
    }
};

struct Room {
    int id;
    string type;
    string status;
    Room* next;

    Room(int roomId, string roomType, string roomStatus) {
        id = roomId;
        type = roomType;
        status = roomStatus;
        next = nullptr;
    }
};

struct Floor {
    int id;
    Room* roomsHead;
    Floor* next;

    Floor(int floorId) {
        id = floorId;
        roomsHead = nullptr;
        next = nullptr;
    }
};

struct BookingRequest {
    string customerName;
    string roomType;
    int nights;
    int priority;
    int floor;
    int persons;


    BookingRequest() {
        customerName = "";
        roomType = "";
        nights = 0;
        priority = 0;
        floor = 0;
        persons = 0;

    }

    BookingRequest(string name, string room, int nightCount, int pri, int fl, int pers) {
        customerName = name;
        roomType = room;
        nights = nightCount;
        priority = pri;
        floor = fl;
        persons = pers;

    }
};

class BookingStack {
    BookingRequest undoStack[MAX_REQUESTS];
    int stackSize;
    BookingRequest canceledRequests[MAX_REQUESTS];
    int canceledSize;

public:
    BookingStack() {
        stackSize = 0;
        canceledSize = 0;
    }

    void push(const BookingRequest& request) {
        if (stackSize < MAX_REQUESTS) {
            undoStack[stackSize++] = request;
        }
        else {
            cout << "Stack is full!" << endl;
        }
    }

    void pop() {
        if (stackSize > 0) {
            BookingRequest lastRequest = undoStack[--stackSize];
            canceledRequests[canceledSize++] = lastRequest;
            recordCanceledRequest(lastRequest);
            cout << "Undoing last request for customer: " << lastRequest.customerName << endl;
        }
        else {
            cout << "No requests to undo!" << endl;
        }
    }

    void showCanceledRequests() {
        if (canceledSize == 0) {
            cout << "No canceled requests to show." << endl;
            return;
        }

        cout << " Canceled Requests: " << endl;
        cout << "=================== " << endl;
        for (int i = 0; i < canceledSize; ++i) {
            printRequest(canceledRequests[i]);
        }
    }

    void printRequest(const BookingRequest& request) {
        cout << "Customer: " << request.customerName << endl;
        cout << "Room Type: " << request.roomType << endl;
        cout << "Nights: " << request.nights << endl;
        cout << "Priority Level: " << request.priority << endl;
        cout << "Floor: " << request.floor << endl;
        cout << "Number of Persons: " << request.persons << endl;

        cout << "-----------------------" << endl;
    }

    bool isEmpty() {
        return stackSize == 0;
    }

    void recordCanceledRequest(const BookingRequest& request) {
        ofstream cancelFile("D://University Project 2//Database//canceled_bookings.txt", ios::app);
        if (cancelFile) {
            auto now = chrono::system_clock::now();
            auto time = chrono::system_clock::to_time_t(now);
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &time);

            cancelFile << "Date: " << timeStr
                << "Customer: " << request.customerName << endl
                << "Room Type: " << request.roomType << endl
                << "Nights: " << request.nights << endl
                << "Floor: " << request.floor << endl
                << "Persons: " << request.persons << endl
                << "------------------------" << endl;
            cancelFile.close();
        }
    }
};

class BookingQueue {
private:
    BookingRequest requests[MAX_REQUESTS];
    int size;

    void sortQueue() {
        for (int i = 0; i < size - 1; ++i) {
            for (int j = 0; j < size - i - 1; ++j) {
                if (requests[j].priority < requests[j + 1].priority) {
                    BookingRequest temp = requests[j];
                    requests[j] = requests[j + 1];
                    requests[j + 1] = temp;
                }
            }
        }
    }

public:
    BookingQueue() {
        size = 0;
    }

    void addRequest(const BookingRequest& request) {
        if (size < MAX_REQUESTS) {
            if (request.priority < 1 || request.priority > 3) {
                cout << "Invalid priority level. Please enter 1 (Min), 2 (Regular), or 3 (Max)." << endl;
                return;
            }

            requests[size++] = request;
            sortQueue();
        }
        else {
            cout << "Booking queue is full!" << endl;
        }
    }

    void processRequests() {
        if (size == 0) {
            cout << "No booking requests to process." << endl;
            return;
        }

        cout << " Processing Booking Requests: " << endl;
        cout << "============================ " << endl;

        cout << " --- MAX Priority Requests --- " << endl;
        for (int i = 0; i < size; i++) {
            if (requests[i].priority == 3) {
                printRequest(requests[i]);
            }
        }

        cout << " --- REGULAR Priority Requests --- " << endl;
        for (int i = 0; i < size; i++) {
            if (requests[i].priority == 2) {
                printRequest(requests[i]);
            }
        }

        cout << " --- MIN Priority Requests --- " << endl;
        for (int i = 0; i < size; i++) {
            if (requests[i].priority == 1) {
                printRequest(requests[i]);
            }
        }

        size = 0;
    }

    void printRequest(const BookingRequest& request) {
        string priorityStr;
        switch (request.priority) {
        case 3: priorityStr = "Max"; break;
        case 2: priorityStr = "Regular"; break;
        case 1: priorityStr = "Min"; break;
        default: priorityStr = "Unknown"; break;
        }

        cout << "Customer: " << request.customerName << endl;
        cout << "Room Type: " << request.roomType << endl;
        cout << "Nights: " << request.nights << endl;
        cout << "Priority Level: " << priorityStr << endl;
        cout << "Floor: " << request.floor << endl;
        cout << "Number of Persons: " << request.persons << endl;
        cout << "-----------------------" << endl;
    }
    bool isEmpty() {
        return size == 0;
    }
};

class ContinentalHotel {
private:
    Floor* hotel;
    int totalFloors;
    int roomsPerFloor;
    int totalBookedRooms;
    BookedRoom* bookedRoomsStack;
    struct RoomIndex {
        unordered_map<string, vector<pair<int, int>>> availableRooms; // type -> {floor, room}

        void addRoom(const string& type, int floor, int room) {
            availableRooms[type].push_back({ floor, room });
        }

        void removeRoom(const string& type, int floor, int room) {
            if (availableRooms.find(type) != availableRooms.end()) {
                auto& rooms = availableRooms[type];
                rooms.erase(
                    std::remove_if(rooms.begin(), rooms.end(),
                        [floor, room](const pair<int, int>& p) {
                            return p.first == floor && p.second == room;
                        }),
                    rooms.end()
                );
            }
        }
    };

public:
    ContinentalHotel() {
        hotel = nullptr;
        totalFloors = 0;
        roomsPerFloor = 0;
        totalBookedRooms = 0;
        bookedRoomsStack = nullptr;
    }

    void pushBookedRoom(int roomNumber, string customerName, string roomType) {
        BookedRoom* newBooking = new BookedRoom(roomNumber, customerName, roomType);
        newBooking->next = bookedRoomsStack;
        bookedRoomsStack = newBooking;
        totalBookedRooms++;

        if (totalBookedRooms >= 5) {
            cout << " Retrieving all booked rooms data: " << endl;
            cout << "================================ " << endl;
            BookedRoom* current = bookedRoomsStack;
            int count = 1;

            while (current != nullptr) {
                cout << count << ". Room " << current->roomNumber << " - Booked by: " << current->customerName << " (Type: " << current->roomType << ")\n";
                current = current->next;
                count++;
            }
            cout << "\nTotal booked rooms: " << totalBookedRooms << endl;
        }
    }

    void showBookedRooms() {
        if (totalBookedRooms == 0) {
            cout << " No rooms have been booked yet " << endl;
            return;
        }

        cout << " Current Booked Rooms: " << endl;
        cout << "==================== " << endl;
        BookedRoom* current = bookedRoomsStack;
        int count = 1;

        while (current != nullptr) {
            cout << count << ". Room " << current->roomNumber
                << " - Booked by: " << current->customerName
                << " (Type: " << current->roomType << ") " << endl;
            current = current->next;
            count++;
        }
        cout << " Total booked rooms: " << totalBookedRooms << endl;
    }

    void initializeHotel() {
        try {
            while (hotel != nullptr) {
                Floor* tempFloor = hotel;
                while (tempFloor->roomsHead != nullptr) {
                    Room* tempRoom = tempFloor->roomsHead;
                    tempFloor->roomsHead = tempFloor->roomsHead->next;
                    delete tempRoom;
                }
                hotel = hotel->next;
                delete tempFloor;
            }

            cout << "Enter the number of floors in the hotel: ";
            cin >> totalFloors;

            cout << "Enter the number of rooms per floor: ";
            cin >> roomsPerFloor;

            if (totalFloors <= 0 || roomsPerFloor <= 0) {
                throw invalid_argument("Number of floors and rooms must be positive");
            }

            if (totalFloors > 100 || roomsPerFloor > 50) {
                throw invalid_argument("Hotel size exceeds maximum limits");
            }

            for (int i = 1; i <= totalFloors; ++i) {
                Floor* newFloor = new Floor(i);

                for (int j = 1; j <= roomsPerFloor; ++j) {
                    string roomType;
                    if (j % 3 == 1) {
                        roomType = "Single";
                    }
                    else if (j % 3 == 2) {
                        roomType = "Double";
                    }
                    else {
                        roomType = "Suite";
                    }
                    Room* newRoom = new Room(i * 100 + j, roomType, "Ready");

                    if (!newFloor->roomsHead) {
                        newFloor->roomsHead = newRoom;
                    }
                    else {
                        Room* tempRoom = newFloor->roomsHead;
                        while (tempRoom->next) {
                            tempRoom = tempRoom->next;
                        }
                        tempRoom->next = newRoom;
                    }
                }

                if (!hotel) {
                    hotel = newFloor;
                }
                else {
                    Floor* tempFloor = hotel;
                    while (tempFloor->next) {
                        tempFloor = tempFloor->next;
                    }
                    tempFloor->next = newFloor;
                }
            }

            cout << "Hotel initialized with " << totalFloors << " floors and " << roomsPerFloor << " rooms per floor." << endl;
        }
        catch (const exception& e) {
            cout << "Error initializing hotel: " << e.what() << endl;
            totalFloors = 0;
            roomsPerFloor = 0;
        }
    }

    void showAvailableRooms() {
        if (!hotel) {
            cout << "Hotel not initialized. Please initialize the hotel first." << endl;
            return;
        }

        Floor* tempFloor = hotel;
        while (tempFloor) {
            cout << " Floor " << tempFloor->id << ":" << endl;
            cout << "---------------- " << endl;

            Room* tempRoom = tempFloor->roomsHead;
            while (tempRoom) {
                cout << "Room " << tempRoom->id
                    << " (" << tempRoom->type << ") - Status: " << tempRoom->status << endl;
                tempRoom = tempRoom->next;
            }
            tempFloor = tempFloor->next;
        }
    }

    bool bookRoom(const BookingRequest& request) {
        if (!hotel) {
            cout << "Hotel not initialized. Please initialize the hotel first " << endl;
            return false;
        }

        Floor* tempFloor = hotel;
        bool roomFound = false;

        while (tempFloor != nullptr && !roomFound) {
            if (tempFloor->id == request.floor) {
                Room* tempRoom = tempFloor->roomsHead;
                while (tempRoom != nullptr) {
                    if (tempRoom->type == request.roomType && tempRoom->status == "Ready") {
                        tempRoom->status = "Booked";
                        cout << " Success! Room " << tempRoom->id << " has been booked on Floor " << tempFloor->id << " for " << request.customerName << "!" << endl;

                        pushBookedRoom(tempRoom->id, request.customerName, tempRoom->type);
                        recordBooking(request, tempRoom->id, tempFloor->id);
                        updateRoomStatusRecord();
                        return true;
                    }
                    tempRoom = tempRoom->next;
                }
                cout << "\nNo rooms of type " << request.roomType << " available on floor " << request.floor << endl;
                cout << "Checking other floors..." << endl;
                break;
            }
            tempFloor = tempFloor->next;
        }

        tempFloor = hotel;
        while (tempFloor != nullptr && !roomFound) {
            if (tempFloor->id != request.floor) {
                Room* tempRoom = tempFloor->roomsHead;
                while (tempRoom != nullptr) {
                    if (tempRoom->type == request.roomType && tempRoom->status == "Ready") {
                        char choice;
                        cout << " Room " << tempRoom->id << " of type " << tempRoom->type << " is available on floor " << tempFloor->id << endl;

                        cout << "Would you like to book this room? (y/n): ";
                        cin >> choice;

                        if (choice == 'y' || choice == 'Y') {
                            tempRoom->status = "Booked";
                            cout << " Success! Room " << tempRoom->id << " has been booked on Floor " << tempFloor->id << " for " << request.customerName << "!" << endl;

                            pushBookedRoom(tempRoom->id, request.customerName, tempRoom->type);
                            recordBooking(request, tempRoom->id, tempFloor->id);
                            updateRoomStatusRecord();
                            return true;
                        }
                    }
                    tempRoom = tempRoom->next;
                }
            }
            tempFloor = tempFloor->next;
        }

        cout << " Sorry, no rooms of type " << request.roomType << " are available in the hotel." << endl;

        cout << " Available rooms in the hotel:" << endl;
        cout << "----------------------------" << endl;
        tempFloor = hotel;
        bool alternativesFound = false;

        while (tempFloor != nullptr) {
            Room* tempRoom = tempFloor->roomsHead;
            while (tempRoom != nullptr) {
                if (tempRoom->status == "Ready") {
                    cout << "Room " << tempRoom->id << " (" << tempRoom->type
                        << ") on Floor " << tempFloor->id << endl;
                    alternativesFound = true;
                }
                tempRoom = tempRoom->next;
            }
            tempFloor = tempFloor->next;
        }

        if (!alternativesFound) {
            cout << "No rooms are currently available in the hotel." << endl;
        }

        return false;
    }

    void clearBookedRooms() {
        while (bookedRoomsStack != nullptr) {
            BookedRoom* temp = bookedRoomsStack;
            bookedRoomsStack = bookedRoomsStack->next;
            delete temp;
        }
        totalBookedRooms = 0;
    }

    void saveHotelState(const string& filename) {
        ofstream file(filename);
        if (!file) {
            cout << "Error: Unable to create save file" << endl;
            return;
        }

        // Save hotel configuration
        file << totalFloors << " " << roomsPerFloor << " " << totalBookedRooms << endl;

        // Save floor and room information
        Floor* currentFloor = hotel;
        while (currentFloor != nullptr) {
            file << "Floor " << currentFloor->id << endl;
            Room* currentRoom = currentFloor->roomsHead;
            while (currentRoom != nullptr) {
                file << currentRoom->id << " "
                    << currentRoom->type << " "
                    << currentRoom->status << endl;
                currentRoom = currentRoom->next;
            }
            currentFloor = currentFloor->next;
        }

        // Save booked rooms information
        file << "BookedRooms" << endl;
        BookedRoom* currentBooking = bookedRoomsStack;
        while (currentBooking != nullptr) {
            file << currentBooking->roomNumber << " "
                << currentBooking->customerName << " "
                << currentBooking->roomType << endl;
            currentBooking = currentBooking->next;
        }

        file.close();
        cout << "Hotel state saved successfully!" << endl;
    }

    void loadHotelState(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cout << "No saved state found" << endl;
            return;
        }

        // Clear existing hotel state
        while (hotel != nullptr) {
            Floor* tempFloor = hotel;
            while (tempFloor->roomsHead != nullptr) {
                Room* tempRoom = tempFloor->roomsHead;
                tempFloor->roomsHead = tempFloor->roomsHead->next;
                delete tempRoom;
            }
            hotel = hotel->next;
            delete tempFloor;
        }
        clearBookedRooms();

        // Load hotel configuration
        file >> totalFloors >> roomsPerFloor >> totalBookedRooms;

        string line;
        getline(file, line); // Clear the newline

        // Load floors and rooms
        while (getline(file, line)) {
            if (line == "BookedRooms") break;

            if (line.substr(0, 5) == "Floor") {
                int floorId = stoi(line.substr(6));
                Floor* newFloor = new Floor(floorId);

                // Read rooms for this floor
                while (getline(file, line) && line.substr(0, 5) != "Floor") {
                    istringstream iss(line);
                    int roomId;
                    string roomType, roomStatus;
                    iss >> roomId >> roomType >> roomStatus;

                    Room* newRoom = new Room(roomId, roomType, roomStatus);

                    if (!newFloor->roomsHead) {
                        newFloor->roomsHead = newRoom;
                    }
                    else {
                        Room* tempRoom = newFloor->roomsHead;
                        while (tempRoom->next) {
                            tempRoom = tempRoom->next;
                        }
                        tempRoom->next = newRoom;
                    }
                }

                // Add floor to hotel
                if (!hotel) {
                    hotel = newFloor;
                }
                else {
                    Floor* tempFloor = hotel;
                    while (tempFloor->next) {
                        tempFloor = tempFloor->next;
                    }
                    tempFloor->next = newFloor;
                }

                if (line.substr(0, 5) == "Floor") {
                    file.seekg(-line.length() - 1, ios::cur); // Go back to process next floor
                }
            }
        }

        // Load booked rooms
        while (getline(file, line)) {
            if (!line.empty()) {
                istringstream iss(line);
                int roomNumber;
                string customerName, roomType;
                iss >> roomNumber >> customerName >> roomType;
                pushBookedRoom(roomNumber, customerName, roomType);
            }
        }

        file.close();
        cout << "Hotel state loaded successfully!" << endl;
    }

    void recordBooking(const BookingRequest& request, int roomNumber, int floor) {
        ofstream bookingFile("D://University Project 2//Database//bookings_record.txt", ios::app);
        if (bookingFile) {
            auto now = chrono::system_clock::now();
            auto time = chrono::system_clock::to_time_t(now);
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &time);

            bookingFile << "Date: " << timeStr
                << "Customer: " << request.customerName << endl
                << "Room: " << roomNumber << " (Floor " << floor << ")" << endl
                << "Type: " << request.roomType << endl
                << "Nights: " << request.nights << endl
                << "Persons: " << request.persons << endl
                << "------------------------" << endl;
            bookingFile.close();
        }
    }

    void updateRoomStatusRecord() {
        ofstream statusFile("room_status.txt");
        if (statusFile) {
            auto now = chrono::system_clock::now();
            auto time = chrono::system_clock::to_time_t(now);
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &time);

            statusFile << "Room Status Report - " << timeStr << endl;
            statusFile << "=========================" << endl;

            Floor* tempFloor = hotel;
            while (tempFloor) {
                statusFile << "Floor " << tempFloor->id << ":" << endl;
                Room* tempRoom = tempFloor->roomsHead;
                while (tempRoom) {
                    statusFile << "Room " << tempRoom->id
                        << " (" << tempRoom->type << ") - "
                        << tempRoom->status << endl;
                    tempRoom = tempRoom->next;
                }
                statusFile << "------------------------" << endl;
                tempFloor = tempFloor->next;
            }
            statusFile.close();
        }
    }

    void viewBookingHistory() {
        ifstream bookingFile("D://University Project 2//Database//bookings_record.txt");
        if (bookingFile) {
            cout << "\nBooking History:\n";
            cout << string(50, '=') << endl;
            string line;
            while (getline(bookingFile, line)) {
                cout << line << endl;
            }
            bookingFile.close();
        }
        else {
            cout << "No booking history available." << endl;
        }
    }

    ~ContinentalHotel() {
        while (hotel != nullptr) {
            Floor* tempFloor = hotel;
            while (tempFloor->roomsHead != nullptr) {
                Room* tempRoom = tempFloor->roomsHead;
                tempFloor->roomsHead = tempFloor->roomsHead->next;
                delete tempRoom;
            }
            hotel = hotel->next;
            delete tempFloor;
        }

        while (bookedRoomsStack != nullptr) {
            BookedRoom* temp = bookedRoomsStack;
            bookedRoomsStack = bookedRoomsStack->next;
            delete temp;
        }
    }
};

class Logger {
private:
    ofstream logFile;

public:
    Logger(const string& filename) {
        logFile.open(filename, ios::app);
    }

    void log(const string& message) {
        auto now = chrono::system_clock::now();
        auto time = chrono::system_clock::to_time_t(now);
        char timeStr[26];
        ctime_s(timeStr, sizeof(timeStr), &time);
        logFile << timeStr << ": " << message << endl;
    }

    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
};

void welcomeScreen() {
    const int consoleWidth = 200;
    const int padding = (consoleWidth - 120) / 2;
    cout << endl << endl << endl << endl;
    system("color 6");




    cout << setw(padding) << "" << "##       ##  ########  ##        ######    ######   ##       ##  ########      ########  ######    ########## ##    ##  ########" << endl;
    cout << setw(padding) << "" << "##       ##  ##        ##       ##        ##    ##  ###     ###  ##               ##    ##    ##       ##     ##    ##  ##      " << endl;
    cout << setw(padding) << "" << "##   #   ##  ######    ##       ##        ##    ##  ## #   # ##  ######           ##    ##    ##       ##     ########  ######  " << endl;
    cout << setw(padding) << "" << "## ## ## ##  ##        ##       ##        ##    ##  ##  ###  ##  ##               ##    ##    ##       ##     ##    ##  ##      " << endl;
    cout << setw(padding) << "" << "###########  ########  ########  ######    ######   ##       ##  ########         ##     ######        ##     ##    ##  ########" << endl;
    cout << endl;


    cout << setw(58) << "" << " ######   ######   ##    ##  ########  ####  ##    ##  ########  ##    ##  ########    ###     ##" << endl;
    cout << setw(58) << "" << "##    ## ##    ##  ###   ##     ##      ##   ###   ##  ##        ###   ##     ##      ## ##    ##" << endl;
    cout << setw(58) << "" << "##       ##    ##  ## ## ##     ##      ##   ####  ##  ######    ####  ##     ##     ##   ##   ##" << endl;
    cout << setw(58) << "" << "##       ##    ##  ##  ####     ##      ##   ## ## ##  ##        ## ## ##     ##    #########  ##" << endl;
    cout << setw(58) << "" << " ######   ######   ##    ##     ##     ####  ##  ####  ########  ##  ####     ##    ##     ##  ########" << endl;
    cout << endl << endl;
}




void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void displayMenu() {
    const int consoleWidth = 220;
    const int padding = (consoleWidth - 88) / 2;

    cout << endl << endl << endl << endl;


    setColor(6);  // Gold
    cout << setw(padding) << "" << "*--------------------------------*" << endl;
    cout << setw(padding) << "" << "|    Continental Hotel System    |" << endl;
    cout << setw(padding) << "" << "*--------------------------------*" << endl;
    cout << endl;


    setColor(15);
    cout << setw(padding) << "" << "Hotel Management Options:" << endl;
    cout << endl;

    setColor(11);
    cout << setw(padding) << "" << "1. Initialize Hotel" << endl;
    cout << setw(padding) << "" << "2. Show Available Rooms" << endl;
    cout << endl;

    setColor(10);
    cout << setw(padding) << "" << "3. Make a Booking Request" << endl;
    cout << setw(padding) << "" << "4. Undo Last Booking Request" << endl;
    cout << setw(padding) << "" << "5. Show Canceled Requests" << endl;
    cout << setw(padding) << "" << "6. Process Booking Requests" << endl;
    cout << setw(padding) << "" << "7. Show Booked Rooms Status" << endl;
    cout << endl;

    setColor(13);
    cout << setw(padding) << "" << "8. Add Guest Feedback" << endl;
    cout << setw(padding) << "" << "9. View Guest Feedback" << endl;
    cout << endl;

    setColor(14);
    cout << setw(padding) << "" << "10. Save Hotel State" << endl;
    cout << setw(padding) << "" << "11. Load Hotel State" << endl;
    cout << endl;

    setColor(15);
    cout << setw(padding) << "" << "12. View Booking History" << endl;
    cout << setw(padding) << "" << "13. View Feedback History" << endl;
    cout << endl;

    setColor(12);
    cout << setw(padding) << "" << "0. Exit" << endl;
    cout << endl;

    setColor(15);
    cout << setw(padding) << "" << "*-----------------*" << endl;
    cout << setw(padding) << "" << "Enter your choice: ";
}

void validateRoomType(string& roomType) {
    // Convert to lowercase for comparison
    transform(roomType.begin(), roomType.end(), roomType.begin(), ::tolower);

    while (roomType != "single" && roomType != "double" && roomType != "suite") {
        cout << "Invalid room type. Please enter Single, Double, or Suite: ";
        cin >> roomType;
        transform(roomType.begin(), roomType.end(), roomType.begin(), ::tolower);
    }

    // Capitalize first letter for consistency
    roomType[0] = toupper(roomType[0]);
}

// Add configuration management
struct HotelConfig {
    int maxFloors = 100;
    int maxRoomsPerFloor = 50;
    int maxBookingDays = 30;
    vector<string> roomTypes = { "Single", "Double", "Suite" };

    static HotelConfig& getInstance() {
        static HotelConfig instance;
        return instance;
    }
};

int main() {
    ContinentalHotel hotel;
    BookingQueue bookingQueue;
    BookingStack bookingStack;
    FeedbackSystem feedback;

    const int consoleWidth = 300;
    const int padding1 = (consoleWidth - 88) / 2;


    welcomeScreen();
    cout << endl << endl;

    setColor(7);
    cout << setw(padding1) << " Press Enter to Start...";

    cin.clear();
    cin.sync();
    cin.get();

    setColor(14);
    showLoading("Initializing system", 2000);
    system("cls");

    int choice;
    do {
        displayMenu();
        cin >> choice;
        system("cls");

        switch (choice) {
        case 1:
            setColor(11);
            hotel.initializeHotel();
            break;

        case 2:
            setColor(11);
            hotel.showAvailableRooms();
            break;

        case 3: {
            setColor(10);

            string name, roomType;
            int nights, floor, priority, persons;

            cout << "Enter customer name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter room type (Single, Double, Suite): ";
            cin >> roomType;
            validateRoomType(roomType);

            cout << "Enter number of nights: ";
            cin >> nights;

            cout << "Enter floor: ";
            cin >> floor;

            cout << "Enter number of persons: ";
            cin >> persons;

            cout << "Enter priority (1-3): ";
            cin >> priority;

            BookingRequest request(name, roomType, nights, priority, floor, persons);
            if (hotel.bookRoom(request)) {
                setColor(14);
                bookingQueue.addRequest(request);
                bookingStack.push(request);
            }
            break;
        }

        case 4:
            setColor(10);
            bookingStack.pop();
            break;

        case 5:
            setColor(10);
            bookingStack.showCanceledRequests();
            break;

        case 6:
            setColor(10);
            bookingQueue.processRequests();
            break;

        case 7:
            setColor(11);
            hotel.showBookedRooms();
            break;

        case 8: {
            setColor(13);
            string guestName, comment;
            int rating;

            cout << "Enter guest name: ";
            cin.ignore();
            getline(cin, guestName);

            cout << "Enter rating (1-5 stars): ";
            cin >> rating;

            cout << "Enter feedback comment: ";
            cin.ignore();
            getline(cin, comment);

            feedback.addFeedback(guestName, rating, comment);
            break;
        }

        case 9: {
            setColor(13);
            cout << "*-----------------------*" << endl;
            cout << "|   Feedback Summary    |" << endl;
            cout << "*-----------------------*" << endl;
            cout << endl;

            cout << "Total feedback received: " << feedback.getTotalFeedback() << endl;
            cout << "Average rating: " << fixed << setprecision(1)
                << feedback.getAverageRating() << " stars" << endl << endl;

            feedback.displayHighRatings();
            feedback.displayLowRatings();
            break;
        }

        case 10: {
            setColor(14);
            string filename;
            cout << "Enter filename to save hotel state: ";
            cin >> filename;
            hotel.saveHotelState(filename + ".txt");
            break;
        }

        case 11: {
            setColor(14);
            string filename;
            cout << "Enter filename to load hotel state: ";
            cin >> filename;
            hotel.loadHotelState(filename + ".txt");
            break;
        }

        case 12:
            setColor(15);
            hotel.viewBookingHistory();
            break;

        case 13:
            setColor(15);
            feedback.viewFeedbackHistory();
            break;

        case 0:
            setColor(12);
            cout << "Thank you for using Continental Hotel System" << endl;
            cout << "Exiting..." << endl;
            break;

        default:
            setColor(12);
            cout << "Invalid choice. Please try again " << endl;
            break;
        }

        if (choice != 0) {
            setColor(14);
            showLoading("Returning to main menu", 6000);
            system("cls");
        }
    } while (choice != 0);

    setColor(7);
    return 0;
}