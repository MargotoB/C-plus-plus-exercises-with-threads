#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;
mutex mtx;

int text = 0;
bool isWriting = false;
int nextReader = 1;
int currentReader = 0;

void threadReaderWriter(const string &name, bool isReader, int readerID) {
    while (true) {
        bool shouldSleep = false;
        {
           lock_guard<mutex> lock(mtx);

           if (!isReader) {
               if (!isWriting && currentReader == 0) {
                   isWriting = true;
                   text++;
                   cout << "The writer is writing now -> new text " << text << endl;

                   isWriting = false;

                   currentReader = nextReader;
                   shouldSleep = true;
               }
           }  
           else {
               if (!isWriting && currentReader == readerID) {
                   cout << "The reader is reading now -> the current text is " << text << endl;

               nextReader = (readerID == 1 ? 2 : 1);
               currentReader = 0;
               shouldSleep = true;
               }
           }
        }
        if (shouldSleep) {
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}


int main()
{
    thread t1(threadReaderWriter, "Writer", false, 0);

    thread t2(threadReaderWriter, "Reader1", true, 1);
    thread t3(threadReaderWriter, "Reader2", true, 2);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}

