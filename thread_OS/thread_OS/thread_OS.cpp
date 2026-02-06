#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;

mutex mtx;

int capacity = 10000;
const int MIN_capacity = 5000;
int monthCounter = 0;
bool isPaused = false;

void bankThreads(const string &name, int money, int month, bool isCreditor) {

	while (true) {
		bool shouldSleep = false;     //дава условие кога дадена нишка трябва да спре работата си  
		{
			lock_guard<mutex> lock(mtx);

			if (name == "Creditor1" && isPaused) {
				monthCounter--;
				cout << name << " is paused -> months left: " << monthCounter << endl;
				if (monthCounter <= 0) {
					monthCounter = 0;
					isPaused = false;
					shouldSleep = true;
				}
			}

			else if (isCreditor) {
				
				if (capacity <= MIN_capacity) {
					capacity = MIN_capacity;
					isPaused = true;
					monthCounter = 6;

					cout << "The limit is reached!" << endl;
				}
				else {
					capacity -= money;
					if (capacity <= MIN_capacity) {
						capacity = MIN_capacity;
					}
					cout << name << " withdraw" << money << "-> capacity = " << capacity << "\n";
				}
			}
			else {
				capacity += money;
				cout << name << " inputs" << money << "-> capacity = " << capacity << "\n";
			}
		}
		// тук автоматично се отключва mutex-ът
		if (shouldSleep) {
			this_thread::sleep_for(chrono::seconds(month));
		}
	}
}

int main()
{
	thread t1(bankThreads, "Creditor1", 500, 1, true);
	thread t2(bankThreads, "Creditor2", 500, 1, true);
	thread t3(bankThreads, "Depositor1", 250, 1, false);
	thread t4(bankThreads, "Depositor2", 250, 1, false);

	t1.join();
	t2.join();
	t3.join();
	t4.join();

	return 0;
}

