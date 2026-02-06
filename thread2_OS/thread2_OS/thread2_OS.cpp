#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;

mutex mtx;
int capacity = 15000;
const int MIN_capacity = 5000;
bool creditPaused2 = false;
bool creditPaused3 = false;
int monthsPaused2 = 0;
int monthsPaused3 = 0;

void threadBank(const string &name, int money, int month, bool isCreditor) {

	while (true) {
		bool shouldSleep = false;
		{
			lock_guard<mutex> lock(mtx);

			if (name == "Creditor2" && creditPaused2) {
				monthsPaused2--;
				cout << name << " is paused -> monthsPaused left = " << monthsPaused2 << endl;

				if (monthsPaused2 <= 0) {
					creditPaused2 = false;
				}
				shouldSleep = true;
			}

			else if (name == "Creditor3" && creditPaused3) {
				monthsPaused3--;
				cout << name << " is paused -> monthsPaused left = " << monthsPaused3 << endl;

				if (monthsPaused3 <= 0) {
					creditPaused3 = false;
				}
				shouldSleep = true;
			}

			else if (isCreditor) {
				capacity -= money;
				cout << name << " withdraw " << money << "-> capacity = " << capacity << endl;

				if (capacity <= MIN_capacity && !(creditPaused2&&creditPaused3)) {
					creditPaused2 = true;
					creditPaused3 = true;
					monthsPaused2 = 12; 
					monthsPaused3 = 12;

					cout << "The limit is reached!" << endl;
					capacity = MIN_capacity;
				}
			}
			else {
				capacity += money;
				cout << name << " entered " << money << "-> capacity = " << capacity << endl;
			}
		}
		if (shouldSleep) {
			this_thread::sleep_for(chrono::seconds(1));
		}
		else {
			this_thread::sleep_for(chrono::seconds(month));
		}
	}
}


int main()
{
	thread t1(threadBank, "Creditor1", 500, 1, true);
	thread t2(threadBank, "Creditor2", 500, 1, true);
	thread t3(threadBank, "Creditor3", 500, 1, true);

	thread t4(threadBank, "Depositer1", 250, 1, false);
	thread t5(threadBank, "Depositer1", 250, 1, false);

	t1.join();
	t2.join();
	t3.join();
	t4.join();
	t5.join();

	return 0;
}

