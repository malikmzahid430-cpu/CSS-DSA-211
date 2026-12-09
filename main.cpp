// Muhammad Abdullah(3042) and Muhammad Zahid


#include<iostream>
#include<map>
#include<string>
using namespace std;




int main()
{

	// Question 1 


	/*map<int, int> data;
	int total;

	cout << " Please enter number of appearance of students:  ";
	cin >> total;
	int n;
	cout << "Please enter id's of student : ";
	for (int i = 0; i < total; ++i)
	{
		cin >> n;
		data[n] = data[n] + 1;


	}
	cout << endl;
	cout << data.size()<< endl;

	for (auto p : data) {

		cout << p.first << "  " ;
	}*/



	// Question 2



	//map<int, int> data;
	//int total;
	//int t = 0;

	//cout << " Please enter number of appearance of people:  "<<endl;
	//cin >> total;
	//int n;
	//cout << "Please enter  ticket id's : "<<endl;
	//for (int i = 0; i < total; ++i)
	//{
	//	cin >> n;
	//	data[n] = data[n] + 1;
	//	if (data[n] > 1 && t==0) {
	//		t = n;
	//	}
	//}
	//if (t != 0) {
	//	cout << t << endl;
	//}
	//else {
	//	cout << "-1" << endl;
	//}







	// question no 3

	//map<string, int>data;
	//int total;
	//cout << " Please enter  no of fruits:  " << endl;
	//cin >> total;
	//string n;
	//cout << "Please enter the names of fruits : " << endl;
	//for (int i = 0; i < total; ++i)
	//{
	//	cin >> n;
	//	data[n] = data[n] + 1;
	//}
	//for (auto p : data)
	//{
	//	cout << p.first << " " << p.second << endl;
	//}





	// question no 5

	map<string,int>data;
	int total;
	int vote = 0;
	cout << " Please enter  no of voters:  " << endl;
	cin >> total;
	string n, winner;
	cout << "Please enter the names of candidate : " << endl;
	for (int i = 0; i < total; ++i)
	{
		cin >> n;
		data[n] = data[n] + 1;
	}
	for (auto p : data)
	{
		if (p.second > vote) {
			winner = p.first;
			vote = p.second;
		}
	}
	cout << "winner is: " << winner << "  " << vote << endl;

}








