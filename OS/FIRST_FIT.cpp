#include<bits/stdc++.h>
using namespace std;


void firstFit(int blockSize[], int m, int processSize[], int n)
{
    int allocation[n];
    bool visited[m]={0};
    memset(allocation, -1, sizeof(allocation));
    for (int i=0; i<n; i++)
    {
        for (int j=0; j<m; j++)
        {
            if (processSize[i]<=blockSize[j] && visited[j]==0) {
                allocation[i]=blockSize[j];
                 visited[j]=1;
                break;
            }
        }
    }
    cout << "\nProcess No.\tProcess Size\tBlock no.\n";
    for (int i = 0; i < n; i++)
    {
        cout << "   " << i+1 << "\t\t" << processSize[i] << "\t\t";
        if (allocation[i] != -1)
            cout << allocation[i] ;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}


int main()
{
    int blockSize[] = {200,350,100};
    int processSize[] = {100,150,200,50};
    int m = sizeof(blockSize) / sizeof(blockSize[0]);
    int n = sizeof(processSize) / sizeof(processSize[0]);
    cout<<"Applying First Fit we get : "<<endl;
    firstFit(blockSize, m, processSize, n);
    //bestFit(blockSize, m, processSize, n);
    return 0 ;
}
