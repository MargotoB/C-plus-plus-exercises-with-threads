#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;
mutex mtx;
int capacity = 20000;
const int MAX_capacity = 40000;
const int MIN_capacity = 20000;
bool isCreditingActive = false;

void thread_Bank(const string &name, int money, int month, bool isCreditor) {
	while (true) {
		bool shouldSleep = false;

		{
			lock_guard<mutex> lock(mtx);

			if (isCreditor) {
				if (isCreditingActive) {
					capacity -= money;
					cout << name << " withdraw " << money << "-> capacity " << capacity << endl;
					if (capacity <= MIN_capacity) {
						isCreditingActive = false;
					}
				}
				else {
					cout << "There aren't any credits now!" << endl;
					shouldSleep = true;
				}
			}
			else {
				capacity += money;
				cout << name << " input " << money << "-> capacity " << capacity << endl;
				if (capacity >= MAX_capacity) {
					isCreditingActive = true;
				}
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
	thread t1(thread_Bank, "Creditor1", 1500, 1, true);
	thread t2(thread_Bank, "Creditor2", 1500, 1, true);
	thread t3(thread_Bank, "Creditor3", 1500, 1, true);

	thread t4(thread_Bank, "Depositer1", 1000, 1, false);
	thread t5(thread_Bank, "Depositer2", 1000, 1, false);
	thread t6(thread_Bank, "Depositer3", 1000, 1, false);

	t1.join();
	t2.join();
	t3.join();
	t4.join();
	t5.join();
	t6.join();
}

