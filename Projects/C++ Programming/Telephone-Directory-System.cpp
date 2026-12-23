#include<iostream>
#include<string>
using namespace std;
const int maximum = 100;
class record {
public:
	string name;
	string id;
	string address;
	string number;
};
class data {
private:
	record records[maximum];
	int count;
public:
	data()
	{
		count = 0;
	}
	void main_menu();
	int find(string pass)
	{
		for (int i = 0;i < count;i++)
		{
			if (records[i].id == pass || records[i].name == pass)
			{
				return i;
			}
		}
		return -1;
	}
	void insert()
	{
		int t;
		cout << endl << "***********************************" << endl;
		cout << "  TELEPHONE DIRECTORY:INSERT MENU  " << endl;
		cout << "***********************************" << endl;
		cout << "HOW MANY STUDENTS YOU WANT TO INSERT? ";
		cin >> t;
		cin.ignore();
		cout << endl;
		for (int i = 0;i < t;i++)
		{
			cout << "DATA FOR STUDENT " << (i + 1) << endl;
			cout << "Enter ID: ";
			getline(cin, records[count].id);
			cout << "Enter Name: ";
			getline(cin, records[count].name);
			cout << "Enter Address: ";
			getline(cin, records[count].address);
			cout << "Enter Phone Number: ";
			getline(cin, records[count].number);
			cout << endl;
			count++;
		}
		cout << endl;
		int s, m = 0;
		string n;
		cout << "PRESS 1 TO SAVE,PRESS 0 TO NOT SAVE: ";
		cin >> s;
		cin.ignore();
		if (s == 1)
		{
			find(n);
			s = m++;
			cout << "RECORD SAVED SUCCESSFULLY!..." << endl;
		}
		else if (s == 0)
		{
			main_menu();
		}
		else
		{
			cout << "INVALID CHOICE!..." << endl;
		}
	}
	void again()
	{
		char r;
		cout << endl <<"DO YOU WANT TO INSERT ANOTHER RECORD (y/n): ";
		cin >> r;
		cin.ignore();
		if (r == 'y')
		{
			insert();
		}
		else if (r == 'n')
		{
			return;
		}
		else
		{
			cout << "INVALID CHOICE!..." << endl;
		}
	}
	void update()
	{
		char d;
		string n;
		cout << endl << "***********************************" << endl;
		cout << "  TELEPHONE DIRECTORY:UPDATE MENU  " << endl;
		cout << "***********************************" << endl;
		cout << "Enter ID: ";
		cin.ignore();
		getline(cin, n);
		int index;
		index = find(n);
		if (index == -1)
		{
			cout << "RECORD NOT FOUND WITH THIS ID." << endl;
		}
		else
		{
			cout << "RECORD FOUND!" << endl;
			cout << "CURRENT INFORMATION IS:" << endl;
			cout << "ID: " << records[index].id << endl;
			cout << "Name: " << records[index].name << endl;
			cout << "Address: " << records[index].address << endl;
			cout << "Phone: " << records[index].number << endl << endl;
			cout << "DO YOU WANT TO UPDATE (y/n): ";
			cin >> d;
			cin.ignore();
			if (d == 'y')
			{
				cout << "ENTER NEW INFORMATION:" << endl;
				cout << "Enter ID: ";
				getline(cin, records[index].id);
				cout << "Enter Name: ";
				getline(cin, records[index].name);
				cout << "Enter Address: ";
				getline(cin, records[index].address);
				cout << "Enter Phone Number: ";
				getline(cin, records[index].number);
				cout << endl << "RECORD UPDATED SUCCESSFULLY!..." << endl << endl;
			}
		}
	}
	void change()
	{
		char x;
		cout << "DO YOU WANT TO UPDATE ANOTHER RECORD?(y/n): ";
		cin >> x;
		cin.ignore();
		if (x == 'y')
		{
			update();
		}
		else if (x == 'n')
		{
			return;
		}
		else
		{
			cout << "INVALID CHOICE!..." << endl;
		}
	}
	void delete_data()
	{
		char y;
		string n;
		cout << endl << "***********************************" << endl;
		cout << "  TELEPHONE DIRECTORY:DELETE MENU  " << endl;
		cout << "***********************************" << endl;
		cout << "Enter Id: ";
		cin.ignore();
		getline(cin, n);
		int index = find(n);
		if (index == -1)
		{
			cout << "RECORD NOT FOUND WITH THIS ID." << endl;
			return;
		}
		else
		{
			cout << "RECORD FOUND!" << endl;
			cout << "CURRENT INFORMATION IS:" << endl;
			cout << "ID: " << records[index].id << endl;
			cout << "Name: " << records[index].name << endl;
			cout << "Address: " << records[index].address << endl;
			cout << "Phone Number: " << records[index].number << endl;
		}
		cout << endl << "DO YOU WANT TO DELETE THIS RECORD?(y/n): ";
		cin >> y;
		cin.ignore();
		cout << endl;
		if (y == 'y')
		{
			for (int i = index; i < count - 1; i++)
			{
				records[i] = records[i + 1];
			}
			count--;
			cout << "RECORD DELETED SUCCESSFULLY!..." << endl;
		}
		else if (y == 'n')
		{
			main_menu();
		}
		else
		{
			cout << "INVALID CHOICE!..." << endl;
		}
		cout << endl;
	}
	void other()
	{
		char z;
		cout << endl << "DO YOU WANT TO DELETE ANOTHER RECORD?(y/n): ";
		cin >> z;
		cin.ignore();
		if (z == 'y')
		{
			delete_data();
		}
		else if (z == 'n')
		{
			return;
		}
		else
		{
			cout << "INVALID CHOICE!..." << endl;
		}
	}
	void search()
	{
		string n;
		cout << endl << "***********************************" << endl;
		cout << "  TELEPHONE DIRECTORY:SEARCH MENU    " << endl;
		cout << "***********************************" << endl;
		cout << "Enter ID or Name: ";
		cin.ignore();
		getline(cin, n);
		int index = find(n);
		if (index == -1)
		{
			cout << "RECORD NOT FOUND WITH THIS ID." << endl;
			return;
		}
		else
		{
			cout << "RECORD FOUND!" << endl;
			cout << "ID: " << records[index].id << endl;
			cout << "Name: " << records[index].name << endl;
			cout << "Address: " << records[index].address << endl;
			cout << "Phone Number: " << records[index].number << endl << endl;
		}
	}
	void next()
	{
		char a;
		cout << "DO YOU WANT TO SEARCH OTHER RECORD?(y/n): ";
		cin >> a;
		cin.ignore();
		if (a == 'y')
		{
			search();
		}
		else if (a == 'n')
		{
			return;
		}
		else
		{
			cout << "INVALID CHOICE!" << endl;
		}
	}
	void list()
	{
		cout << endl << "***********************************" << endl;
		cout << "    TELEPHONE DIRECTORY MEMBERS    " << endl;
		cout << "***********************************" << endl;
		if (count == 0)
		{
			cout << "NO RECORDS TO DISPLAY!.." << endl;
		}
		cout << endl << "SHOWING ALL MEMBERS:" << endl;
		for (int i = 0;i < count;i++)
		{
			cout << "RECORD " << (i + 1) << ":" << endl;
			cout << "ID: " << records[i].id << endl;
			cout << "Name: " << records[i].name << endl;
			cout << "Address: " << records[i].address << endl;
			cout << "Phone Number: " << records[i].number << endl << endl;
		}
		cout << "TOTAL " << count << " NUMBER OF RECORDS SHOWN SUCCESSFULY!..." << endl << endl;
	}
};
void data::main_menu()
{
	int c;
	do
	{
		cout << endl << "***********************************" << endl;
		cout << "  TELEPHONE DIRECTORY:MAIN MENU    " << endl;
		cout << "***********************************" << endl;
		cout << "1.Insert a New Student" << endl;
		cout << "2.Update an existing student" << endl;
		cout << "3.Delete a record" << endl;
		cout << "4.Search for a student (using name or ID)" << endl;
		cout << "5.List directory" << endl;
		cout << "6.Exit" << endl << endl;
		cout << "ENTER YOUR CHOICE: ";
		cin >> c;
		switch (c)
		{
		case 1:
			insert();
			again();
			break;
		case 2:
			update();
			change();
			break;
		case 3:
			delete_data();
			other();
			break;
		case 4:
			search();
			next();
			break;
		case 5:
			list();
			break;
		case 6:
			cout << "THE PROGRAM ENDS..." << endl;
			break;
		default:
			cout << endl << "INVALID CHOICE ENTERED!..." << endl;
		}
	} while (c != 6);
}
class directory :public data
{
public:
	void display()
	{
		main_menu();
	}
};
int main()
{
	directory d;
	d.display();
	return 0;
}