#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Work {
	private:
		int id;
		string content;
		int hours;
		string createdDate;
		string status;

	public:
		Work(int _id, string _content, int _hours, string _date) {
			id = _id;
			content = _content;
			hours = _hours;
			createdDate = _date;
			status = "In progress";
		}

		int getId() {
			return id;
		}

		string getStatus() {
			return status;
		}

		void setContent(string newContent) {
			if (newContent != "") {
				content = newContent;
			}
		}

		void setStatus(string newStatus) {
			if (status == "In progress") {
				status = newStatus;
			}
		}

		void display() {
			cout << "ID: " << id << endl;
			cout << "Content: " << content << endl;
			cout << "Hours: " << hours << endl;
			cout << "Created Date: " << createdDate << endl;
			cout << "Status: " << status << endl;
			cout << "------------------------" << endl;
		}
};

class WorkManager {
	private:
		vector<Work> workList;
		int autoId = 1;

	public:
		void showAll() {
			if (workList.size() == 0) {
				cout << "No work found" << endl;
				return;
			}

			for (int i = 0; i < workList.size(); i++) {
				workList[i].display();
			}
		}

		void addWork() {
			string content;
			int hours;
			string date;

			cin.ignore();
			cout << "Enter content: ";
			getline(cin, content);

			cout << "Enter hours: ";
			cin >> hours;

			cin.ignore();
			cout << "Enter created date (dd/MM/yyyy): ";
			getline(cin, date);

			Work w(autoId, content, hours, date);
			workList.push_back(w);
			autoId++;
		}

		void updateContent() {
			int id;
			cin >> id;

			for (int i = 0; i < workList.size(); i++) {
				if (workList[i].getId() == id) {
					string newContent;
					cin.ignore();
					getline(cin, newContent);
					workList[i].setContent(newContent);
					return;
				}
			}

			cout << "Work not found" << endl;
		}

		void changeStatus() {
			int id;
			int choice;
			cin >> id;

			for (int i = 0; i < workList.size(); i++) {
				if (workList[i].getId() == id) {
					cout << "1. Completed" << endl;
					cout << "2. Not completed" << endl;
					cin >> choice;

					if (choice == 1) {
						workList[i].setStatus("Completed");
					} else if (choice == 2) {
						workList[i].setStatus("Not completed");
					}
					return;
				}
			}

			cout << "Work not found" << endl;
		}

		void filterByStatus() {
			int choice;
			cout << "1. In progress" << endl;
			cout << "2. Completed" << endl;
			cout << "3. Not completed" << endl;
			cin >> choice;

			string filterStatus;

			if (choice == 1) filterStatus = "In progress";
			if (choice == 2) filterStatus = "Completed";
			if (choice == 3) filterStatus = "Not completed";

			for (int i = 0; i < workList.size(); i++) {
				if (workList[i].getStatus() == filterStatus) {
					workList[i].display();
				}
			}
		}
};

int main() {
	WorkManager manager;
	int choice;

	do {
		cout << "------------- MENU -------------" << endl;
		cout << "1. Show all works" << endl;
		cout << "2. Add work" << endl;
		cout << "3. Update work content" << endl;
		cout << "4. Change work status" << endl;
		cout << "5. Filter work by status" << endl;
		cout << "6. Exit" << endl;
		cin >> choice;

		switch (choice) {
			case 1:
				manager.showAll();
				break;
			case 2:
				manager.addWork();
				break;
			case 3:
				manager.updateContent();
				break;
			case 4:
				manager.changeStatus();
				break;
			case 5:
				manager.filterByStatus();
				break;
		}
	} while (choice != 6);

	return 0;
}

