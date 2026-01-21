#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
using namespace std;

int mas[10];
mutex n;



void InitToFile()
{
	n.lock();
	srand(unsigned(time(0)));
	ofstream out("Text.txt", ios::out);
	if (out.is_open())
	{
		for (int i = 0; i < 10; i++)
		{
			mas[i] = rand() % 101 - 10;
			out << mas[i] << " ";
		}
		out.close();
	}
	n.unlock();
}


void PrintFile()
{
	n.lock();
	ifstream in("Text.txt");
	if (in.is_open())
	{
		for (int i = 0; i < 10; i++)
		{
			in >> mas[i];
		}
		in.close();
	}
	n.unlock();
}


void PrintArray()  
{
	n.lock();
	for (int i = 0; i < 10; i++)
	{
		cout << mas[i] << " ";
	}
	cout << endl;
	n.unlock();
}

int main()
{


	thread t1(InitToFile);
	thread t2(PrintFile);
	thread t3(PrintArray);

	t1.join();
	t2.join();
	t3.join();


}