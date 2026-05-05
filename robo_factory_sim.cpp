#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Robot
{
private:
    int id;
    string type;
    string status;
    int upgraded;

public:
    Robot()
    {
        id = -1;
        type = "";
        status = "Empty";
        upgraded = 0;
    }

    void create(int i, string t)
    {
        id = i;
        type = t;
        status = "Assembled";
        upgraded = 0;
    }

    int getId() { return id; }
    string getStatus() { return status; }

    void setStatus(string s) { status = s; }
    void upgrade() { upgraded = 1; }

    void displayFull()
    {
        cout << "\n+----------------------------------+\n";
        cout << "          ROBOT DETAILS\n";
        cout << "+----------------------------------+\n";
        cout << "ID        : " << id << endl;
        cout << "Type      : " << type << endl;
        cout << "Status    : " << status << endl;

        if (upgraded)
            cout << "Upgraded  : Yes\n";
        else
            cout << "Upgraded  : No\n";

        cout << "+----------------------------------+\n";
    }

    void displayRow()
    {
        cout << "| " << id;

        if (id < 1000)
            cout << " ";

        cout << " | ";

        if (type == "Worker")
            cout << "Worker   ";
        else if (type == "Security")
            cout << "Security ";
        else
            cout << "Service  ";

        cout << " | ";

        if (status == "Assembled")
            cout << "Assembled ";
        else if (status == "Tested")
            cout << "Tested    ";
        else if (status == "Shipped")
            cout << "Shipped   ";
        else
            cout << "Failed    ";

        cout << " | ";

        if (upgraded)
            cout << "Yes ";
        else
            cout << "No  ";

        cout << "|\n";
    }
};

class Factory
{
private:
    Robot robots[50];
    int count;

public:
    Factory()
    {
        count = 0;
    }

    void assemble()
    {
        if (count >= 50)
        {
            cout << "\nFactory Full!\n";
            return;
        }

        int choice;
        cout << "\n+-----------------------------+\n";
        cout << "|      SELECT ROBOT TYPE      |\n";
        cout << "+-----------------------------+\n";
        cout << " 1. Worker\n 2. Security\n 3. Service\n";
        cout << "Enter choice: ";
        cin >> choice;

        string t;
        if (choice == 1)
            t = "Worker";
        else if (choice == 2)
            t = "Security";
        else
            t = "Service";

        robots[count].create(100 + count, t);

        cout << "\n[+] Robot Created Successfully\n";
        robots[count].displayFull();

        count++;
    }

    void test()
    {
        int id;
        cout << "\nEnter Robot ID: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (robots[i].getId() == id)
            {

                cout << "\n[ Testing Robot " << id << " ]\n";

                int r = rand() % 2;

                if (r == 1)
                {
                    robots[i].setStatus("Tested");
                    cout << "[✔] Test Passed\n";
                }
                else
                {
                    robots[i].setStatus("Failed");
                    cout << "[✖] Test Failed\n";
                }

                robots[i].displayFull();
                return;
            }
        }

        cout << "[!] Robot Not Found\n";
    }

    void upgrade()
    {
        int id;
        cout << "\nEnter Robot ID: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (robots[i].getId() == id)
            {
                robots[i].upgrade();
                cout << "[+] Upgrade Successful\n";
                robots[i].displayFull();
                return;
            }
        }

        cout << "[!] Robot Not Found\n";
    }

    void ship()
    {
        int id;
        cout << "\nEnter Robot ID: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (robots[i].getId() == id)
            {

                if (robots[i].getStatus() != "Tested")
                {
                    cout << "[!] Robot must be tested first\n";
                    return;
                }

                robots[i].setStatus("Shipped");
                cout << "[✔] Robot Shipped Successfully\n";
                robots[i].displayFull();
                return;
            }
        }

        cout << "[!] Robot Not Found\n";
    }

    void displayAll()
    {
        cout << "\n+-----------------------------------------------+\n";
        cout << "|               FACTORY ROBOTS                  |\n";
        cout << "+-----------------------------------------------+\n";
        cout << "| ID   | Type      | Status     | Upg |\n";
        cout << "+-----------------------------------------------+\n";

        for (int i = 0; i < count; i++)
        {
            robots[i].displayRow();
        }

        cout << "+-----------------------------------------------+\n";
    }

    void stats()
    {
        int assembled = 0, tested = 0, shipped = 0;

        for (int i = 0; i < count; i++)
        {
            string s = robots[i].getStatus();
            if (s == "Assembled")
                assembled++;
            else if (s == "Tested")
                tested++;
            else if (s == "Shipped")
                shipped++;
        }

        cout << "\n+-----------------------------+\n";
        cout << "|      FACTORY STATISTICS     |\n";
        cout << "+-----------------------------+\n";
        cout << " Total Robots  : " << count << endl;
        cout << " Assembled     : " << assembled << endl;
        cout << " Tested        : " << tested << endl;
        cout << " Shipped       : " << shipped << endl;
        cout << "+-----------------------------+\n";
    }
};

int main()
{
    srand(time(0));

    Factory f;
    int choice;

    while (true)
    {
        cout << "\n=================================\n";
        cout << "        ROBOT FACTORY SYSTEM\n";
        cout << "=================================\n";
        cout << " 1. Assemble Robot\n";
        cout << " 2. Test Robot\n";
        cout << " 3. Upgrade Robot\n";
        cout << " 4. Ship Robot\n";
        cout << " 5. Show Robots\n";
        cout << " 6. Statistics\n";
        cout << " 7. Exit\n";
        cout << "---------------------------------\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (choice == 1)
            f.assemble();
        else if (choice == 2)
            f.test();
        else if (choice == 3)
            f.upgrade();
        else if (choice == 4)
            f.ship();
        else if (choice == 5)
            f.displayAll();
        else if (choice == 6)
            f.stats();
        else if (choice == 7)
            break;
        else
            cout << "[!] Invalid choice\n";
    }

    return 0;
}