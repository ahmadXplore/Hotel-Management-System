# 🏨 Continental Hotel Management System (C++)

A **console-based Hotel Management System** built in **C++**, designed to handle bookings, cancellations, feedback, room status tracking, and customer history management.  
This project uses advanced C++ concepts such as **OOP**, **data structures (Stack, Queue, BST, Linked Lists)**, **file handling**, and **exception handling** to simulate a real-world hotel system.

---

## ✨ Features

### 🏢 Hotel Management
- Initialize the hotel with custom **floors** and **rooms per floor**
- Display all **available rooms** with types and status
- Automatically assign room types: *Single, Double, Suite*

### 🛏️ Booking System
- Add new booking requests with **priority levels**
- Book rooms on a specific floor or offer alternatives
- Undo last booking (using Stack)
- Process all booking requests by priority (using Queue)
- Save and load complete hotel state from file

### 📋 Feedback Management
- Collect feedback from guests with **star ratings (1–5)**
- Store feedback in a **Binary Search Tree (BST)**  
  - Low ratings (≤3) stored on left side  
  - High ratings (>3) stored on right side
- Display all feedbacks and compute **average ratings**
- Automatically record all feedback to file

### 💾 Data Persistence
All data is saved in local files:
- `bookings_record.txt` – Booking history  
- `guest_feedback.txt` – Guest feedbacks  
- `canceled_bookings.txt` – Canceled requests  
- `room_status.txt` – Current room status  
- Custom save files – Hotel state backups

### 🧠 Data Structures Used
| Feature | Data Structure |
|----------|----------------|
| Booking Undo | Stack |
| Booking Requests | Priority Queue (Array + Sorting) |
| Feedback Storage | Binary Search Tree (BST) |
| Hotel Layout | Linked Lists (Floors & Rooms) |

---

## ⚙️ Project Structure
```bash
ContinentalHotelSystem/
│
├── Project.cpp # Main source code
├── Database/
│ ├── bookings_record.txt
│ ├── guest_feedback.txt
│ ├── canceled_bookings.txt
│ └── room_status.txt
├── README.md # Project documentation
```
---

## 🧰 Technologies & Concepts

- **C++17**
- **OOP Principles** (Encapsulation, Inheritance, Polymorphism)
- **Stacks & Queues**
- **Linked Lists**
- **Binary Search Tree (BST)**
- **File Handling**
- **Exception Handling**
- **Chrono & Time Libraries**
- **Windows.h** for color and delay effects

---

## 🧾 How to Run

1. **Clone the repository**
   ```bash
   git clone https://github.com/ahmadXplore/Hotel-management-System.git
   cd Hotel-management-System
   ```
## Compile the project

Ensure you enable C++17 standard

Add the windows.h library support (Windows only)

Run the executable

The system will display a welcome screen

Follow the on-screen menu options

## 🖥️ Main Menu Options
 Option	Description:
1	Initialize Hotel
2	Show Available Rooms
3	Make a Booking Request
4	Undo Last Booking Request
5	Show Canceled Requests
6	Process Booking Requests
7	Show Booked Rooms
8	Add Guest Feedback
9	View Feedback Summary
10	Save Hotel State
11	Load Hotel State
12	View Booking History
13	View Feedback History
0	Exit the Program

## 🧮 Example Workflow

Initialize a hotel with 5 floors and 10 rooms per floor

Make a booking for John Doe (Suite, Floor 2, 2 nights)

Undo last request (booking stack feature)

Add feedback — “Great experience!” (5⭐)

View all feedback summaries and average ratings


## 📊 Output Snapshot
```bash
---------------------------------------
     Continental Hotel Management
---------------------------------------
1. Initialize Hotel
2. Show Available Rooms
3. Make a Booking Request
...
---------------------------------------
Enter your choice: 1

Enter the number of floors: 3
Enter the number of rooms per floor: 6
Hotel initialized successfully!
```

## License

This project is open-source and available under the MIT License.

## ❤️ Acknowledgements

This project was developed for academic learning and to demonstrate the integration of data structures with real-world problem-solving in C++.

## 🧑‍💻 Author

Muhammad Ahmad Asif
