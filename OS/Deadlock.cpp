#include <iostream>
using namespace std;

int p,r;
int alloc[100][100], max_[100][100], avail[100], need[100][100];

int safeState()
{
    int work[100];
    for (int i = 0; i < r; ++i)
    {
        work[i] = avail[i];
    }
    int finish[100] = {0};
    int count = 0;
    int order[5]= {1,4,3,2,0};
    while(count < p)
    {
        int found=0;
        for(int id=0; id<p; id++)
        {
            int i=order[id];
            if(finish[i]==0)
            {
                int flag=1;
                for(int j=0; j<r; j++)
                {
                    if(need[i][j]>work[j])
                    {
                        flag=0;
                        break;
                    }
                }
                if(flag==1)
                {
                    cout<<"P"<<i<<" ";
                    for(int j=0; j<r; j++)
                    {
                        work[j]+=alloc[i][j];
                    }
                    finish[i]=true;
                    count++;
                    found=1;

                }

            }
        }
        if(found==0)
        {
            return 0;
        }
    }
    return 1;

}

int main()
{
    cout << "Enter number of processes and resources: ";
    cin >> p >> r;

    cout << "Allocation Matrix: " << endl;
    for (int i = 0; i < p; ++i)
        for (int j = 0; j < r; ++j)
            cin >> alloc[i][j];

    cout << "Max Matrix: " << endl;
    for (int i = 0; i < p; ++i)
        for (int j = 0; j < r; ++j)
            cin >> max_[i][j];

    for (int i = 0; i < p; ++i)
        for (int j = 0; j < r; ++j)
            need[i][j] = max_[i][j] - alloc[i][j];

    cout << "Available Resources: " << endl;
    for (int i = 0; i < r; ++i)
        cin >> avail[i];

    cout << "Need Matrix: " << endl;
    for (int i = 0; i < p; ++i)
    {
        for (int j = 0; j < r; ++j)
            cout << need[i][j] << " ";
        cout << endl;
    }
    int safe = safeState();

    if (safe == 1)
    {
        cout << "The system is in a safe state." << endl;
    }
    else
    {
        cout << "Deadlock detected." << endl;
    }
    return 0;
}
