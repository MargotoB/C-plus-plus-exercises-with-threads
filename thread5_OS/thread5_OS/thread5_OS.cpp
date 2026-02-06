#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;
mutex mtx;

int capacity = 2000;
int MIN_capacity = 800;
bool isInflowPipeActivated = false;

void thread_Pool(const string &name, int literes, int hours, bool isOutflowPipe) {
	while (true) {
		bool shouldSleep = false;

		{
			lock_guard<mutex> lock(mtx);

			if (isOutflowPipe) {
				capacity -= literes;
				if (capacity <= MIN_capacity) 	capacity = MIN_capacity;
				cout << name << " outflowing " << literes << "-> capacity is " << capacity << endl;
				if (capacity <= MIN_capacity) {
					cout << "You've reached the low level of capacity!" << endl;
					capacity = MIN_capacity;
					isInflowPipeActivated = true;
				}
			}
			else {
				if (isInflowPipeActivated)
				{
					capacity += literes;
					if (capacity > 2000) capacity = 2000;
					cout << name << " inflowing " << literes << "-> capacity is " << capacity << endl;
					if (capacity > 2000) {
						capacity = 2000;
						isInflowPipeActivated = false;
					}
				}
				else {
					shouldSleep = true;
				}
			}
		}
		if (shouldSleep) {
			this_thread::sleep_for(chrono::seconds(1));
		}
		else {
			this_thread::sleep_for(chrono::milliseconds(hours));
		}
	}
}

int main() {

	thread t1(thread_Pool, "Outflowing1", 10, 100, true);
	thread t2(thread_Pool, "Outflowing2", 5, 100, true);
	thread t3(thread_Pool, "Inflowing", 20, 100, false);

	t1.join();   
	t2.join();
	t3.join();


	return 0;
}