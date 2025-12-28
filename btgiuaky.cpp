#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class Employee {
private:
    int id;
    string name;
    float salary;
public:
    Employee() : id(0), name(""), salary(0.0f) {}

    Employee(int id, const string& name, float salary) : id(id), name(name), salary(salary) {}

    void input() {
        cout << "Nhap ten: ";
        getline(cin, name);
        while (name.size() == 0) {
            cout << "Ten khong duoc de trong. Nhap lai ten: ";
            getline(cin, name);
        }

        cout << "Nhap luong: ";
        while (!(cin >> salary) || salary < 0) {
            cout << "Luong khong hop le. Nhap lai luong (so duong): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // ID: 3001 - Ten: Nguyen Van B - Luong: 12000000
    void printInfo() const {
        cout << "ID: " << id
             << " - Ten: " << name
             << " - Luong: " << fixed << setprecision(0) << salary
             << endl;
    }

    int getId() const {
        return id;
    }

    void setSalary(float newSalary) {
        if (newSalary >= 0) salary = newSalary;
    }
};

class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;
public:
    EmployeeManager() : nextId(3001) {}

    void addEmployee() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        Employee e(nextId, "", 0.0f);
        cout << "=== Them nhan vien (ID tu dong la " << nextId << ") ===" << endl;
        e.input();
        list.push_back(e);
        cout << "Da them nhan vien co ID = " << nextId << endl;
        nextId++;
    }

    void showAll() const {
        if (list.empty()) {
            cout << "Danh sach nhan vien rong." << endl;
            return;
        }
        cout << "=== Danh sach nhan vien ===" << endl;
        for (const auto& e : list) {
            e.printInfo();
        }
    }

    void updateSalaryById() {
        if (list.empty()) {
            cout << "Danh sach rong. Khong the cap nhat." << endl;
            return;
        }

        int id;
        cout << "Nhap ma nhan vien can cap nhat luong: ";
        if (!(cin >> id)) {
            cout << "Nhap khong hop le." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        bool found = false;
        for (auto& e : list) {
            if (e.getId() == id) {
                found = true;
                float newSalary;
                cout << "Nhap luong moi: ";
                while (!(cin >> newSalary) || newSalary < 0) {
                    cout << "Luong khong hop le. Nhap lai luong (so duong): ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                e.setSalary(newSalary);
                cout << "Cap nhat luong thanh cong cho nhan vien ID = " << id << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }
        if (!found) {
            cout << "Khong tim thay nhan vien co ID = " << id << endl;
        }
    }

    void deleteById() {
        if (list.empty()) {
            cout << "Danh sach rong. Khong co gi de xoa." << endl;
            return;
        }

        int id;
        cout << "Nhap ma nhan vien can xoa: ";
        if (!(cin >> id)) {
            cout << "Nhap khong hop le." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].getId() == id) {
                list.erase(list.begin() + i);
                cout << "Da xoa nhan vien co ID = " << id << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }
        }
        cout << "Khong tim thay nhan vien co ID = " << id << endl;
    }

    void menu() {
        int choice;
        do {
            cout << "----- MENU -----" << endl;
            cout << "1. Them nhan vien" << endl;
            cout << "2. Hien thi danh sach" << endl;
            cout << "3. Cap nhat luong" << endl;
            cout << "4. Xoa nhan vien" << endl;
            cout << "5. Thoat" << endl;
            cout << "----------------" << endl;
            cout << "Chon tu 1-5: ";

            if (!(cin >> choice)) {
                cout << "Lua chon khong hop le. Vui long nhap so tu 1 den 5." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    cout << "Thoat chuong trinh. Tam biet!" << endl;
                    break;
                default:
                    cout << "Lua chon khong hop le. Vui long chon tu 1 den 5." << endl;
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}
