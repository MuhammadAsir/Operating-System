//FIFO
#include <bits/stdc++.h>
using namespace std;
int faults, hits, frame_size, page_count, frames[100], pages[1000], counter = 0;


void print(int frame_size,int frames[])
{
    for(int i=0; i<frame_size; i++)
    {
        if(frames[i] == -1)
            cout << " - ";
        else
            cout << " " << frames[i] << " ";
    }
    cout<< endl;
}


void FIFO()
{
    int k=0;
    for(int i=0; i<page_count; i++)
    {
        bool alloted = false;

        for(int j=0; j<frame_size; j++)
        {
            if(frames[j] == pages[i])
            {
                alloted = true;
                cout << "Hit for " <<  pages[i] << " | ";
                hits++;
                break;
            }
            else if(frames[j] == -1)
            {
                frames[j]=pages[i];
                cout << "Fault for " <<  pages[i] << " | ";
                faults++;
                alloted=true;
                break;
            }

        }
        if(alloted == false)
        {
            if(k<=2){
            frames[k]=pages[i];
            cout << "Fault for " <<  pages[i] << " | ";
            faults++;
            k++;
            }
            if(k==3){
                k=0;
            }

        }
        print(frame_size, frames);
    }
}


int main()
{
    cout << "Enter frame size: ";
    cin >> frame_size;
    for(int i=0; i<frame_size ; i++){
        frames[i] = -1;
    }


    cout << "Enter the number of references: ";
    cin >> page_count;
    cout << "Enter the page references: ";
    for(int i=0; i<page_count; i++)
        cin >> pages[i];

    FIFO();
    cout << "\nNumber of faults: " << faults << "\nNumber of hits: " << hits << "\n";

    return 0;
}
