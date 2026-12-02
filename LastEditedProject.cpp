#include <bits/stdc++.h>
using namespace std;


// 1. ARRAY: Blood Group Validation
const int GROUP_COUNT = 8;
string bloodGroups[GROUP_COUNT] =
{
    "A+", "A-", "B+", "B-",
    "AB+", "AB-", "O+", "O-"
};

// Convert lowercase letters to uppercase ("ab+" -> "AB+")
string toUpperStr(string str)
{
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - 32;
        }
    }
    return str;
}

// Validate blood group against the array
bool validBloodGroup(string bg)
{
    bg = toUpperStr(bg);
    for (int i = 0; i < GROUP_COUNT; i++)
    {
        if (bg == bloodGroups[i])
            return true;
    }
    return false;
}

// Safe integer input helper
int getIntInput(string command)
{
    int value;
    while (true)
    {
        cout << command;
        if (cin >> value)
        {
            return value;
        }
        cout << "Invalid input!\n Please enter a number.\n";
        cin.clear();
        cin.ignore(10000,'\n');
    }
}

// 2. SINGLY LINKED LIST: Donor Records
class Node
{
public:
    int id;
    string name;
    string bloodGroup;
    string phone;
    bool available;
    Node* next;

    Node(int i, string n, string bg, string p)
    {
        id = i;
        name = n;
        bloodGroup = bg;
        phone = p;
        available = true;
        next = NULL;
    }
};

// Insert a new donor at the end of the Singly Linked List
void insertDonor(Node*& head)
{
    int id = getIntInput("Enter Donor ID: ");

    Node* temp = head;
    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Sorry!\n Donor ID: " << id << " already exists!\n";
            return;
        }
        temp = temp->next;
    }

    string name, bg, phone;
    cout << "Enter Name: ";
    cin >> ws;
    getline(cin, name);

    cout << "Enter Blood Group(A+, A-, B+, B-, AB+, AB-, O+, O-): ";
    cin >> bg;
    bg = toUpperStr(bg);

    if (!validBloodGroup(bg))
    {
        cout << "Invalid blood group!\n";
        return;
    }

    cout << "Enter Phone Number: ";
    cin >> phone;

    Node* newNode = new Node(id, name, bg, phone);

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    cout << "Congratulation!\nDonor registered successfully!\n";
}

// Display all donors in a formatted table
void displayDonors(Node* head)
{
    if (head == NULL)
    {
        cout << "No donor records found!\n";
        return;
    }

    cout << "\n----------------------------------------------------------------------\n";
    cout << left << setw(8) << "ID"
         << setw(22) << "Name"
         << setw(14) << "Blood Group"
         << setw(16) << "Phone"
         << "Status\n";
    cout << "----------------------------------------------------------------------\n";

    Node* temp = head;
    while (temp != NULL)
    {
        cout << left << setw(8) << temp->id
             << setw(22) << temp->name
             << setw(14) << temp->bloodGroup
             << setw(16) << temp->phone
             << (temp->available ? "Available" : "Unavailable") << "\n";
        temp = temp->next;
    }
    cout << "----------------------------------------------------------------------\n";
}

// Search donor by ID
void searchDonor(Node* head)
{
    if (head == NULL)
    {
        cout << "No donor records found!\n";
        return;
    }

    int id = getIntInput("Enter Donor ID: ");
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\n--- Donor Found ---\n";
            cout << "ID           : " << temp->id << "\n";
            cout << "Name         : " << temp->name << "\n";
            cout << "Blood Group  : " << temp->bloodGroup << "\n";
            cout << "Phone        : " << temp->phone << "\n";
            cout << "Availability : " << (temp->available ? "Available" : "Unavailable") << "\n";
            return;
        }
        temp = temp->next;
    }

    cout <<"Donor not found!\n";
}

// Search available donors by blood group
void searchByBloodGroup(Node* head)
{
    string bg;
    cout << "Enter Blood Group to search: ";
    cin >> bg;
    bg = toUpperStr(bg);  //manualfunc

    if(!validBloodGroup(bg))
    {
        cout << "Invalid blood group!\n";
        return;
    }

    Node* temp = head;
    bool found = false;

    cout<<"\n--- Available Donors(" << bg << ") ---\n";
    while(temp != NULL)
    {
        if(temp->bloodGroup == bg && temp->available)
        {
            cout << "ID: " << temp->id
                 << " | Name: " << temp->name
                 << " | Phone: " << temp->phone <<endl;
            found = true;
        }
        temp = temp->next;
    }

    if(!found)
    {
        cout <<"No available donor found for this blood group "<< bg << "!\n";
    }
}

// Update donor details
void updateDonor(Node* head)
{
    if(head == NULL)
    {
        cout << "No donor records found!\n";
        return;
    }

    int id = getIntInput("Enter Donor ID to update: ");
    Node* temp = head;

    while(temp != NULL)
    {
        if(temp->id == id)
        {
            cout<< "Enter new phone number: ";
            cin>> temp->phone;

            int status = getIntInput("Enter availability (1 = Available, 0 = Unavailable): ");
            if(status != 0 && status != 1)
            {
                cout <<"Invalid availability choice!\n";
                return;
            }

            temp->available = (status == 1);
            cout << "Donor updated successfully!\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Donor not found!\n";
}

// Delete a donor from the Linked List
void deleteDonor(Node*& head)
{
    if (head == NULL)
    {
        cout << "No donor records found!\n";
        return;
    }

    int id = getIntInput("Enter Donor ID to delete: ");

    if (head->id == id)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "Donor deleted successfully!\n";
        return;
    }

    Node* temp = head;
    while(temp->next != NULL && temp->next->id != id)
    {
        temp = temp->next;
    }

    if(temp->next == NULL)
    {
        cout<< "Donor not found!\n";
        return;
    }

    Node* del = temp->next;
    temp->next = del->next;
    delete del;

    cout << "Donor deleted successfully!\n";
}


/// 3. STACK (LIFO): Completed Donation History

const int MAX_HISTORY = 100;

struct DonationRecord
{
    int requestID;
    string patientName;
    string bloodGroup;
    int donorID;
    string donorName;
};

class HistoryStack
{
private:
    DonationRecord stackData[MAX_HISTORY];
    int top;

public:
    HistoryStack()
    {
        top = -1;
    }

    bool isEmpty() //funcEmptyorNot
    {
        return (top == -1);
    }

    bool isFull()
    {
        return (top == MAX_HISTORY - 1);  //capacity
    }

    void push(int reqID, string pName, string bg, int dID, string dName)
    {
        if(isFull())
        {
            return;
        }
        top++;
        stackData[top].requestID = reqID;
        stackData[top].patientName = pName;
        stackData[top].bloodGroup = bg;
        stackData[top].donorID = dID;
        stackData[top].donorName = dName;
    }

    void displayHistory()
    {
        if (isEmpty())
        {
            cout<<"No completed donations in history yet!\n";
            return;
        }

        cout<<"\n--------COMPLETED DONATION HISTORY---------\n";
        for(int i = top; i >= 0; i--)
        {
            cout << "Request ID: " << stackData[i].requestID
                 << " | Patient: " << stackData[i].patientName
                 << " (" << stackData[i].bloodGroup << ")"
                 << " ----> Matched Donor: " << stackData[i].donorName
                 << " [ID: " << stackData[i].donorID << "]\n";
        }
    }
};

/// 4. CIRCULAR QUEUE (FIFO): Blood Requests

const int MAX_QUEUE = 100;

class Request
{
public:
    int requestID;
    string patientName;
    string bloodGroup;
};

class Queue
{
public:
    Request data[MAX_QUEUE];
    int front;
    int rear;
    int count;

    Queue()
    {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty()
    {
        return (count == 0);
    }

    bool isFull()
    {
        return (count == MAX_QUEUE);
    }

    bool requestIdExists(int id)
    {
        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX_QUEUE;
            if (data[index].requestID == id)
                return true;
        }
        return false;
    }

    // Enqueue a new patient blood request
    void enqueue()
    {
        if (isFull())
        {
            cout << "Sorry!  We can not take anymore requests right now.\n";
            return;
        }

        Request r;
        r.requestID = getIntInput("Enter Request ID: ");

        if (requestIdExists(r.requestID))
        {
            cout << "Sorry! This requested ID already exists in the Request List!\n";
            return;
        }

        cout << "Enter Patient Name: ";
        cin >> ws;
        getline(cin, r.patientName);

        cout << "Enter Required Blood Group: ";
        cin >> r.bloodGroup;
        r.bloodGroup = toUpperStr(r.bloodGroup);

        if (!validBloodGroup(r.bloodGroup))
        {
            cout << "Invalid blood group!\n";
            return;
        }

        rear = (rear + 1) % MAX_QUEUE;
        data[rear] = r;
        count++;

        cout << "Blood request added to list!\n";
    }

    // Dequeue & match request with an available donor from the Linked List
    void processNextRequest(Node* head, HistoryStack& history)
    {
        if(isEmpty())
        {
            cout << "No pending blood requests in the list!\n";
            return;
        }

        Request currentReq = data[front];

        cout << "\nAttempting to process Request ID: " << currentReq.requestID
             << " | Patient: " << currentReq.patientName
             << " | Needed: " << currentReq.bloodGroup << "\n";

        // Search Singly Linked List for an available donor with matching blood group
        Node* temp = head;
        Node* matchedDonor = NULL;

        while (temp != NULL)
        {
            if (temp->bloodGroup == currentReq.bloodGroup && temp->available)
            {
                matchedDonor = temp;
                break;
            }
            temp = temp->next;
        }

        if(matchedDonor == NULL)
        {
            cout << "\nSorry! No available donor with blood group " << currentReq.bloodGroup
                 << " found right now!\n";

            cout << "1. Keep request in the list \n";

            cout << "2. Cancel this request\n";


            int subChoice = getIntInput("Choose action: ");
            if (subChoice == 2)
            {
                front = (front + 1) % MAX_QUEUE;
                count--;
                cout << "Request removed from list.\n";
            }
            else
            {
                cout << "Request kept in the list until a donor becomes available.\n";
            }
            return;
        }

        // Mark donor as unavailable and log into Stack
        matchedDonor->available = false;
        history.push(currentReq.requestID, currentReq.patientName,
                     currentReq.bloodGroup, matchedDonor->id, matchedDonor->name);



        // Remove processed request from Circular Queue
        front = (front + 1) % MAX_QUEUE;
        count--;

        cout << "Congratulations! Request is fulfilled!\n";
        cout << "Assigned Donor : " << matchedDonor->name << " (ID: " << matchedDonor->id << ")\n";
        cout << "Donor Phone    : " << matchedDonor->phone << "\n";
        cout << "Donor Status   : Updated to Unavailable\n";
    }

    // Display all pending requests in the Circular Queue
    void displayRequests()
    {
        if (isEmpty())
        {
            cout << "No pending requests!\n";
            return;
        }

        cout << "\n--- PENDING BLOOD REQUESTS ---\n";
        for (int i = 0; i < count; i++)
        {
            int index = (front + i) % MAX_QUEUE;
            cout << (i + 1) << ". Request ID: " << data[index].requestID
                 << " | Patient: " << data[index].patientName
                 << " | Blood Group: " << data[index].bloodGroup << "\n";
        }
    }
};

// Free Linked List memory on exit
void freeList(Node*& head)
{
    while (head != NULL)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}


int main()
{
    Node* head = NULL;
    Queue requestQueue;
    HistoryStack donationHistory;

    int choice;

    do
    {
        cout << "\n============================================\n";
        cout << "       BLOOD DONOR MANAGEMENT SYSTEM        \n";
        cout << "============================================\n";
        cout << " 1. Register New Donor          \n";
        cout << " 2. Display All Donors          \n";
        cout << " 3. Search Donor by ID          \n";
        cout << " 4. Search Donor by Blood Group \n";
        cout << " 5. Update Donor Status/Phone   \n";
        cout << " 6. Delete Donor                \n";
        cout << " 7. Add Blood Request           \n";
        cout << " 8. Process Next Blood Request  \n";
        cout << " 9. Display Pending Requests    \n";
        cout << " 10. View Completed Donations   \n";
        cout << " 0. Exit\n";
        cout << "--------------------------------------------\n";

        choice = getIntInput("Enter your choice: ");

        switch (choice)
        {
        case 1:
            insertDonor(head);
            break;
        case 2:
            displayDonors(head);
            break;
        case 3:
            searchDonor(head);
            break;
        case 4:
            searchByBloodGroup(head);
            break;
        case 5:
            updateDonor(head);
            break;
        case 6:
            deleteDonor(head);
            break;
        case 7:
            requestQueue.enqueue();
            break;
        case 8:
            requestQueue.processNextRequest(head, donationHistory);
            break;
        case 9:
            requestQueue.displayRequests();
            break;
        case 10:
            donationHistory.displayHistory();
            break;
        case 0:
            cout << "Cleaning up memory and exiting program...\n";
            break;


        default:
            cout << "Invalid choice! Please select 0-10.\n";
        }

    }
    while (choice != 0);

    freeList(head);
    return 0;
}
