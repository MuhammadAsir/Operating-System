#include<bits/stdc++.h>
using namespace std;

int p, r;

int alloc[100][100], max_[100][100], avail[100],
    need[100][100];

int safeState();
int req(int PRO,int REQ[]);

int main()
{
    cout<<"Enter number of process and resources:";
        cin>>p>>r;

    cout<<"Enter Allocation Matrix:\n";
    for (int i=0; i<p; i++)
        for (int j=0; j<r; j++)
            cin>>alloc[i][j];

    cout<<"Enter Max Matrix:\n";
    for (int i=0; i<p; i++)

        for (int j=0; j<r; j++)
            cin>>max_[i][j];

    cout <<"Enter Available Resources:\n";
    for (int i=0; i<r; i++)
        cin>>avail[i];

    for (int i=0; i<p; i++)
        for (int j=0; j<r; j++)
            need[i][j]=max_[i][j]-alloc[i][j];

    cout<<"Need Matrix:\n";
    for (int i=0; i<p; i++)
    {
        for (int j=0; j<r; j++)
            cout<<need[i][j]<<" ";
        cout<<endl;

    }

    int choice;
    cout<<endl<<"Choose Algorithm: "<<endl;
    cout<<"1.Safety Algorithm"<<endl;
    cout<<"2.Resource Request Algorithm"<<endl;
    cout<<"Choice: ";
    cin>>choice;

    if (choice==1)
    {
        if (safeState())
            cout<<"The system is in a safe state"<<endl;
                else
            {
                cout<<"Deadlock detected"<<endl;
            }
    }

    else if (choice==2)
    {
        int PRO;
        cout<<"Enter process number making request: ";
            cin>>PRO;

        int REQ[100];
        cout<<"Enter request process: ";
        for (int j=0; j<r; j++)
        {
            cin>>REQ[j];
        }
        req(PRO,REQ);
    }
    else
    {
        cout<<"Invalid Choice"<<endl;
    }

    return 0;
}
int safeState()
{
    int work[100];
    for (int i = 0; i < r; ++i)
        work[i] = avail[i];

    int finish[100] = {0};
    int count = 0;
    cout<<"Safe Sequence (if exists): ";
    while (count < p)
    {
        int found = 0;
        for (int i = 0; i < p; i++)
        {
            if (finish[i] == 0)
            {

                int flag = 1;
                for (int j = 0; j < r; j++)
                {
                    if (need[i][j] > work[j])
                    {
                        flag = 0;
                        break;
                    }
                }
                if (flag == 1)
                {
                    cout << "P" << i << " ";
                    for (int j = 0; j < r; j++)
                        work[j]+=alloc[i][j];
                    finish[i]=1;
                    count++;
                    found=1;
                }

            }
        }
        if (!found)
        {
            cout<<endl;
            return 0;
        }
    }
    cout<<endl;
    return 1;
}

int req(int PRO,int REQ[])
{
    for (int j=0; j<r; j++)
    {
        if (REQ[j]>need[PRO][j])
        {

            cout<<"Error"<<endl;
            return 0;
        }
    }

    for (int j=0; j<r; j++)
    {
        if (REQ[j]>avail[j])
        {
            cout<<"Resources not available"<<endl;
            return 0;
        }
    }

    for (int j=0; j<r; j++)
    {

        avail[j]-=REQ[j];
        alloc[PRO][j]+=REQ[j];
        need[PRO][j]-=REQ[j];
    }
    if (safeState())
    {
        cout<<"Request granted and system remains safe"<<endl;
            return 1;
    }
    else
    {
        for (int j=0; j<r; j++)
        {
            avail[j]+=REQ[j];
            alloc[PRO][j]-=REQ[j];
            need[PRO][j]+=REQ[j];
        }
        cout<<"Request cannot be granted"<<endl;

        return 0;
    }
}
