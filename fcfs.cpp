#include <iostream>
using namespace std;

class fcfs
{
private:
    char s;
    float AT, BT, CT, TAT, WT;

public:
    void getData()
    {
        cout << "Enter the process name: ";
        cin >> s;
        cout << "Enter the AT, BT, CT: ";
        cin >> AT >> BT >> CT;
        TAT = CT - AT;
        WT = TAT - BT;
    }
    void display()
    {
        cout<<"\n----------------------\n";
        cout << "Process: " << s;
        cout << "\nArrival Time: " << AT;
        cout << "\nBurst Time: " << BT;
        cout << "\nCompletion Time: " << CT;
        cout << "\nTurn Around Time: " << TAT;
        cout << "\nWaiting Time: " << WT << endl;
        cout<<"\n----------------------\n";
    }
    void readyQueue(fcfs *obj, int n)
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - i - 1; j++)
            {
                if (obj[j].AT > obj[j + 1].AT)
                {
                    fcfs temp = obj[j];
                    obj[j] = obj[j + 1];
                    obj[j + 1] = temp;
                }
            }
        }
    }
    void scheduling(fcfs *obj, int n){
        int time = 0;

        for(int i = 0; i < n; i++){
            cout<<time<<endl;
            obj[i].display();
            time += obj[i].BT;
        }
        cout<<"\n"<<time<<endl;
    }
};

int main()
{
    int n = 0;
    fcfs *obj = NULL;

    while (true)
    {
        char a;
        cout << "1. Enter Data\n2. Display Data\n3. Display Ready Queue\n4. Scheduling";
        cout << "Enter your choice: ";
        cin >> a;

        switch (a)
        {
        case '1':
        {
            fcfs *temp = new fcfs[n + 1];

            for (int i = 0; i < n; i++)
            {
                temp[i] = obj[i];   // copy old data
            }

            temp[n].getData();     // add new process

            delete[] obj;          // free old memory
            obj = temp;
            n++;

            break;
        }

        case '2':
            if (n == 0)
            {
                cout << "No data entered yet!\n";
                break;
            }
            for (int i = 0; i < n; i++)
                obj[i].display();
            break;

        case '3':
            if (n == 0)
            {
                cout << "No data entered yet!\n";
                break;
            }
            obj[0].readyQueue(obj, n);
            for (int i = 0; i < n; i++)
                obj[i].display();
            break;
        case '4':
            obj[0].scheduling(obj, n);
            break;

        default:
            cout << "Wrong Choice Try Again!!\n";
        }
    }
}

