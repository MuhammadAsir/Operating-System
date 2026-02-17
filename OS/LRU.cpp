#include <bits/stdc++.h>
using namespace std;

int faults = 0, hits = 0, frame_size, page_count;
int frames[100], pages[1000];

int LRU_predict(int current_pos)
{
    int frame_prio[100];

    for (int i=0;i<frame_size;i++){
        frame_prio[i] = 100000;
    }

    for (int i=0;i<frame_size;i++)
    {
        for (int j=current_pos-1;j>=0;j--)
        {
            if(frames[i]==pages[j])
            {
                frame_prio[i]=current_pos-j;
                break;
            }
        }
    }


    int max_pos=0,max_val=-1;
    for (int i=0;i<frame_size;i++)
    {
        if (frame_prio[i]>max_val)
        {
            max_val=frame_prio[i];
            max_pos=i;
        }
    }
    return max_pos;
}

void print(int frame_size,int frames[])
{
    for (int i=0;i<frame_size; i++)
    {
        if (frames[i]==-1)
            cout<<" - ";
        else
            cout<<" " <<frames[i]<<" ";
    }
    cout<<endl;
}


void LRU()
{
    for (int i=0;i<page_count;i++)
    {
        bool alloted=false;


        for (int j=0;j<frame_size;j++)
        {
            if (frames[j]==pages[i])
            {
                alloted = true;
                cout<<"Hit for "<<pages[i]<<" | ";
                hits++;
                break;
            }
        }

        if (!alloted)
        {
            bool placed = false;

            for (int j=0;j<frame_size;j++)
            {
                if (frames[j]==-1)
                {
                    frames[j]=pages[i];
                    cout<<"Fault for "<<pages[i]<<" | ";
                    faults++;
                    placed = true;
                    break;
                }
            }

            if (!placed)
            {
                int pos=LRU_predict(i);
                frames[pos]=pages[i];
                cout<<"Fault for "<<pages[i]<<" | ";
                faults++;
            }
        }

        print(frame_size,frames);
    }
}

int main()
{
    cout<<"Enter frame size: ";
    cin>>frame_size;

    for (int i=0;i<frame_size;i++){
        frames[i] = -1;
    }

    cout<<"Enter the number of references: ";
    cin>>page_count;

    cout<<"Enter the page references: ";
    for (int i=0;i<page_count;i++){
        cin >> pages[i];
    }

    LRU();

    cout<<"\nTotal faults: "<<faults;
    cout<<"\nTotal hits: "<<hits <<"\n";

    return 0;
}
