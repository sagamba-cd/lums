#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Frame {
    int page;
    int lastUsed;   // timestamp (step when last used)
    int count;      // access count
};

int main() {
    int nFrames, nPages;
    cout << "Enter number of frames: ";
    cin >> nFrames;

    cout << "Enter number of pages in reference string: ";
    cin >> nPages;

    vector<int> pages(nPages);
    cout << "Enter the reference string: ";
    for (int i = 0; i < nPages; i++) cin >> pages[i];

    vector<Frame> frames(nFrames, {-1, -1, 0}); // initialize empty frames
    int pageFaults = 0, pageHits = 0;

    cout << "\nStep-by-step LRU Simulation\n";
    cout << setw(6) << "Step" 
         << setw(10) << "Page" 
         << setw(20) << "Frames" 
         << setw(10) << "Result" << endl;
    cout << "-------------------------------------------------------------\n";

    for (int step = 0; step < nPages; step++) {
        int currentPage = pages[step];
        bool hit = false;

        // Check if page is already in frames
        for (int i = 0; i < nFrames; i++) {
            if (frames[i].page == currentPage) {
                hit = true;
                frames[i].lastUsed = step; // update timestamp
                frames[i].count++;         // increment usage count
                break;
            }
        }

        if (!hit) {
            pageFaults++;
            // Find empty frame first
            int replaceIndex = -1;
            for (int i = 0; i < nFrames; i++) {
                if (frames[i].page == -1) {
                    replaceIndex = i;
                    break;
                }
            }

            // If no empty frame, replace LRU
            if (replaceIndex == -1) {
                int lruIndex = 0;
                int minTime = frames[0].lastUsed;
                for (int i = 1; i < nFrames; i++) {
                    if (frames[i].lastUsed < minTime) {
                        minTime = frames[i].lastUsed;
                        lruIndex = i;
                    }
                }
                replaceIndex = lruIndex;
            }

            // Replace page
            frames[replaceIndex].page = currentPage;
            frames[replaceIndex].lastUsed = step;
            frames[replaceIndex].count = 1;
        } else {
            pageHits++;
        }

        // Print table row
        cout << setw(6) << step+1 
             << setw(10) << currentPage 
             << setw(20);
        for (int i = 0; i < nFrames; i++) {
            if (frames[i].page == -1) cout << "- ";
            else cout << frames[i].page << " ";
        }
        cout << setw(10) << (hit ? "Hit" : "Fault") << endl;
    }

    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Total Page Hits: " << pageHits << endl;
    cout << "Page Fault Ratio: " << (double)pageFaults / nPages << endl;
    cout << "Page Hit Ratio: " << (double)pageHits / nPages << endl;

    return 0;
}
