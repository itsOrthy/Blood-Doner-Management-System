#include <bits/stdc++.h>
using namespace std;


///ARRAY: Blood Group Validation
const int GROUP_COUNT = 8;
string bloodGroups[GROUP_COUNT] =
{
    "A+", "A-", "B+", "B-",
    "AB+", "AB-", "O+", "O-"
};

/// Convert lowercase letters to uppercase
string toUpperStr(string str)
{
    for (size_t i = 0; i < str.length(); i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - 32;
        }
    }
    return str;
}

/// Validate blood group against the array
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

/// Safe integer input helper
int getIntInput(string prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            return value;
        }
        cout << "[Error] Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}


///SINGLY LINKED LIST: Donor Records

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


///Case:1 .(Insert a new donor at the end of the Singly Linked List)
void insertDonor(Node*& head)
{
    int id = getIntInput("Enter Donor ID: ");

    Node* temp = head;
    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "[Error] Donor ID " << id << " already exists!\n";
            return;
        }
        temp = temp->next;
    }

    string name, bg, phone;
    cout << "Enter Name: ";
    cin >> ws;
    getline(cin, name);

    cout << "Enter Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
    cin >> bg;
    bg = toUpperStr(bg);

    if (!validBloodGroup(bg))
    {
        cout << "[Error] Invalid blood group!\n";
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

    cout << "[Success] Donor registered successfully!\n";
}


///Case: 2.(Display all donors in a formatted table)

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



///Case:3. ( Search donor by ID )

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

    cout << "Donor not found!\n";
}



/// Case:4 . (Search available donors by blood group)

void searchByBloodGroup(Node* head)
{
    string bg;
    cout << "Enter Blood Group to search: ";
    cin >> bg;
    bg = toUpperStr(bg);

    if (!validBloodGroup(bg))
    {
        cout << "[Error] Invalid blood group!\n";
        return;
    }

    Node* temp = head;
    bool found = false;

    cout << "\n--- Available Donors (" << bg << ") ---\n";
    while (temp != NULL)
    {
        if (temp->bloodGroup == bg && temp->available)
        {
            cout << "ID: " << temp->id
                 << " | Name: " << temp->name
                 << " | Phone: " << temp->phone << "\n";
            found = true;
        }
        temp = temp->next;
    }

    if (!found)
    {
        cout << "No available donor found for blood group " << bg << "!\n";
    }
}



int main()
{
    Node* head = NULL;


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
        cout << " 7. Sort Donors by ID           \n";
        cout << " 8. Add Blood Request           \n";
        cout << " 9. Process Next Blood Request \n";
        cout << "10. Display Pending Requests    \n";
        cout << "11. View Completed Donations    \n";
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

        case 0:
            cout << "Cleaning up memory and exiting program...\n";
            break;

        default:
            cout << "[Error] Invalid choice! Please select 0-11.\n";
        }

    }
    while (choice != 0);


    return 0;
}
